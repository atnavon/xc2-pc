#include "GfMenuModelView.h"

#include "GfBdat_MNU_ModelView.h"
#include "GfComAsm.h"
#include "GfComEffectCaster.h"
#include "GfComModel.h"
#include "GfComTransform.h"
#include "GfDataBlade.h"
#include "GfGimmickCamera.h"
#include "GfGimmickCameraBinary.h"
#include "GfMenuManager.h"
#include "GfMenuModelViewCamera.h"
#include "GfObj.h"
#include "GfObjAcc.h"
#include "GfObjFactory.h"
#include "GfObjSetupBlade.h"
#include "GfObjSetupDriver.h"
#include "GfObjSetupUI.h"
#include "GfObjUtil.h"

#include "anm/AsmCommon.h"

#include "fw/CommonResource.h"
#include "fw/EffectManager.h"
#include "fw/EffectPack.h"
#include "fw/EffectPointPack.h"
#include "fw/ReferenceFrame.h"
#include "fw/RenderResource.h"

#include "ml/DrMdoVolumeFadeData.h"
#include "ml/SceneAccSystem.h"

#include "ui/ObjAcc.h"

fw::Transform& GfMenuModelView::GetTransform(GfObjHandle InObjHandle)
{
	if (GfObj* Obj = GfObjUtil::GetObj(InObjHandle))
	{
		if (GfComTransform* TransformComponent = Obj->GetTransformComponent())
		{
			return TransformComponent->GetFrame()->MakeWorldTransform();
		}
	}

	static fw::Transform DummyTransform;

	return DummyTransform;
}

fw::Transform& GfMenuModelView::GetTransformLocal(GfObjHandle InObjHandle)
{
	if (GfObj* Obj = GfObjUtil::GetObj(InObjHandle))
	{
		if (GfComTransform* TransformComponent = Obj->GetTransformComponent())
		{
			return TransformComponent->GetFrame()->MakeLocalTransform();
		}
	}

	static fw::Transform DummyTransform;

	return DummyTransform;
}

bool GfMenuModelView::GetEffectPoint(GfObjHandle InObjHandle, const char* InName, mm::Vec3& OutPoint)
{
	if (GfObj* Obj = GfObjUtil::GetObj(InObjHandle))
	{
		if (GfComEffectCaster* EffectCasterComponent = Obj->GetEffectCasterComponent())
		{
			fw::EffectPointPack* PointPack = EffectCasterComponent->GetPointPack();
			uint32 PointIndex = PointPack->GetIndex(InName);

			if (PointIndex != NO_INDEX)
			{
				OutPoint = mm::Mat44::GetTranslation(PointPack->GetMatrix(PointIndex));

				return true;
			}
		}
	}

	return false;
}

GfMenuModelView::GfMenuModelView(ui::ObjHandle InObjHandle, uint32 InId)
{
	Id = InId;

	ui::ObjAcc ObjAcc(InObjHandle);

	ViewIndex = ObjAcc.GetRenderIndex() + 1;

	const char* CameraFile = MNU_ModelView_camera_file(InId);
	const char* EffectFile = MNU_ModelView_efp_file(InId);

	bResourceLoaded = true;

	if (not mm::String::IsEmpty(CameraFile))
	{
		CameraResource <<= fw::CommonResource::Request(ui::Mem_Resource, mm::Str128::Format("camera/%s.gcp", CameraFile));
		bResourceLoaded = false;
	}

	if (not mm::String::IsEmpty(EffectFile))
	{
		EffectResource <<= fw::RenderResource::Request(ui::Mem_Resource, mm::Str128::Format("effect/bc/%s.wiefb", EffectFile));
		bResourceLoaded = false;
	}

	Cameras.Initialize(GfMem_Program);

	ml::SceneAccSystem SystemAcc;

	SystemAcc.SetOutputView(ViewIndex);
}

GfMenuModelView::~GfMenuModelView()
{
	ml::SceneAccSystem SystemAcc;

	SystemAcc.SetOutputView(0);

	MotionCamera = nullptr;

	if (EffectPack)
	{
		fw::EffectManager& EffectManager = fw::EffectManager::Get();

		for (GfMenuModelViewEffect& EffectInfo : EffectInfos)
		{
			if (EffectInfo.EffectHandle)
			{
				EffectManager.Remove(EffectInfo.EffectHandle);
			}
		}
	}

	for (GfMenuModelViewObj& ObjInfo : ObjInfos)
	{
		GfObjUtil::Destroy(ObjInfo.ObjHandle);
	}

	for (fw::Camera* Camera : Cameras)
	{
		if (Camera->IsEnabled())
		{
			Camera->Pop(ViewIndex);
		}
	}
}

void GfMenuModelView::Update()
{
	if (not bResourceLoaded)
	{
		if ((not CameraResource or CameraResource->IsLoaded()) and (not EffectResource or EffectResource->IsLoaded()))
		{
			if (CameraResource)
			{
				const gf::bin::GfGimmickCamera* BinCamera = mm::Cast<gf::bin::GfGimmickCamera>(CameraResource->GetAssetData());

				if (BinCamera->Magic == gf::bin::GCP_MAGIC and BinCamera->Size == CameraResource->GetAssetSize() and BinCamera->KeyFrameCount > 0)
				{
					Cameras.Expand(BinCamera->KeyFrameCount);

					for (uint32 i = 0; i < BinCamera->KeyFrameCount; ++i)
					{
						GfMenuModelViewCamera* Camera = mm::New<GfMenuModelViewCamera>(MM_TAG_ALLOC(GfMem_Program), BinCamera->KeyFrames[i].Position, BinCamera->KeyFrames[i].Rotation);

						Cameras.Add() <<= Camera;
					}

					if (Cameras[0]->Push(ViewIndex))
					{
						CameraStack.Add(0);
					}
				}
			}

			if (EffectResource)
			{
				EffectPack <<= fw::EffectPack::Create(EffectResource->GetAssetData(), EffectResource->GetAssetSize(), "ui_effect", false);
			}

			bResourceLoaded = true;
		}
	}

	for (GfMenuModelViewObj& ObjInfo : ObjInfos)
	{
		if (ObjInfo.Control.IsBusy())
		{
			GfObjAcc ObjAcc(ObjInfo.ObjHandle);
			fw::Transform& LocalTransform = GetTransformLocal(ObjInfo.ObjHandle);

			ObjInfo.Control.Update(GfMenuManager::GetUpdateDeltaTime());

			mm::Vec3 Position;

			Position.X = ObjInfo.Control.GetValue(GfMenuModelViewControlChannel_PositionX);
			Position.Y = ObjInfo.Control.GetValue(GfMenuModelViewControlChannel_PositionY);
			Position.Z = ObjInfo.Control.GetValue(GfMenuModelViewControlChannel_PositionZ);

			mm::Vec3 Rotation = mm::Quat::ToRollPitchYaw(LocalTransform.Rotation);

			Rotation.Y = ObjInfo.Control.GetValue(GfMenuModelViewControlChannel_Rotation);

			mm::Vec3 Scale;

			Scale.X = ObjInfo.Control.GetValue(GfMenuModelViewControlChannel_ScaleX);
			Scale.Y = ObjInfo.Control.GetValue(GfMenuModelViewControlChannel_ScaleY);
			Scale.Z = ObjInfo.Control.GetValue(GfMenuModelViewControlChannel_ScaleZ);

			float Alpha = ObjInfo.Control.GetValue(GfMenuModelViewControlChannel_Alpha);
			float VanishRatio = ObjInfo.Control.GetValue(GfMenuModelViewControlChannel_VanishRatio);

			LocalTransform.Position = Position;
			LocalTransform.Rotation = mm::Quat::RollPitchYaw(Rotation);

			ObjAcc.SetModelScaleForMenu(Scale);
			ObjAcc.SetAlpha(GfObjAlphaType_Normal, Alpha);
			ObjAcc.SetVolumeFadeRatio(0, VanishRatio);
		}
	}

	fw::EffectManager& EffectManager = fw::EffectManager::Get();

	for (GfMenuModelViewEffect& EffectInfo : EffectInfos)
	{
		if (EffectInfo.EffectHandle)
		{
			if (EffectManager.IsAlive(EffectInfo.EffectHandle))
			{
				if (EffectInfo.ObjHandle)
				{
					GfObjAcc ObjAcc(EffectInfo.ObjHandle);

					if (ObjAcc)
					{
						const fw::Transform& Transform = ObjAcc.GetWorldTransform();

						EffectManager.SetMatrix(EffectInfo.EffectHandle, mm::Mat44::RotationTranslation(Transform.Rotation, Transform.Position));
					}
				}
			}
			else
			{
				EffectInfo.EffectHandle = fw::EffectHandle();
				EffectInfo.ObjHandle = GfObjHandle();
			}
		}
	}
}

GfObjHandle GfMenuModelView::AddDriver(uint32 InDriverId, const fw::Transform& InTransform, const char* InModelResource, bool bInFadeIn)
{
	if (ObjInfos.IsFull())
	{
		return GfObjHandle();
	}

	GfObjParamsDriver ObjParams;

	ObjParams.Use = GfObjUse_UI;
	ObjParams.Layer = GfObjLayer_UI1;
	ObjParams.ViewIndex = ViewIndex;
	ObjParams.Id = InDriverId;
	ObjParams.ModelResource = InModelResource;
	ObjParams.Position = InTransform.Position;
	ObjParams.Rotation = mm::Quat::ToRollPitchYaw(InTransform.Rotation);
	ObjParams.bPosition = true;
	ObjParams.bFadeIn = bInFadeIn;
	ObjParams.bModelCameraFade = false;

	GfMenuModelViewObj& ObjInfo = ObjInfos.Add();

	ObjInfo.ObjHandle = GfObjFactory::CreateDriver(ObjParams);

	return ObjInfo.ObjHandle;
}

GfObjHandle GfMenuModelView::AddBlade(uint32 InBladeId, const fw::Transform& InTransform, const char* InModelResource, bool bInFadeIn)
{
	if (ObjInfos.IsFull())
	{
		return GfObjHandle();
	}

	GfObjParamsBlade ObjParams;

	ObjParams.Use = GfObjUse_UI;
	ObjParams.Layer = GfObjLayer_UI1;
	ObjParams.ViewIndex = ViewIndex;
	ObjParams.Id = InBladeId;
	ObjParams.ModelResource = InModelResource;
	ObjParams.Scale = GfDataBlade::GetScale(InBladeId);
	ObjParams.Position = InTransform.Position;
	ObjParams.Rotation = mm::Quat::ToRollPitchYaw(InTransform.Rotation);
	ObjParams.bPosition = true;
	ObjParams.bFadeIn = bInFadeIn;

	GfMenuModelViewObj& ObjInfo = ObjInfos.Add();

	ObjInfo.ObjHandle = GfObjFactory::CreateBlade(ObjParams);

	return ObjInfo.ObjHandle;
}

void GfMenuModelView::SendObjCommand(GfObjHandle InObjHandle, const char* InCommand)
{
	if (GfObj* Obj = GfObjUtil::GetObj(InObjHandle))
	{
		if (GfComAsm* AsmComponent = Obj->GetAsmComponent())
		{
			if (not AsmComponent->ExecCommand(InCommand))
			{
				anm::AsmBlendParams BlendParams;

				BlendParams.Duration = 0.2f;
				BlendParams.Curve = anm::AsmBlendCurve_Linear;
				BlendParams.Mode = anm::AsmBlendMode_Fade;

				AsmComponent->BlendState("S_idle", BlendParams);
			}
		}
	}
}

void GfMenuModelView::DeleteObj(GfObjType InObjType, uint32 InObjId)
{
	for (auto Iter = ObjInfos.Iter(); Iter; ++Iter)
	{
		const GfMenuModelViewObj& ObjInfo = *Iter;
		GfObjAcc ObjAcc(ObjInfo.ObjHandle);

		if (ObjAcc.GetType() == InObjType and ObjAcc.GetId() == InObjId)
		{
			GfObjUtil::Destroy(ObjInfo.ObjHandle);

			Iter.RemoveCurrent();

			break;
		}
	}
}

void GfMenuModelView::DeleteObj(GfObjHandle InObjHandle)
{
	for (auto Iter = ObjInfos.Iter(); Iter; ++Iter)
	{
		const GfMenuModelViewObj& ObjInfo = *Iter;

		if (ObjInfo.ObjHandle == InObjHandle)
		{
			GfObjUtil::Destroy(ObjInfo.ObjHandle);

			Iter.RemoveCurrent();

			break;
		}
	}
}

void GfMenuModelView::AttachObj(GfObjHandle InObjHandle, GfObjHandle InAttachObjHandle, const char* InBoneName)
{
	if (GfObj* Obj = GfObjUtil::GetObj(InObjHandle))
	{
		if (GfComTransform* TransformComponent = Obj->GetTransformComponent())
		{
			if (GfObj* AttachObj = GfObjUtil::GetObj(InAttachObjHandle))
			{
				if (GfComModel* AttachModelComponent = AttachObj->GetModelComponent())
				{
					AttachModelComponent->AddBoneFrame(InBoneName, TransformComponent->GetRootFrame());
				}
			}
		}
	}
}

void GfMenuModelView::SetObjDisp(GfObjHandle InGfObjHandle, bool bInEnable)
{
	GfObjAcc ObjAcc(InGfObjHandle);

	ObjAcc.SetDisp(GfObjDispFlag_Menu, bInEnable);
}

void GfMenuModelView::SetObjScale(GfObjHandle InGfObjHandle, const mm::Vec3& InScale)
{
	GfObjAcc ObjAcc(InGfObjHandle);

	ObjAcc.SetModelScaleForMenu(InScale);
}

void GfMenuModelView::SetObjVanishParams(GfObjHandle InGfObjHandle, uint32 InId)
{
	if (not InId)
	{
		return;
	}

	if (const GfMenuModelViewObj* ObjInfo = GetObjInfo(InGfObjHandle))
	{
		ml::DrMdoVolumeFadeParams Params;

		if (fw::EffectManager::Get().GetVolumeFadeParams(InId, Params))
		{
			GfObjAcc ObjAcc(ObjInfo->ObjHandle);

			ObjAcc.SetVolumeFadeParams(NO_INDEX, Params);
		}
	}
}

void GfMenuModelView::SetObjVanishRatio(GfObjHandle InGfObjHandle, float InRatio)
{
	if (const GfMenuModelViewObj* ObjInfo = GetObjInfo(InGfObjHandle))
	{
		GfObjAcc ObjAcc(ObjInfo->ObjHandle);

		ObjAcc.SetVolumeFadeRatio(NO_INDEX, InRatio);
	}
}

GfObjHandle GfMenuModelView::FindObj(GfObjType InObjType, uint32 InObjId) const
{
	for (const GfMenuModelViewObj& ObjInfo : ObjInfos)
	{
		GfObjAcc ObjAcc(ObjInfo.ObjHandle);

		if (ObjAcc.GetType() == InObjType and ObjAcc.GetId() == InObjId)
		{
			return ObjInfo.ObjHandle;
		}
	}

	return GfObjHandle();
}

GfObjHandle GfMenuModelView::FindMapObj(uint32 InIndex) const
{
	return FindObj(GfObjType_UI, GetMapObjId(InIndex));
}

bool GfMenuModelView::CheckObj(GfObjType InObjType, uint32 InObjId) const
{
	for (const GfMenuModelViewObj& ObjInfo : ObjInfos)
	{
		GfObjAcc ObjAcc(ObjInfo.ObjHandle);

		if (ObjAcc.GetType() == InObjType and ObjAcc.GetId() == InObjId)
		{
			return GfObjUtil::IsUpdate(ObjInfo.ObjHandle);
		}
	}

	return false;
}

const char* GfMenuModelView::GetObjAnimState(GfObjHandle InObjHandle) const
{
	if (const GfMenuModelViewObj* ObjInfo = GetObjInfo(InObjHandle))
	{
		if (GfObj* Obj = GfObjUtil::GetObj(ObjInfo->ObjHandle))
		{
			if (GfComAsm* AsmComponent = Obj->GetAsmComponent())
			{
				return AsmComponent->GetState();
			}
		}
	}

	return nullptr;
}

void GfMenuModelView::StartObjControl(const GfMenuModelViewControlParams& InParams)
{
	if (GfMenuModelViewObj* ObjInfo = GetObjInfo(InParams.ObjHandle))
	{
		GfMenuModelViewControlParams StartParams(InParams.ObjHandle, 0.0f, false);

		ObjInfo->Control.Start(InParams.Duration, 1.0f, InParams.bLoop, InParams.CurveType);

		for (uint32 i = 0; i < GfMenuModelViewControlChannel_COUNT; ++i)
		{
			ObjInfo->Control.SetRange(i, StartParams.Values[i], InParams.Values[i]);
		}

		GfObjAcc ObjAcc(InParams.ObjHandle);

		ObjAcc.SetDisp(GfObjDispFlag_Menu, true);
	}
}

bool GfMenuModelView::IsObjControlBusy(GfObjHandle InObjHandle) const
{
	if (const GfMenuModelViewObj* ObjInfo = GetObjInfo(InObjHandle))
	{
		return ObjInfo->Control.IsBusy();
	}

	return false;
}

void GfMenuModelView::AddMapObj(uint32 InIndex)
{
	if (ObjInfos.IsFull())
	{
		return;
	}

	if (uint32 ObjId = GetMapObjId(InIndex))
	{
		GfObjParamsUI ObjParams;

		ObjParams.Id = ObjId;
		ObjParams.ViewIndex = ViewIndex;
		ObjParams.bFadeIn = true;

		GfMenuModelViewObj& ObjInfo = ObjInfos.Add();

		ObjInfo.ObjHandle = GfObjFactory::CreateUIObj(ObjParams);
	}
}

uint32 GfMenuModelView::GetMapObjId(uint32 InIndex) const
{
	if (InIndex == 0 or InIndex > MNU_ModelView_obj_model_COUNT)
	{
		return 0;
	}

	return MNU_ModelView_obj_model(Id, InIndex - 1);
}

void GfMenuModelView::PlayEffect(uint32 InIndex, const char* InName, GfObjHandle InObjHandle)
{
	if (not EffectPack)
	{
		return;
	}

	fw::EffectManager& EffectManager = fw::EffectManager::Get();
	GfMenuModelViewEffect& EffectInfo = EffectInfos[InIndex];

	if (EffectInfo.EffectHandle)
	{
		return;
	}

	if (fw::EffectHandle EffectHandle = EffectManager.Create(InName, EffectPack))
	{
		EffectManager.SetViewIndex(EffectHandle, ViewIndex);

		EffectInfo.EffectHandle = EffectHandle;
		EffectInfo.ObjHandle = InObjHandle;
	}
}

void GfMenuModelView::PlayEffectCaster(uint32 InIndex, const char* InName, GfObjHandle InObjHandle)
{
	if (not EffectPack)
	{
		return;
	}

	fw::EffectManager& EffectManager = fw::EffectManager::Get();
	GfMenuModelViewEffect& EffectInfo = EffectInfos[InIndex];

	if (EffectInfo.EffectHandle)
	{
		return;
	}

	if (fw::EffectHandle EffectHandle = EffectManager.Create(InName, EffectPack))
	{
		EffectManager.SetViewIndex(EffectHandle, ViewIndex);

		EffectInfo.EffectHandle = EffectHandle;

		GfObj* Obj = GfObjUtil::GetObj(InObjHandle);

		EffectManager.SetCaster(EffectHandle, Obj->GetEffectCasterComponent()->GetCaster(), 1.0f);
	}
}

void GfMenuModelView::StopEffect(uint32 InIndex)
{
	GfMenuModelViewEffect& EffectInfo = EffectInfos[InIndex];

	if (EffectInfo.EffectHandle)
	{
		fw::EffectManager::Get().Dead(EffectInfo.EffectHandle);
	}
}

void GfMenuModelView::RemoveEffect(uint32 InIndex)
{
	GfMenuModelViewEffect& EffectInfo = EffectInfos[InIndex];

	if (EffectInfo.EffectHandle)
	{
		fw::EffectManager::Get().Kill(EffectInfo.EffectHandle);

		EffectInfo.EffectHandle = fw::EffectHandle();
	}
}

uint32 GfMenuModelView::AddCamera(fw::Camera* InCamera)
{
	uint32 Index = Cameras.GetSize();

	Cameras.Add(InCamera);

	return Index;
}

void GfMenuModelView::ResetCamera(uint32 InIndex, float InBlendTime)
{
	for (fw::Camera* Camera : Cameras)
	{
		if (Camera->IsEnabled())
		{
			Camera->Pop(ViewIndex);
		}
	}

	CameraStack.Clear();

	PushCamera(InIndex, InBlendTime);
}

void GfMenuModelView::PushCamera(uint32 InIndex, float InBlendTime)
{
	if (InIndex < Cameras.GetSize())
	{
		fw::Camera* Camera = Cameras[InIndex];

		if (not Camera->IsEnabled())
		{
			if (Camera->Push(ViewIndex, InBlendTime))
			{
				CameraStack.Add(InIndex);
			}
		}
	}
}

void GfMenuModelView::PopCamera(float InBlendTime)
{
	uint32 CameraIndex = CameraStack.Pop();

	Cameras[CameraIndex]->Pop(ViewIndex, InBlendTime);
}

void GfMenuModelView::SetCameraPos(uint32 InIndex, const mm::Vec3& InPosition)
{
	if (InIndex < Cameras.GetSize())
	{
		if (GfMenuModelViewCamera* Camera = mm::RTTI::Cast<GfMenuModelViewCamera>(Cameras[InIndex].Get()))
		{
			Camera->SetPosition(InPosition);
		}
	}
}

void GfMenuModelView::SetCameraYaw(uint32 InIndex, float InYaw)
{
	if (InIndex < Cameras.GetSize())
	{
		if (GfMenuModelViewCamera* Camera = mm::RTTI::Cast<GfMenuModelViewCamera>(Cameras[InIndex].Get()))
		{
			Camera->SetYaw(InYaw);
		}
	}
}

void GfMenuModelView::PlayCameraMotion(const char* InName, const mm::Vec3& InPosition, float InRotation)
{
	if (mm::String::IsNullOrEmpty(InName))
	{
		return;
	}

	GfGimmickCamera* Camera = GfGimmickCamera::Create(InName, InPosition, InRotation);

	Camera->SetNearClip(0.01f);
	Camera->Play();
	Camera->Push(ViewIndex, 0.5f);

	MotionCamera <<= Camera;
}

void GfMenuModelView::StopCameraMotion()
{
	if (not MotionCamera)
	{
		return;
	}

	MotionCamera->Pop(ViewIndex, 0.5f);

	mm::SafeRelease(MotionCamera);
}

const mm::Vec3& GfMenuModelView::GetCameraPos(uint32 InIndex) const
{
	if (InIndex < Cameras.GetSize())
	{
		if (GfMenuModelViewCamera* Camera = mm::RTTI::Cast<GfMenuModelViewCamera>(Cameras[InIndex].Get()))
		{
			return Camera->GetPosition();
		}
	}

	return mm::Vec3::Zero;
}

const mm::Vec3& GfMenuModelView::GetCameraRot(uint32 InIndex) const
{
	if (InIndex < Cameras.GetSize())
	{
		if (GfMenuModelViewCamera* Camera = mm::RTTI::Cast<GfMenuModelViewCamera>(Cameras[InIndex].Get()))
		{
			return Camera->GetRotation();
		}
	}

	return mm::Vec3::Zero;
}

GfMenuModelViewObj* GfMenuModelView::GetObjInfo(GfObjHandle InObjHandle)
{
	for (GfMenuModelViewObj& ObjInfo : ObjInfos)
	{
		if (ObjInfo.ObjHandle == InObjHandle)
		{
			return &ObjInfo;
		}
	}

	return nullptr;
}

const GfMenuModelViewObj* GfMenuModelView::GetObjInfo(GfObjHandle InObjHandle) const
{
	for (const GfMenuModelViewObj& ObjInfo : ObjInfos)
	{
		if (ObjInfo.ObjHandle == InObjHandle)
		{
			return &ObjInfo;
		}
	}

	return nullptr;
}

bool GfMenuModelView::IsLoading() const
{
	if (not bResourceLoaded)
	{
		return true;
	}

	for (const GfMenuModelViewObj& ObjInfo : ObjInfos)
	{
		if (not GfObjUtil::IsUpdate(ObjInfo.ObjHandle))
		{
			return true;
		}
	}

	return false;
}

GfMenuModelViewControlParams::GfMenuModelViewControlParams(GfObjHandle InObjHandle, float InDuration, bool bInLoop)
{
	ObjHandle = InObjHandle;
	Duration = InDuration;
	bLoop = bInLoop;

	GfObjAcc ObjAcc(InObjHandle);

	const fw::Transform& LocalTransform = GfMenuModelView::GetTransformLocal(InObjHandle);
	mm::Vec3 Position = LocalTransform.Position;
	mm::Vec3 Rotation = mm::Quat::ToRollPitchYaw(LocalTransform.Rotation);
	mm::Vec3 Scale = ObjAcc.GetModelScale3D();
	float Alpha = ObjAcc.GetAlpha(GfObjAlphaType_Normal);
	float VanishRatio = ObjAcc.GetVolumeFadeRatio(0);

	Values[GfMenuModelViewControlChannel_PositionX] = Position.X;
	Values[GfMenuModelViewControlChannel_PositionY] = Position.Y;
	Values[GfMenuModelViewControlChannel_PositionZ] = Position.Z;
	Values[GfMenuModelViewControlChannel_ScaleX] = Scale.X;
	Values[GfMenuModelViewControlChannel_ScaleY] = Scale.Y;
	Values[GfMenuModelViewControlChannel_ScaleZ] = Scale.Z;
	Values[GfMenuModelViewControlChannel_Alpha] = Alpha;
	Values[GfMenuModelViewControlChannel_Rotation] = Rotation.Y;
	Values[GfMenuModelViewControlChannel_VanishRatio] = VanishRatio;
}

void GfMenuModelViewControlParams::SetAddPosX(float InAdd)
{
	fw::Transform& LocalTransform = GfMenuModelView::GetTransformLocal(ObjHandle);

	Values[GfMenuModelViewControlChannel_PositionX] = LocalTransform.Position.X + InAdd;
}

void GfMenuModelViewControlParams::SetAddPosY(float InAdd)
{
	fw::Transform& LocalTransform = GfMenuModelView::GetTransformLocal(ObjHandle);

	Values[GfMenuModelViewControlChannel_PositionY] = LocalTransform.Position.Y + InAdd;
}

void GfMenuModelViewControlParams::SetAddPosZ(float InAdd)
{
	fw::Transform& LocalTransform = GfMenuModelView::GetTransformLocal(ObjHandle);

	Values[GfMenuModelViewControlChannel_PositionZ] = LocalTransform.Position.Z + InAdd;
}

void GfMenuModelViewControlParams::SetMovePosX(float InTo)
{
	Values[GfMenuModelViewControlChannel_PositionX] = InTo;
}

void GfMenuModelViewControlParams::SetMovePosX(float InFrom, float InTo)
{
	fw::Transform& LocalTransform = GfMenuModelView::GetTransformLocal(ObjHandle);

	LocalTransform.Position.X = InFrom;

	Values[GfMenuModelViewControlChannel_PositionX] = InTo;
}

void GfMenuModelViewControlParams::SetMovePosY(float InTo)
{
	Values[GfMenuModelViewControlChannel_PositionY] = InTo;
}

void GfMenuModelViewControlParams::SetMovePosY(float InFrom, float InTo)
{
	fw::Transform& LocalTransform = GfMenuModelView::GetTransformLocal(ObjHandle);

	LocalTransform.Position.Y = InFrom;

	Values[GfMenuModelViewControlChannel_PositionY] = InTo;
}

void GfMenuModelViewControlParams::SetMovePosZ(float InTo)
{
	Values[GfMenuModelViewControlChannel_PositionZ] = InTo;
}

void GfMenuModelViewControlParams::SetMovePosZ(float InFrom, float InTo)
{
	fw::Transform& LocalTransform = GfMenuModelView::GetTransformLocal(ObjHandle);

	LocalTransform.Position.Z = InFrom;

	Values[GfMenuModelViewControlChannel_PositionZ] = InTo;
}

void GfMenuModelViewControlParams::SetMoveRot(float InTo)
{
	Values[GfMenuModelViewControlChannel_Rotation] = InTo;
}

void GfMenuModelViewControlParams::SetMoveScaleX(float InTo)
{
	Values[GfMenuModelViewControlChannel_ScaleX] = InTo;
}

void GfMenuModelViewControlParams::SetMoveScaleX(float InFrom, float InTo)
{
	GfObjAcc ObjAcc(ObjHandle);
	mm::Vec3 Scale = ObjAcc.GetModelScale3D();

	Scale.X = InFrom;

	ObjAcc.SetModelScaleForMenu(Scale);

	Values[GfMenuModelViewControlChannel_ScaleX] = InTo;
}

void GfMenuModelViewControlParams::SetMoveScaleY(float InTo)
{
	Values[GfMenuModelViewControlChannel_ScaleY] = InTo;
}

void GfMenuModelViewControlParams::SetMoveScaleY(float InFrom, float InTo)
{
	GfObjAcc ObjAcc(ObjHandle);
	mm::Vec3 Scale = ObjAcc.GetModelScale3D();

	Scale.Y = InFrom;

	ObjAcc.SetModelScaleForMenu(Scale);

	Values[GfMenuModelViewControlChannel_ScaleY] = InTo;
}

void GfMenuModelViewControlParams::SetMoveScaleZ(float InTo)
{
	Values[GfMenuModelViewControlChannel_ScaleZ] = InTo;
}

void GfMenuModelViewControlParams::SetMoveScaleZ(float InFrom, float InTo)
{
	GfObjAcc ObjAcc(ObjHandle);
	mm::Vec3 Scale = ObjAcc.GetModelScale3D();

	Scale.Z = InFrom;

	ObjAcc.SetModelScaleForMenu(Scale);

	Values[GfMenuModelViewControlChannel_ScaleZ] = InTo;
}

void GfMenuModelViewControlParams::SetMoveAlpha(float InTo)
{
	Values[GfMenuModelViewControlChannel_Alpha] = InTo;
}

void GfMenuModelViewControlParams::SetMoveVanish(float InTo)
{
	Values[GfMenuModelViewControlChannel_VanishRatio] = InTo;
}
