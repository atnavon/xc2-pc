#include "GfObjAcc.h"

#include "GfAppendHandles.h"
#include "GfAssetManager.h"
#include "GfBdat_RSC_En.h"
#include "GfComCollider.h"
#include "GfComModel.h"
#include "GfComProperty.h"
#include "GfComTransform.h"
#include "GfDataEnemy.h"
#include "GfDataObjAcc.h"
#include "GfMessage.h"
#include "GfMountManager.h"
#include "GfObj.h"
#include "GfObjManager.h"
#include "GfObjSetupEnemy.h"
#include "GfObjSetupMap.h"
#include "GfObjUtil.h"

#include "anm/Pose.h"
#include "anm/Skeleton.h"
#include "anm/Transform.h"

#include "btl/Character.h"
#include "btl/CharacterManager.h"

#include "fw/ColiObj.h"
#include "fw/Framework.h"
#include "fw/ModelObj.h"
#include "fw/Transform.h"

#include "ml/SceneAccEtcParams.h"
#include "ml/SceneAccModel.h"
#include "ml/SceneAccModelParts.h"
#include "ml/SceneAccVolumeFade.h"
#include "ml/SceneObjModel.h"

GfObjAcc::GfObjAcc(GfObj* InObj)
{
	Obj = InObj;

	if (InObj)
	{
		ObjInfo = GfObjManager::GetObjInfo(InObj->GetObjHandle());
	}
}

GfObjAcc::GfObjAcc(GfObjHandle InHandle)
{
	ObjInfo = GfObjManager::GetObjInfo(InHandle);

	if (ObjInfo)
	{
		Obj = ObjInfo->Obj;
	}
}

void GfObjAcc::SetUserData(GfObjUserDataType InType, void* InUserData)
{
	if (ObjInfo)
	{
		ObjInfo->UserData[InType] = InUserData;
	}
}

void* GfObjAcc::GetUserData(GfObjUserDataType InType) const
{
	if (ObjInfo)
	{
		return ObjInfo->UserData[InType];
	}

	return nullptr;
}

bool GfObjAcc::SetFlag(GfObjFlag InFlag, bool bInValue)
{
	return GfObjUtil::SetFlag(ObjInfo, InFlag, bInValue);
}

bool GfObjAcc::TestFlag(GfObjFlag InFlag, bool bInPrev) const
{
	return GfObjUtil::TestFlag(ObjInfo, InFlag, bInPrev);
}

void GfObjAcc::SetAttribute(GfObjAttributeFlag InFlag, bool bInValue)
{
	if (Obj)
	{
		Obj->SetAttributeFlag(InFlag, bInValue);
	}
}

bool GfObjAcc::TestAttribute(GfObjAttributeFlag InFlag) const
{
	if (Obj)
	{
		return Obj->TestAttributeFlag(InFlag);
	}

	return false;
}

GfObjLayer GfObjAcc::GetLayer() const
{
	if (Obj)
	{
		return (GfObjLayer)Obj->GetLayerIndex();
	}

	return GfObjLayer_Game1;
}

uint8 GfObjAcc::GetViewIndex() const
{
	if (not ObjInfo)
	{
		return 0;
	}

	return ObjInfo->ViewIndex;
}

GfObjHandle GfObjAcc::GetHandle() const
{
	if (not ObjInfo)
	{
		return GfObjHandle();
	}

	return ObjInfo->Handle;
}

GfObj* GfObjAcc::GetObj() const
{
	return Obj;
}

GfObjInfo* GfObjAcc::GetObjInfo() const
{
	return ObjInfo;
}

GfObjSetup* GfObjAcc::GetObjSetup() const
{
	return GfObjUtil::GetSetup(GetHandle());
}

GfObjType GfObjAcc::GetType() const
{
	if (not Obj)
	{
		return GfObjType_None;
	}

	return Obj->GetType();
}

uint32 GfObjAcc::GetId() const
{
	if (not Obj)
	{
		return 0;
	}

	switch (Obj->GetType())
	{
		case GfObjType_Driver:
		case GfObjType_Blade:
		case GfObjType_Npc:
		case GfObjType_Mob:
		case GfObjType_Gimmick:
		case GfObjType_FieldObj:
		case GfObjType_DriverWeapon:
		case GfObjType_UI:
		{
			return GetObjSetup()->Id;
		}
		case GfObjType_Map:
		{
			return GfObjUtil::GetSetupMap(GetHandle())->MapJumpId;
		}
		case GfObjType_Enemy:
		{
			return GfObjUtil::GetSetupEnemy(GetHandle())->ArrangeId;
		}
	}

	return 0;
}

GfAssetHandle GfObjAcc::GetAssetHandle() const
{
	if (not ObjInfo)
	{
		return GfAssetHandle();
	}

	return ObjInfo->AssetHandle;
}

uint32 GfObjAcc::GetMultiBindId() const
{
	if (ObjInfo)
	{
		return ObjInfo->MultiBindId;
	}

	return 0;
}

uint32 GfObjAcc::GetBladeId() const
{
	if (GfObjSetupEnemy* Setup = GfObjUtil::GetSetupEnemy(GetHandle()))
	{
		if (GfObjUseIsEnemyBlade(Setup->Use))
		{
			return GfDataEnemy::GetBladeId(GetId());
		}
	}

	return GetId();
}

uint32 GfObjAcc::GetEnemyResourceId() const
{
	if (not Obj)
	{
		return 0;
	}

	if (Obj->GetType() != GfObjType_Enemy)
	{
		return 0;
	}

	return GfObjUtil::GetSetupEnemy(GetHandle())->Id;
}

uint32 GfObjAcc::GetPartyIndex() const
{
	if (ObjInfo)
	{
		return GfObjUtil::GetPartyIndex(ObjInfo->Handle);
	}

	return NO_INDEX;
}

void GfObjAcc::AddApplyParam()
{
	GfObjManager::Get().AddApplyParamObj(Obj);
}

bool GfObjAcc::GetObjPosRot(mm::Vec3& OutPosition, float& OutRotation) const
{
	if (Obj)
	{
		if (GfComTransform* TransformComponent = Obj->GetTransformComponent())
		{
			const fw::Transform& Transform = TransformComponent->GetSyncedTransform();

			OutPosition = Transform.Position;
			OutRotation = 0.0f;

			mm::Vec3 ForwardVec = mm::Quat::Rotate(Transform.Rotation, -mm::Vec3::UnitZ);

			if (not mm::Math::IsNearlyZero(ForwardVec.X) or not mm::Math::IsNearlyZero(ForwardVec.Z))
			{
				OutRotation  = -mm::Math::ATan2(ForwardVec.X, -ForwardVec.Z);
			}

			return true;
		}
	}

	OutPosition = mm::Vec3::Zero;
	OutRotation = 0.0f;

	return false;
}

const fw::Transform& GfObjAcc::GetWorldTransform() const
{
	if (Obj)
	{
		if (GfComTransform* TransformComponent = Obj->GetTransformComponent())
		{
			return TransformComponent->GetSyncedTransform();
		}
	}

	return fw::Transform::Identity;
}

const fw::Transform& GfObjAcc::GetWorldTransformNoSync() const
{
	if (Obj)
	{
		if (GfComTransform* TransformComponent = Obj->GetTransformComponent())
		{
			return TransformComponent->GetTransform();
		}
	}

	return fw::Transform::Identity;
}

uint16 GfObjAcc::GetBoneIndex(const char* InName) const
{
	if (Obj)
	{
		if (GfComModel* ModelComponent = Obj->GetModelComponent())
		{
			if (const anm::Skeleton* Skeleton = ModelComponent->GetSkeleton())
			{
				for (uint32 i = 0; i < Skeleton->GetBones().GetSize(); ++i)
				{
					if (mm::String::Equals(InName, Skeleton->GetBones()[i].Name))
					{
						return i;
					}
				}
			}
		}
	}

	return NO_INDEX;
}

bool GfObjAcc::GetBoneTransformByIndex(fw::Transform& OutTransform, uint16 InIndex) const
{
	if (InIndex == NO_INDEX)
	{
		return false;
	}

	if (not Obj)
	{
		return false;
	}

	if (GfComModel* ModelComponent = Obj->GetModelComponent())
	{
		if (anm::Pose* Pose = ModelComponent->GetPose())
		{
			const anm::Transform& BoneTransform = Pose->GetBoneMS(InIndex);

			OutTransform = fw::Transform::Mul(GetWorldTransform(), fw::Transform(BoneTransform.Position, BoneTransform.Rotation), ModelComponent->GetScale());

			return true;
		}
	}

	return false;
}

bool GfObjAcc::GetBoneTransformByName(fw::Transform& OutTransform, const char* InName) const
{
	return GetBoneTransformByIndex(OutTransform, GetBoneIndex(InName));
}

bool GfObjAcc::IsLayerPause() const
{
	return fw::Framework::Get().IsLayerPause(GetLayer());
}

bool GfObjAcc::IsValidModel() const
{
	if (not Obj)
	{
		return false;
	}

	return Obj->GetModelComponent() != nullptr;
}

bool GfObjAcc::IsValidTransform() const
{
	if (not Obj)
	{
		return false;
	}

	return Obj->GetTransformComponent() != nullptr;
}

bool GfObjAcc::IsMasterObjValid() const
{
	if (ObjInfo)
	{
		if (GfObjUtil::IsValid(ObjInfo->MasterObjHandle))
		{
			if (not GfObjUtil::IsUpdate(ObjInfo->MasterObjHandle))
			{
				return false;
			}
		}
	}

	return true;
}

bool GfObjAcc::IsLoadedWaitOk() const
{
	if (not IsMasterObjValid())
	{
		return false;
	}

	if (TestFlag(GfObjFlag_Stay) and not TestFlag(GfObjFlag_Staying))
	{
		return false;
	}

	return true;
}

void GfObjAcc::SetModelScale(float InScale)
{
	if (not Obj)
	{
		return;
	}

	ObjInfo->Scale = mm::Vec3(InScale);

	if (GfComModel* ModelComponent = Obj->GetModelComponent())
	{
		ModelComponent->SetScale(InScale);
	}
}

void GfObjAcc::SetModelScaleForMenu(const mm::Vec3& InScale)
{
	if (not Obj)
	{
		return;
	}

	ObjInfo->Scale = InScale;

	if (GfComModel* ModelComponent = Obj->GetModelComponent())
	{
		if (fw::ModelObj* ModelObj = ModelComponent->GetModelObj())
		{
			if (ml::SceneObjModel* SceneObj = ModelObj->GetSceneObj())
			{
				mm::Vec3 Scale = InScale;

				if (ObjInfo->Setup)
				{
					Scale *= ObjInfo->Setup->Scale.X;
				}

				if (GfObj* ParentObj = GfObjUtil::GetParentObj(Obj))
				{
					if (GfObjInfo* ParentObjInfo = GfObjManager::GetObjInfo(ParentObj->GetObjHandle()))
					{
						if (ParentObjInfo->Setup)
						{
							Scale *= ParentObjInfo->Setup->Scale.X;
						}
					}
				}

				SceneObj->SetScale(Scale);
			}
		}
	}
}

float GfObjAcc::GetModelScale() const
{
	if (ObjInfo)
	{
		return ObjInfo->Scale.X;
	}

	return 1.0f;
}

mm::Vec3 GfObjAcc::GetModelScale3D() const
{
	if (ObjInfo)
	{
		return ObjInfo->Scale;
	}

	return mm::Vec3::One;
}

float GfObjAcc::GetModelRadius() const
{
	if (Obj)
	{
		if (GfComModel* ModelComponent = Obj->GetModelComponent())
		{
			if (fw::ModelObj* ModelObj = ModelComponent->GetModelObj())
			{
				if (ml::SceneObjModel* SceneObj = ModelObj->GetSceneObj())
				{
					return SceneObj->GetRadius();
				}
			}
		}
	}

	return 0.0f;
}

float GfObjAcc::GetModelAlpha() const
{
	if (Obj)
	{
		if (GfComModel* ModelComponent = Obj->GetModelComponent())
		{
			if (fw::ModelObj* ModelObj = ModelComponent->GetModelObj())
			{
				if (ml::SceneObjModel* SceneObj = ModelObj->GetSceneObj())
				{
					return SceneObj->GetAlpha();
				}
			}
		}
	}

	return 1.0f;
}

void GfObjAcc::SetModelSpeed(float InSpeed)
{
	if (not Obj)
	{
		return;
	}

	if (GfComModel* ModelComponent = Obj->GetModelComponent())
	{
		if (fw::ModelObj* ModelObj = ModelComponent->GetModelObj())
		{
			if (ml::SceneObjModel* SceneObj = ModelObj->GetSceneObj())
			{
				SceneObj->SetSpeed(InSpeed);
			}
		}
	}
}

void GfObjAcc::SetupExtraParts()
{
	if (not Obj)
	{
		return;
	}

	if (GfComModel* ModelComponent = Obj->GetModelComponent())
	{
		if (fw::ModelObj* ModelObj = ModelComponent->GetModelObj())
		{
			if (ml::SceneObjModel* SceneObj = ModelObj->GetSceneObj())
			{
				const char* PartsList[] =
				{
					"ExtraPartsA",
					"ExtraPartsB",
					"ExtraPartsC",
					"ExtraPartsD",
					"ExtraPartsE",
					"ExtraPartsF",
				};

				uint32 PartCount = 6;
				GfDataObjAcc DataAcc(GetType(), GetId());

				if (DataAcc.GetType() == GfObjType_Enemy)
				{
					uint32 EnemyResourceId = GetObjSetup()->Id;

					if (EnemyResourceId == 262)
					{
						PartsList[3] = "ExtraPartsE";
					}

					if (not RSC_En_ExtraParts5(EnemyResourceId) and not RSC_En_ExtraParts6(EnemyResourceId))
					{
						PartCount = 4;
					}
				}

				ml::SceneAccModelParts PartsAcc(SceneObj);

				for (uint32 i = 0; i < PartCount; ++i)
				{
					uint32 PartIndex = PartsAcc.GetIndex(PartsList[i]);

					if (PartIndex != NO_INDEX)
					{
						float Alpha = 0.0f;

						if (DataAcc.IsHideInitialExtraPart(i))
						{
							Alpha = 0.0f;
						}
						else if (DataAcc.IsDispInitialExtraPart(i))
						{
							Alpha = 1.0f;
						}

						PartsAcc.SetAlpha(PartIndex, Alpha);
					}
				}
			}
		}
	}
}

void GfObjAcc::ApplyDisp()
{
	if (not Obj)
	{
		return;
	}

	bool bDisp = true;

	if (ObjInfo->HideFlags)
	{
		bDisp = false;
	}
	else if (GfObj* ParentObj = GfObjUtil::GetParentObj(Obj))
	{
		if (GfObjManager::GetObjInfo(ParentObj->GetObjHandle())->HideFlags)
		{
			bDisp = false;
		}
	}

	if (GfComModel* ModelComponent = Obj->GetModelComponent())
	{
		if (fw::ModelObj* ModelObj = ModelComponent->GetModelObj())
		{
			if (ml::SceneObjModel* SceneObj = ModelObj->GetSceneObj())
			{
				SceneObj->SetDisp(bDisp);
			}
		}
	}

	if (GfObjUtil::TestFlag(ObjInfo, GfObjFlag_UpdateDisp))
	{
		GfObjUtil::SetFlag(ObjInfo, GfObjFlag_UpdateDisp, false);
	}
}

void GfObjAcc::ApplyAlpha()
{
	if (not Obj)
	{
		return;
	}

	if (GfComModel* ModelComponent = Obj->GetModelComponent())
	{
		if (fw::ModelObj* ModelObj = ModelComponent->GetModelObj())
		{
			if (ml::SceneObjModel* SceneObj = ModelObj->GetSceneObj())
			{
				SceneObj->SetAlpha(GetAlpha());
			}
		}
	}
}

void GfObjAcc::ApplyClip()
{
	if (not Obj)
	{
		return;
	}

	if (GfComModel* ModelComponent = Obj->GetModelComponent())
	{
		if (fw::ModelObj* ModelObj = ModelComponent->GetModelObj())
		{
			if (ml::SceneObjModel* SceneObj = ModelObj->GetSceneObj())
			{
				SceneObj->SetClip(TestFlag(GfObjFlag_Clip));
			}
		}
	}
}

void GfObjAcc::ApplyClipGpu()
{
	if (not Obj)
	{
		return;
	}

	if (GfComModel* ModelComponent = Obj->GetModelComponent())
	{
		if (fw::ModelObj* ModelObj = ModelComponent->GetModelObj())
		{
			if (ml::SceneObjModel* SceneObj = ModelObj->GetSceneObj())
			{
				ml::SceneAccModel ModelAcc(SceneObj);

				ModelAcc.SetGpuClip(TestFlag(GfObjFlag_GpuClip));
			}
		}
	}
}

void GfObjAcc::SetGpuClip(bool bInEnable)
{
	SetFlag(GfObjFlag_GpuClip, bInEnable);
}

void GfObjAcc::SetCameraFade(bool bInEnable)
{
	SetFlag(GfObjFlag_CameraFade, bInEnable);
}

void GfObjAcc::SetModelCameraFadeEnable(bool bInEnable)
{
	if (not Obj)
	{
		return;
	}

	if (GfComModel* ModelComponent = Obj->GetModelComponent())
	{
		if (fw::ModelObj* ModelObj = ModelComponent->GetModelObj())
		{
			if (ml::SceneObjModel* SceneObj = ModelObj->GetSceneObj())
			{
				ml::SceneAccModel ModelAcc(SceneObj);

				ModelAcc.SetCameraOverlapFadeEnable(bInEnable);
			}
		}
	}

	for (fw::UpdatableObj* ChildUpdatableObj : Obj->GetChildObjects())
	{
		if (GfObj* ChildObj = mm::RTTI::Cast<GfObj>(ChildUpdatableObj))
		{
			GfObjAcc ChildObjAcc(ChildObj);

			ChildObjAcc.SetModelCameraFadeEnable(bInEnable);
		}
	}
}

void GfObjAcc::SetModelCameraClipEnable(bool bInEnable)
{
	if (not Obj)
	{
		return;
	}

	if (GfComModel* ModelComponent = Obj->GetModelComponent())
	{
		if (fw::ModelObj* ModelObj = ModelComponent->GetModelObj())
		{
			if (ml::SceneObjModel* SceneObj = ModelObj->GetSceneObj())
			{
				ml::SceneAccModel ModelAcc(SceneObj);

				ModelAcc.SetCameraOverlapClipEnable(bInEnable);
			}
		}
	}
}

bool GfObjAcc::IsModelCameraClip() const
{
	if (Obj)
	{
		if (GfComModel* ModelComponent = Obj->GetModelComponent())
		{
			if (fw::ModelObj* ModelObj = ModelComponent->GetModelObj())
			{
				if (ml::SceneObjModel* SceneObj = ModelObj->GetSceneObj())
				{
					ml::SceneAccModel ModelAcc(SceneObj);

					return ModelAcc.IsCameraOverlapClip();
				}
			}
		}
	}

	return false;
}

bool GfObjAcc::IsCameraFadeAllOk() const
{
	if (not TestFlag(GfObjFlag_CameraFade))
	{
		return false;
	}

	float CameraAlpha = GetAlpha(GfObjAlphaType_Camera);

	if (TestFlag(GfObjFlag_CameraFadeDisableForEvent))
	{
		if (CameraAlpha >= 1.0f)
		{
			return false;
		}
	}

	if (TestFlag(GfObjFlag_CameraFadeDisableForBattle))
	{
		if (CameraAlpha >= 1.0f)
		{
			return false;
		}
	}

	if (HasParent())
	{
		return false;
	}

	return true;
}

bool GfObjAcc::IsDisp(GfObjDispFlag InFlag) const
{
	if (not Obj)
	{
		return true;
	}

	return not ObjInfo->HideFlags.Test(InFlag);
}

bool GfObjAcc::IsDispAny() const
{
	if (not Obj)
	{
		return true;
	}

	return not ObjInfo->HideFlags;
}

bool GfObjAcc::IsDispChanged() const
{
	if (not Obj)
	{
		return false;
	}

	if (GfObjUtil::TestFlag(ObjInfo, GfObjFlag_UpdateDisp))
	{
		return true;
	}

	GfObjAcc ParentObjAcc(GfObjUtil::GetParentObj(Obj));

	if (ParentObjAcc.IsDispChanged())
	{
		return true;
	}

	return false;
}

void GfObjAcc::SetDisp(GfObjDispFlag InFlag, bool bInEnable)
{
	if (not Obj)
	{
		return;
	}

	if (ObjInfo->HideFlags.Set(InFlag, not bInEnable))
	{
		GfObjUtil::SetFlag(ObjInfo, GfObjFlag_UpdateDisp, true);

		for (fw::UpdatableObj* ChildUpdatableObj : Obj->GetChildObjects())
		{
			if (GfObj* ChildObj = mm::RTTI::Cast<GfObj>(ChildUpdatableObj))
			{
				GfObjUtil::SetFlag(GfObjManager::GetObjInfo(ChildObj->GetObjHandle()), GfObjFlag_UpdateDisp, true);
			}
		}
	}

	if (GfAppendHandles* AppendHandles = GfMountManager::GetAppendHandles(Obj->GetObjHandle(), GfObjMountSlot_Extra))
	{
		for (uint32 i = 0; i < GF_APPEND_MAX; ++i)
		{
			if (GfObjHandle MountObjHandle = AppendHandles->GetObjHandle(i))
			{
				if (MountObjHandle != Obj->GetObjHandle())
				{
					GfObjAcc MountObjAcc(MountObjHandle);

					MountObjAcc.SetDisp(GfObjDispFlag_Game, bInEnable);
				}
			}
		}
	}
}

void GfObjAcc::SetAlpha(GfObjAlphaType InType, float InAlpha)
{
	if (not Obj)
	{
		return;
	}

	float PrevAlpha = 1.0f;

	if (GfComProperty* PropertyComponent = Obj->GetPropertyComponent())
	{
		GfAlphaProperty* AlphaProperty = PropertyComponent->GetAlphaProperty();

		PrevAlpha = AlphaProperty->Components[InType];
	}

	if (InAlpha != PrevAlpha)
	{
		GfMsgObjAlpha AlphaMsg;

		AlphaMsg.Type = InType;
		AlphaMsg.Value = InAlpha;

		Obj->ReceiveMessage(AlphaMsg);

		if (IsAlphaChanged())
		{
			AddApplyParam();
		}
	}
}

void GfObjAcc::SetAlphaNormal(float InAlpha)
{
	SetAlpha(GfObjAlphaType_Normal, InAlpha);
}

void GfObjAcc::SetAlphaFade(float InAlpha)
{
	SetAlpha(GfObjAlphaType_Fade, InAlpha);
}

void GfObjAcc::SetAlphaCamera(float InAlpha)
{
	SetAlpha(GfObjAlphaType_Camera, InAlpha);
}

void GfObjAcc::SetAlphaEvent(float InAlpha)
{
	SetAlpha(GfObjAlphaType_Event, InAlpha);
}

void GfObjAcc::SetAlphaLife(float InAlpha)
{
	SetAlpha(GfObjAlphaType_Life, InAlpha);
}

void GfObjAcc::SetAlphaEventGroup(float InAlpha)
{
	SetAlpha(GfObjAlphaType_EventGroup, InAlpha);
}

float GfObjAcc::GetAlpha() const
{
	if (not Obj)
	{
		return 1.0f;
	}

	if (GfComProperty* PropertyComponent = Obj->GetPropertyComponent())
	{
		if (GfAlphaProperty* AlphaProperty = PropertyComponent->GetAlphaProperty())
		{
			return AlphaProperty->Alpha * GfObjAcc(GfObjUtil::GetParentObj(Obj)).GetAlpha();
		}
	}

	return 1.0f;
}

float GfObjAcc::GetAlpha(GfObjAlphaType InType) const
{
	if (not Obj)
	{
		return 1.0f;
	}

	if (GfComProperty* PropertyComponent = Obj->GetPropertyComponent())
	{
		if (GfAlphaProperty* AlphaProperty = PropertyComponent->GetAlphaProperty())
		{
			return AlphaProperty->Components[InType];
		}
	}

	return 1.0f;
}

float GfObjAcc::GetAlphaNormal() const
{
	return GetAlpha(GfObjAlphaType_Normal);
}

float GfObjAcc::GetAlphaFade() const
{
	return GetAlpha(GfObjAlphaType_Fade);
}

float GfObjAcc::GetAlphaCamera() const
{
	return GetAlpha(GfObjAlphaType_Camera);
}

float GfObjAcc::GetAlphaEvent() const
{
	return GetAlpha(GfObjAlphaType_Event);
}

float GfObjAcc::GetAlphaLife() const
{
	return GetAlpha(GfObjAlphaType_Life);
}

void GfObjAcc::SetPartAlpha(uint32 InIndex, float InAlpha)
{
	if (not Obj)
	{
		return;
	}

	if (GfComModel* ModelComponent = Obj->GetModelComponent())
	{
		if (fw::ModelObj* ModelObj = ModelComponent->GetModelObj())
		{
			if (ml::SceneObjModel* SceneObj = ModelObj->GetSceneObj())
			{
				ml::SceneAccModelParts PartsAcc(SceneObj);

				if (PartsAcc.GetCount() > 0)
				{
					PartsAcc.SetAlpha(InIndex, InAlpha);
				}
			}
		}
	}
}

bool GfObjAcc::IsAlphaChanged() const
{
	if (not Obj)
	{
		return false;
	}

	if (GfComProperty* PropertyComponent = Obj->GetPropertyComponent())
	{
		if (GfAlphaProperty* AlphaProperty = PropertyComponent->GetAlphaProperty())
		{
			if (AlphaProperty->bChanged)
			{
				return true;
			}

			GfObjAcc ParentObjAcc(GfObjUtil::GetParentObj(Obj));

			return ParentObjAcc.IsAlphaChanged();
		}
	}

	return false;
}

void GfObjAcc::SetCollisionChar(bool bInEnable)
{
	if (not Obj)
	{
		return;
	}

	if (GfComCollider* ColliderComponent = Obj->GetColliderComponent())
	{
		for (uint32 i = 0; i < ColliderComponent->GetColiCount(); ++i)
		{
			if (fw::ColiObj* ColiObj = ColliderComponent->GetColiObj(i))
			{
				ColiObj->SetState(fw::ColiObjState_CollisionChar, bInEnable);
			}
		}
	}
}

void GfObjAcc::SetCollisionGround(bool bInEnable)
{
	if (not Obj)
	{
		return;
	}

	if (GfComCollider* ColliderComponent = Obj->GetColliderComponent())
	{
		for (uint32 i = 0; i < ColliderComponent->GetColiCount(); ++i)
		{
			if (fw::ColiObj* ColiObj = ColliderComponent->GetColiObj(i))
			{
				ColiObj->SetState(fw::ColiObjState_CollisionGround, bInEnable);
			}
		}
	}
}

float GfObjAcc::GetVolumeFadeRatio(uint32 InMeshIndex) const
{
	if (Obj)
	{
		if (GfComModel* ModelComponent = Obj->GetModelComponent())
		{
			if (fw::ModelObj* ModelObj = ModelComponent->GetModelObj())
			{
				ml::SceneAccVolumeFade VolumeFadeAcc(ModelObj->GetSceneObj());

				return VolumeFadeAcc.GetRatio(InMeshIndex);
			}
		}
	}

	return 0.0f;
}

void GfObjAcc::SetVolumeFadeRatio(uint32 InMeshIndex, float InFadeRatio)
{
	if (Obj)
	{
		if (GfComModel* ModelComponent = Obj->GetModelComponent())
		{
			if (fw::ModelObj* ModelObj = ModelComponent->GetModelObj())
			{
				ml::SceneAccVolumeFade VolumeFadeAcc(ModelObj->GetSceneObj());

				VolumeFadeAcc.SetRatio(InMeshIndex, InFadeRatio);
			}
		}
	}
}

void GfObjAcc::SetVolumeFadeParams(uint32 InMeshIndex, const ml::DrMdoVolumeFadeParams& InParams)
{
	if (Obj)
	{
		if (GfComModel* ModelComponent = Obj->GetModelComponent())
		{
			if (fw::ModelObj* ModelObj = ModelComponent->GetModelObj())
			{
				ml::SceneAccVolumeFade VolumeFadeAcc(ModelObj->GetSceneObj());

				VolumeFadeAcc.SetParams(InMeshIndex, InParams);
			}
		}
	}
}

uint32 GfObjAcc::GetPartCount() const
{
	if (not Obj)
	{
		return 0;
	}

	if (GfComModel* ModelComponent = Obj->GetModelComponent())
	{
		if (fw::ModelObj* ModelObj = ModelComponent->GetModelObj())
		{
			if (ml::SceneObjModel* SceneObj = ModelObj->GetSceneObj())
			{
				ml::SceneAccModelParts PartsAcc(SceneObj);

				return PartsAcc.GetCount();
			}
		}
	}

	return 0;
}

uint32 GfObjAcc::GetPartIndex(const char* InName)
{
	if (not Obj)
	{
		return NO_INDEX;
	}

	if (GfComModel* ModelComponent = Obj->GetModelComponent())
	{
		if (fw::ModelObj* ModelObj = ModelComponent->GetModelObj())
		{
			if (ml::SceneObjModel* SceneObj = ModelObj->GetSceneObj())
			{
				ml::SceneAccModelParts PartsAcc(SceneObj);

				return PartsAcc.GetIndex(InName);
			}
		}
	}

	return NO_INDEX;
}

const char* GfObjAcc::GetPartName(uint32 InIndex) const
{
	if (not Obj)
	{
		return nullptr;
	}

	if (GfComModel* ModelComponent = Obj->GetModelComponent())
	{
		if (fw::ModelObj* ModelObj = ModelComponent->GetModelObj())
		{
			if (ml::SceneObjModel* SceneObj = ModelObj->GetSceneObj())
			{
				ml::SceneAccModelParts PartsAcc(SceneObj);

				return PartsAcc.GetName(InIndex);
			}
		}
	}

	return nullptr;
}

uint32 GfObjAcc::GetEtcParamIndex(const char* InName) const
{
	if (not Obj)
	{
		return NO_INDEX;
	}

	if (GfComModel* ModelComponent = Obj->GetModelComponent())
	{
		if (fw::ModelObj* ModelObj = ModelComponent->GetModelObj())
		{
			if (ml::SceneObjModel* SceneObj = ModelObj->GetSceneObj())
			{
				ml::SceneAccEtcParams EtcParamsAcc(SceneObj);

				return EtcParamsAcc.GetIndex(InName);
			}
		}
	}

	return NO_INDEX;
}

void GfObjAcc::ResetEtcParam(uint32 InIndex, float InValue)
{
	if (not Obj)
	{
		return;
	}

	if (GfComModel* ModelComponent = Obj->GetModelComponent())
	{
		if (fw::ModelObj* ModelObj = ModelComponent->GetModelObj())
		{
			if (ml::SceneObjModel* SceneObj = ModelObj->GetSceneObj())
			{
				ml::SceneAccEtcParams EtcParamsAcc(SceneObj);

				EtcParamsAcc.ResetValue(InIndex, InValue);
			}
		}
	}
}

GfObjHandle GfObjAcc::GetTarget() const
{
	if (GfComProperty* PropertyComponent = Obj->GetPropertyComponent())
	{
		if (GfTargetProperty* TargetProperty = PropertyComponent->GetTargetProperty())
		{
			return TargetProperty->ObjHandle;
		}
	}

	return GfObjHandle();
}

float GfObjAcc::GetTargetSearchOffset() const
{
	if (not Obj)
	{
		return 0.0f;
	}

	if (Obj->GetType() == GfObjType_Npc)
	{
		if (GetId() == GfNpcId_Seiryu)
		{
			return 4.0f;
		}
	}

	return 0.0f;
}

bool GfObjAcc::IsRebuild() const
{
	return TestFlag(GfObjFlag_Rebuild);
}

bool GfObjAcc::IsDestroy() const
{
	return TestFlag(GfObjFlag_Destroy);
}

bool GfObjAcc::IsPartyObj() const
{
	return TestFlag(GfObjFlag_Party);
}

bool GfObjAcc::IsBattle() const
{
	if (ObjInfo)
	{
		if (btl::Character* BattleCharacter = btl::CharacterManager::GetCharacter(ObjInfo->Handle))
		{
			return BattleCharacter->IsBattle();
		}
	}

	return false;
}

bool GfObjAcc::IsEnemyBlade() const
{
	if (GfObjSetupEnemy* Setup = GfObjUtil::GetSetupEnemy(GetHandle()))
	{
		return GfObjUseIsEnemyBlade(Setup->Use);
	}

	return false;
}

bool GfObjAcc::HasParent() const
{
	if (Obj)
	{
		return Obj->GetParentHandle() != 0;
	}

	return false;
}

bool GfObjAcc::IsMultiBindWaiting() const
{
	if (ObjInfo and ObjInfo->MultiBindId)
	{
		return not GfObjManager::IsValidMultiBind(ObjInfo->MultiBindId);
	}

	return false;
}
