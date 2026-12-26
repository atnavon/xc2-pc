#include "GfFieldPartsColiAnim.h"

#include "GfBdat_FLD_LODList.h"
#include "GfComTransform.h"
#include "GfFieldParts.h"
#include "GfGameManager.h"
#include "GfManager.h"
#include "GfObj.h"
#include "GfObjAcc.h"
#include "GfObjFactory.h"
#include "GfObjSetupMapPart.h"
#include "GfObjUtil.h"

#include "fw/ColiManager.h"

#include "idcoli/ObjGrand.h"

#include "ml/Scene.h"
#include "ml/SceneAccSeamParts.h"
#include "ml/SceneAccSystem.h"

GfFieldPartsColiAnim::GfFieldPartsColiAnim()
{
}

GfFieldPartsColiAnim::~GfFieldPartsColiAnim()
{
	Dispose();
}

void GfFieldPartsColiAnim::Create(ml::SceneObjModel* InMapSceneObj, idcoli::Obj* InIDColuObj)
{
	DisposePartInfos();

	MapSceneObj = InMapSceneObj;
	IDColiObj = mm::BaseCast<idcoli::ObjGrand>(InIDColuObj);

	CreatePartInfos();
}

void GfFieldPartsColiAnim::Dispose()
{
	DisposePartInfos();

	MapSceneObj = nullptr;
	IDColiObj = nullptr;
}

void GfFieldPartsColiAnim::Update(const fw::UpdateInfo& InUpdateInfo)
{
	if (not MapSceneObj)
	{
		return;
	}

	if (GfManager::IsDestroyNow())
	{
		return;
	}

	for (GfFieldPartAnimInfo& PartInfo : PartInfos)
	{
		if (not PartInfo.ObjHandle)
		{
			UpdatePart(PartInfo, InUpdateInfo);
		}
	}
}

void GfFieldPartsColiAnim::CreatePartInfos()
{
	ml::SceneAccSeamParts PartsAcc(MapSceneObj);
	uint32 ScenePartCount = PartsAcc.GetPartCount();

	if (ScenePartCount < 1)
	{
		return;
	}

	PartInfos.Initialize(GfMem_Program);
	PartInfos.Resize(ScenePartCount);

	for (uint32 i = 0; i < ScenePartCount; ++i)
	{
		ml::SceneAccSeamPart PartAcc = PartsAcc.GetPart(i);

		GfFieldPartAnimInfo& PartInfo = PartInfos[i];

		PartInfo.Owner = this;
		PartInfo.LodId = PartAcc.GetId();
		PartInfo.ModelPartIndex = i;

		const char* PartName = PartAcc.GetName();

		if (IDColiObj and PartName)
		{
			PartInfo.CollisionPartIndex = IDColiObj->GetPartIndex(PartName);
		}
		else
		{
			PartInfo.CollisionPartIndex = NO_INDEX;
		}

		uint32 PartId = GfFieldParts::FindPartIdByLodId(PartInfo.LodId);
		uint32 BindType = 0;

		if (PartId > 0)
		{
			BindType = FLD_LODList_LOD_bind_type(PartId);
		}

		if (PartAcc.IsRandomStart())
		{
			PartAcc.SetInstanceAnimTime(PartAcc.GetInstanceAnimStartTime());
			PartAcc.SetNodeAnimTime(PartAcc.GetNodeAnimStartTime());
		}
		else if (PartId > 0 and GfFieldParts::IsAnimReverse(PartId))
		{
			PartAcc.SetInstanceAnimTime(0.0f);
			PartAcc.SetNodeAnimTime(0.0f);
		}
		else
		{
			PartAcc.SetInstanceAnimTime(PartAcc.GetInstanceAnimDuration());
			PartAcc.SetNodeAnimTime(PartAcc.GetNodeAnimDuration());
		}

		if (PartId > 0)
		{
			PartInfo.bDisp = GfFieldParts::IsDisp(PartId);
			PartInfo.FadeDuration = 0.0f;
			PartInfo.FadeElapsed = 0.0f;
		}

		mm::Mat44 PartMatrix;

		if (PartAcc.IsInstanceAnim())
		{
			PartAcc.GetInstanceAnimMatrix(PartMatrix);
		}
		else
		{
			PartMatrix = mm::Mat44::Identity;
		}

		PartAcc.SetMatrix(PartMatrix);

		if (PartInfo.CollisionPartIndex != NO_INDEX)
		{
			IDColiObj->SetPartMatrix(PartInfo.CollisionPartIndex, PartMatrix);

			if (not BindType)
			{
				IDColiObj->SetPartUserData(PartInfo.CollisionPartIndex, &PartInfo.ColiUserData);
			}
		}

		if (PartAcc.IsInstanceAnim())
		{
			PartInfo.ObjHandle = GfObjFactory::CreateMapPart();

			GfObjSetupMapPart* ObjSetup = GfObjUtil::GetSetupMapPart(PartInfo.ObjHandle);

			ObjSetup->Position = mm::Mat44::GetTranslation(PartMatrix);
			ObjSetup->Rotation = mm::Quat::ToYawPitchRoll(mm::Quat::RotationMatrix(PartMatrix));
			ObjSetup->LodId = PartInfo.LodId;

			PartInfo.ColiUserData.SetObjHandle(PartInfo.ObjHandle);

			GfObjAcc ObjAcc(PartInfo.ObjHandle);

			ObjAcc.SetUserData(GfObjUserDataType_MapPart, &PartInfo);
		}

		if (PartId <= 0)
		{
			if (PartAcc.IsInstanceAnim() or PartAcc.IsNodeAnim())
			{
				PartInfo.bPlay = true;
			}
		}

		if (PartAcc.IsLoop())
		{
			PartInfo.bPlay = true;
		}
	}
}

void GfFieldPartsColiAnim::DisposePartInfos()
{
	ClearEffects();

	for (uint32 i = 0; i < PartInfos.GetSize(); ++i)
	{
		GfFieldPartAnimInfo& PartInfo = PartInfos[i];

		if (PartInfo.ObjHandle)
		{
			if (IDColiObj and PartInfo.CollisionPartIndex != NO_INDEX)
			{
				IDColiObj->SetPartUserData(PartInfo.CollisionPartIndex, nullptr);
			}

			GfObjAcc ObjAcc(PartInfo.ObjHandle);

			ObjAcc.SetUserData(GfObjUserDataType_MapPart, nullptr);

			GfObjUtil::Destroy(PartInfo.ObjHandle);
		}
	}

	PartInfos.Finalize();
}

void GfFieldPartsColiAnim::InitializeEffects()
{
	for (uint32 i = 0; i < PartInfos.GetSize(); ++i)
	{
		GfFieldPartAnimInfo& PartInfo = PartInfos[i];

		if (uint32 PartId = GfFieldParts::FindPartIdByLodId(PartInfo.LodId))
		{
			PartInfo.Effect.Create(PartId);

			float PopDistance = FLD_LODList_effect_pop_dist(PartId);

			if (PopDistance == 0.0f and PartInfo.Effect.IsAssetLoop())
			{
				PopDistance = 50.0f;
			}

			PartInfo.PopDistanceSqr = mm::Math::Sqr(PopDistance);
			PartInfo.bFadeInCollision = FLD_LODList_LOD_fadeIN_collision(PartId) != 0;
			PartInfo.bFadeOutCollision = FLD_LODList_LOD_fadeOUT_collision(PartId) != 0;
		}
	}
}

void GfFieldPartsColiAnim::ClearEffects()
{
	for (uint32 i = 0; i < PartInfos.GetSize(); ++i)
	{
		GfFieldPartAnimInfo& PartInfo = PartInfos[i];

		PartInfo.Effect.Stop(false);
	}
}

void GfFieldPartsColiAnim::UpdatePart(GfFieldPartAnimInfo& InPartInfo, const fw::UpdateInfo& InUpdateInfo)
{
	ml::SceneAccSeamParts PartsAcc(MapSceneObj);
	ml::SceneAccSeamPart PartAcc = PartsAcc.GetPart(InPartInfo.ModelPartIndex);

	UpdatePartAnim(InPartInfo, PartAcc, ml::TimeToFrame(InUpdateInfo.ElapsedGameTime) * InPartInfo.Speed);
	UpdatePartFade(InPartInfo, PartAcc, InUpdateInfo.ElapsedGameTime * InPartInfo.Speed);
	UpdatePartPopDepopEffects(InPartInfo, PartAcc);
	UpdatePartEffect(InPartInfo, PartAcc);
	UpdatePartCollision(InPartInfo, PartAcc);
}

void GfFieldPartsColiAnim::UpdatePartAnim(GfFieldPartAnimInfo& InPartInfo, ml::SceneAccSeamPart& InPartAcc, float InDeltaFrame)
{
	if (not InPartInfo.bPlay)
	{
		return;
	}

	bool bLoop = InPartAcc.IsLoop();
	float InstanceAnimTime = InPartAcc.GetInstanceAnimTime();
	float InstanceAnimDuration = InPartAcc.GetInstanceAnimDuration();
	float NodeAnimTime = InPartAcc.GetNodeAnimTime();
	float NodeAnimDuration = InPartAcc.GetNodeAnimDuration();

	if (InPartInfo.bReverse)
	{
		NodeAnimTime -= InDeltaFrame;

		if (NodeAnimTime < 0.0f)
		{
			if (bLoop)
			{
				NodeAnimTime = NodeAnimDuration;
			}
			else
			{
				NodeAnimTime = 0.0f;
			}
		}

		InstanceAnimTime -= InDeltaFrame;

		if (InstanceAnimTime < 0.0f)
		{
			if (bLoop)
			{
				InstanceAnimTime = InstanceAnimDuration;
			}
			else
			{
				InstanceAnimTime = 0.0f;
			}
		}
	}
	else
	{
		NodeAnimTime += InDeltaFrame;

		if (NodeAnimTime > NodeAnimDuration)
		{
			if (bLoop)
			{
				NodeAnimTime = 0.0f;
			}
			else
			{
				NodeAnimTime = NodeAnimDuration;
			}
		}

		InstanceAnimTime += InDeltaFrame;

		if (InstanceAnimTime > InstanceAnimDuration)
		{
			if (bLoop)
			{
				InstanceAnimTime = 0.0f;
			}
			else
			{
				InstanceAnimTime = InstanceAnimDuration;
			}
		}
	}

	mm::Mat44 PartMatrix;

	if (InPartAcc.IsInstanceAnim())
	{
		InPartAcc.GetInstanceAnimMatrix(PartMatrix);
	}

	InPartAcc.SetInstanceAnimTime(InstanceAnimTime);
	InPartAcc.SetNodeAnimTime(NodeAnimTime);

	if (InPartAcc.IsInstanceAnim())
	{
		InPartAcc.SetMatrix(PartMatrix);

		SyncTransformComponent(InPartInfo, PartMatrix);

		InPartAcc.GetInstanceAnimMatrix(PartMatrix);

		if (InPartInfo.CollisionPartIndex != NO_INDEX)
		{
			IDColiObj->SetPartMatrix(InPartInfo.CollisionPartIndex, PartMatrix);
		}
	}
}

void GfFieldPartsColiAnim::UpdatePartFade(GfFieldPartAnimInfo& InPartInfo, ml::SceneAccSeamPart& InPartAcc, float InDeltaTime)
{
	if (InPartInfo.FadeElapsed > InPartInfo.FadeDuration)
	{
		return;
	}

	InPartInfo.FadeElapsed += InDeltaTime;

	float Alpha;

	if (InPartInfo.FadeDuration == 0.0f)
	{
		if (InPartInfo.bDisp)
		{
			Alpha = 1.0f;
		}
		else
		{
			Alpha = 0.0f;
		}
	}
	else
	{
		if (InPartInfo.bDisp)
		{
			Alpha = InPartInfo.FadeElapsed / InPartInfo.FadeDuration;
		}
		else
		{
			Alpha = 1.0f - (InPartInfo.FadeElapsed / InPartInfo.FadeDuration);
		}

		Alpha = mm::Math::Sat(Alpha);
	}

	InPartAcc.SetAlpha(Alpha);

	ml::SceneAccSystem SystemAcc(ml::Scene::Get().GetRenderer(), 0);

	SystemAcc.SetDispPartId(InPartInfo.LodId, Alpha > 0.0f);

	bool bCollisionEnable;

	if (InPartInfo.bDisp)
	{
		if (InPartInfo.bFadeInCollision)
		{
			bCollisionEnable = Alpha >= 1.0f;
		}
		else
		{
			bCollisionEnable = Alpha > 0.0f;
		}
	}
	else
	{
		if (InPartInfo.bFadeOutCollision)
		{
			bCollisionEnable = Alpha > 0.0f;
		}
		else
		{
			bCollisionEnable = Alpha >= 1.0f;
		}
	}

	fw::ColiManager::Get().SetPartIdHide(InPartInfo.LodId, not bCollisionEnable);

	if (InPartInfo.Effect.IsCreated() and Alpha <= 0.0f and not InPartInfo.bDisp)
	{
		InPartInfo.Effect.Play(GfFieldPartEffectState_Hide, InPartAcc, true);
	}
}

void GfFieldPartsColiAnim::UpdatePartPopDepopEffects(GfFieldPartAnimInfo& InPartInfo, ml::SceneAccSeamPart& InPartAcc)
{
	if (not InPartInfo.Effect.IsCreated() or not InPartAcc.IsMatrix())
	{
		return;
	}

	GfFieldPartEffectState EffectState = InPartInfo.Effect.GetState();

	if (not mm::OneOf(EffectState, GfFieldPartEffectState_Disp, GfFieldPartEffectState_Hide))
	{
		return;
	}

	if (not InPartInfo.Effect.IsAssetValid(EffectState))
	{
		return;
	}

	if (GfObj* ControlObj = GfObjUtil::GetObj(GfGameManager::GetControlMover()))
	{
		mm::Mat44 Matrix;

		InPartAcc.GetMatrix(Matrix);

		if (mm::Vec3::DistanceSqr(ControlObj->GetTransformComponent()->GetPosition(), mm::Mat44::GetTranslation(Matrix)) <= InPartInfo.PopDistanceSqr)
		{
			if (not InPartInfo.Effect.IsPlay())
			{
				InPartInfo.Effect.Play(EffectState, InPartAcc, true);
			}
		}
		else
		{
			InPartInfo.Effect.Stop(true);
		}
	}
}

void GfFieldPartsColiAnim::UpdatePartEffect(GfFieldPartAnimInfo& InPartInfo, ml::SceneAccSeamPart& InPartAcc)
{
	InPartInfo.Effect.Update(InPartAcc);
}

void GfFieldPartsColiAnim::UpdatePartCollision(GfFieldPartAnimInfo& InPartInfo, ml::SceneAccSeamPart& InPartAcc)
{
	if (InPartAcc.IsCollisionAnim())
	{
		fw::ColiManager::Get().SetPartIdHide(InPartInfo.LodId, InPartAcc.IsCollisionOff());
	}
}

void GfFieldPartsColiAnim::SyncTransformComponent(GfFieldPartAnimInfo& InPartInfo, const mm::Mat44& InMatrix)
{
	if (GfObj* Obj = GfObjUtil::GetObj(InPartInfo.ObjHandle))
	{
		GfComTransform* TransformComponent = Obj->GetTransformComponent();

		TransformComponent->SetPosition(mm::Mat44::GetTranslation(InMatrix));
		TransformComponent->SetRotation(mm::Quat::RotationMatrix(InMatrix));
		TransformComponent->SyncFrame();
	}
}

void GfFieldPartsColiAnim::SetDisp(uint16 InLodId, bool bInEnable, float InFadeDuration)
{
	ml::SceneAccSeamParts PartsAcc(MapSceneObj);
	GfFieldPartEffectState EffectState;

	if (bInEnable)
	{
		EffectState = GfFieldPartEffectState_Disp;
	}
	else if (InFadeDuration > 0.0f)
	{
		EffectState = GfFieldPartEffectState_FadeOut;
	}
	else
	{
		EffectState = GfFieldPartEffectState_Hide;
	}

	for (uint32 i = 0; i < PartInfos.GetSize(); ++i)
	{
		GfFieldPartAnimInfo& PartInfo = PartInfos[i];

		if (PartInfo.LodId == InLodId)
		{
			ml::SceneAccSeamPart PartAcc = PartsAcc.GetPart(i);

			if (PartInfo.bDisp != bInEnable)
			{
				PartInfo.FadeElapsed = 0.0f;
				PartInfo.FadeDuration = InFadeDuration;
				PartInfo.bDisp = bInEnable;
			}

			if (PartInfo.Effect.IsCreated())
			{
				bool bEffectLoop = PartInfo.Effect.IsAssetLoop();

				if (bEffectLoop or InFadeDuration > 0.0f)
				{
					PartInfo.Effect.Play(EffectState, PartAcc, false);
				}
			}
		}
	}
}

void GfFieldPartsColiAnim::SetPlaySpeed(uint16 InLodId, float InSpeed)
{
	for (uint32 i = 0; i < PartInfos.GetSize(); ++i)
	{
		GfFieldPartAnimInfo& PartInfo = PartInfos[i];

		if (PartInfo.LodId == InLodId)
		{
			PartInfo.Speed = InSpeed;
		}
	}
}

bool GfFieldPartsColiAnim::Play(uint16 InLodId, bool bInReverse, bool bInReset)
{
	ml::SceneAccSeamParts PartsAcc(MapSceneObj);
	bool bAnyPlay = false;
	GfFieldPartEffectState EffectState = bInReverse ? GfFieldPartEffectState_AnimReverse : GfFieldPartEffectState_Anim;

	for (uint32 i = 0; i < PartInfos.GetSize(); ++i)
	{
		GfFieldPartAnimInfo& PartInfo = PartInfos[i];

		if (PartInfo.LodId == InLodId)
		{
			ml::SceneAccSeamPart PartAcc = PartsAcc.GetPart(i);

			if (PartAcc.IsInstanceAnim() or PartAcc.IsNodeAnim())
			{
				bAnyPlay = true;

				PartInfo.bPlay = true;
				PartInfo.bReverse = bInReverse;

				if (bInReset)
				{
					if (bInReverse)
					{
						PartAcc.SetInstanceAnimTime(0.0f);
						PartAcc.SetNodeAnimTime(0.0f);
					}
					else
					{
						PartAcc.SetInstanceAnimTime(PartAcc.GetInstanceAnimDuration());
						PartAcc.SetNodeAnimTime(PartAcc.GetNodeAnimDuration());
					}
				}

				if (PartInfo.Effect.IsCreated())
				{
					bool bEffectLoop = PartInfo.Effect.IsAssetLoop(EffectState);

					if (bEffectLoop or not bInReset)
					{
						PartInfo.Effect.Play(EffectState, PartAcc, bEffectLoop and bInReset);
					}
				}
			}
		}
	}

	return bAnyPlay;
}

void GfFieldPartsColiAnim::Stop(uint16 InLodId)
{
	for (uint32 i = 0; i < PartInfos.GetSize(); ++i)
	{
		GfFieldPartAnimInfo& PartInfo = PartInfos[i];

		if (PartInfo.LodId == InLodId)
		{
			PartInfo.bPlay = false;
		}
	}
}

bool GfFieldPartsColiAnim::IsValid() const
{
	return MapSceneObj != nullptr;
}

bool GfFieldPartsColiAnim::IsIdExist(uint16 InLodId) const
{
	ml::SceneAccSeamParts PartsAcc(MapSceneObj);
	uint32 PartCount = PartsAcc.GetPartCount();

	for (uint32 i = 0; i < PartCount; ++i)
	{
		ml::SceneAccSeamPart PartAcc = PartsAcc.GetPart(i);

		if (PartAcc.GetId() == InLodId)
		{
			return true;
		}
	}

	return false;
}

bool GfFieldPartsColiAnim::IsPlayEnd(uint16 InLodId) const
{
	ml::SceneAccSeamParts PartsAcc(MapSceneObj);

	for (uint32 i = 0; i < PartInfos.GetSize(); ++i)
	{
		const GfFieldPartAnimInfo& PartInfo = PartInfos[i];

		if (PartInfo.LodId == InLodId)
		{
			ml::SceneAccSeamPart PartAcc = PartsAcc.GetPart(i);

			if (not PartAcc.IsLoop())
			{
				if (PartAcc.IsInstanceAnim())
				{
					if (PartInfo.bReverse)
					{
						if (PartAcc.GetInstanceAnimTime() <= 0.0f)
						{
							return true;
						}
					}
					else
					{
						if (PartAcc.GetInstanceAnimTime() >= PartAcc.GetInstanceAnimDuration())
						{
							return true;
						}
					}
				}

				if (PartAcc.IsNodeAnim())
				{
					if (PartInfo.bReverse)
					{
						if (PartAcc.GetNodeAnimTime() <= 0.0f)
						{
							return true;
						}
					}
					else
					{
						if (PartAcc.GetNodeAnimTime() >= PartAcc.GetNodeAnimDuration())
						{
							return true;
						}
					}
				}
			}
		}
	}

	return false;
}

bool GfFieldPartsColiAnim::IsPlayLoop(uint16 InLodId) const
{
	ml::SceneAccSeamParts PartsAcc(MapSceneObj);

	for (uint32 i = 0; i < PartInfos.GetSize(); ++i)
	{
		const GfFieldPartAnimInfo& PartInfo = PartInfos[i];

		if (PartInfo.LodId == InLodId)
		{
			ml::SceneAccSeamPart PartAcc = PartsAcc.GetPart(i);

			if (PartAcc.IsLoop())
			{
				return true;
			}
		}
	}

	return false;
}

float GfFieldPartsColiAnim::GetPlayDuration(uint16 InLodId) const
{
	ml::SceneAccSeamParts PartsAcc(MapSceneObj);

	for (uint32 i = 0; i < PartInfos.GetSize(); ++i)
	{
		const GfFieldPartAnimInfo& PartInfo = PartInfos[i];

		if (PartInfo.LodId == InLodId)
		{
			ml::SceneAccSeamPart PartAcc = PartsAcc.GetPart(i);

			if (PartAcc.IsInstanceAnim())
			{
				return PartAcc.GetInstanceAnimDuration() / ml::FRAME_RATE;
			}
			else
			{
				return PartAcc.GetNodeAnimDuration() / ml::FRAME_RATE;
			}
		}
	}

	return 0.0f;
}

ml::SceneObjModel* GfFieldPartsColiAnim::GetMapSceneObj() const
{
	return MapSceneObj;
}
