#include "Util.h"

#include "Bdat.h"
#include "Manager.h"
#include "Obj.h"
#include "ObjDoor.h"
#include "ObjMapGimmick.h"
#include "ObjTreasureBox.h"

#include "fw/ColiCommon.h"
#include "fw/ColiQuery.h"
#include "fw/NaviUtil.h"

#include "gf/GfAssetMultiBind.h"
#include "gf/GfBdat_FLD_BladePop.h"
#include "gf/GfBdat_FLD_JumpGimmick.h"
#include "gf/GfBdat_FLD_MapGimmick.h"
#include "gf/GfBdat_FLD_MobPop.h"
#include "gf/GfBdat_FLD_NpcMobMotionId.h"
#include "gf/GfBdat_FLD_NpcPop.h"
#include "gf/GfBdat_FLD_TboxPop.h"
#include "gf/GfBdat_FLD_WarpGimmick.h"
#include "gf/GfBdat_MSG_fld_helpms.h"
#include "gf/GfComBehaviorEnemy.h"
#include "gf/GfComBehaviorNpc.h"
#include "gf/GfComModel.h"
#include "gf/GfComTransform.h"
#include "gf/GfDataUtil.h"
#include "gf/GfEnvCommon.h"
#include "gf/GfFieldGimmick.h"
#include "gf/GfFieldParts.h"
#include "gf/GfFieldTime.h"
#include "gf/GfFieldWeather.h"
#include "gf/GfGameCondition.h"
#include "gf/GfGameManager.h"
#include "gf/GfGameObjManager.h"
#include "gf/GfGameUtil.h"
#include "gf/GfMenuObjCommonText.h"
#include "gf/GfMobSlotManager.h"
#include "gf/GfObj.h"
#include "gf/GfObjAcc.h"
#include "gf/GfObjManager.h"
#include "gf/GfObjSetupGimmick.h"
#include "gf/GfObjUtil.h"
#include "gf/GfPlayFactory.h"
#include "gf/GfQuestUtil.h"
#include "gf/GfSmallComDestroyGameObj.h"

#include "idcoli/Obj.h"

#include "ml/Scene.h"
#include "ml/SceneObjCamera.h"

void gmk::Util::SetDisp(gmk::Type InType, bool bInDisp)
{
	gmk::Manager::Get().TraverseObj(InType, [bInDisp](gmk::Obj* IterObj)
	{
		IterObj->SetDisp(bInDisp);

		return false;
	});
}

void gmk::Util::SetDispById(gmk::Type InType, uint32 InId, bool bInDisp)
{
	if (gmk::Obj* GmkObj = gmk::Manager::Get().FindObjById(InType, InId))
	{
		GmkObj->SetDisp(bInDisp);
	}
}

void gmk::Util::SetDispByIndex(uint32 InSetId, gmk::Type InType, uint32 InIndex, bool bInDisp)
{
	if (gmk::Obj* GmkObj = gmk::Manager::Get().FindObjByIndex(InSetId, InType, InIndex))
	{
		GmkObj->SetDisp(bInDisp);
	}
}

void gmk::Util::BindGameObj(GfObjHandle InGameObjHandle, gmk::Obj* InObj)
{
	GfObjAcc GameObjAcc(InGameObjHandle);

	GameObjAcc.SetUserData(GfObjUserDataType_Gimmick, InObj);
}

void gmk::Util::UnbindGameObj(GfObjHandle InGameObjHandle)
{
	if (not InGameObjHandle)
	{
		return;
	}

	GfObjAcc GameObjAcc(InGameObjHandle);

	GameObjAcc.SetUserData(GfObjUserDataType_Gimmick, nullptr);
}

gmk::Obj* gmk::Util::GetBoundGameObj(GfObjHandle InGameObjHandle)
{
	GfObjAcc GameObjAcc(InGameObjHandle);

	if (not GameObjAcc)
	{
		return nullptr;
	}

	if (GameObjAcc.IsDestroy())
	{
		return nullptr;
	}

	if (GameObjAcc.TestFlag(GfObjFlag_Out))
	{
		return nullptr;
	}

	return mm::Cast<gmk::Obj>(GameObjAcc.GetUserData(GfObjUserDataType_Gimmick));
}

bool gmk::Util::IsValidGameObj(GfObjHandle InGameObjHandle)
{
	GfObjAcc GameObjAcc(InGameObjHandle);

	if (not GameObjAcc)
	{
		return false;
	}

	if (GameObjAcc.IsDestroy())
	{
		return false;
	}

	if (GameObjAcc.TestFlag(GfObjFlag_Out))
	{
		return false;
	}

	return true;
}

void gmk::Util::DestroyGameObj(GfObjHandle InGameObjHandle)
{
	UnbindGameObj(InGameObjHandle);

	GfObjUtil::Destroy(InGameObjHandle);
}

void gmk::Util::DisposeGameObj(GfObjHandle InGameObjHandle, float InFadeOutDuration)
{
	if (IsValidGameObj(InGameObjHandle))
	{
		GfSmallComDestroyGameObj::Create(InGameObjHandle, GfAttribute_None, InFadeOutDuration);
	}
}

void gmk::Util::DisposeGameObjWithAttribute(GfObjHandle InGameObjHandle, GfAttribute InAttribute, float InFadeOutDuration)
{
	if (IsValidGameObj(InGameObjHandle))
	{
		GfSmallComDestroyGameObj::Create(InGameObjHandle, InAttribute, InFadeOutDuration);
	}
}

bool gmk::Util::CanDepopGameObj(GfObjHandle InGameObjHandle)
{
	GfObjAcc GameObjAcc(InGameObjHandle);

	if (GfObj* GameObj = GameObjAcc.GetObj())
	{
		switch (GameObj->GetType())
		{
			case GfObjType_Enemy:
			{
				if (GameObjAcc.IsBattle())
				{
					return false;
				}

				break;
			}
			case GfObjType_Npc:
			{
				if (GfComBehaviorNpc* BehaviorComponent = GameObj->GetBehaviorNpcComponent())
				{
					if (BehaviorComponent->IsTalking())
					{
						return false;
					}
				}

				break;
			}
		}
	}

	return true;
}

void gmk::Util::SetGameObjDisp(GfObjHandle InGameObjHandle, bool bInDisp)
{
	GfObjAcc GameObjAcc(InGameObjHandle);

	GameObjAcc.SetDisp(GfObjDispFlag_Gimmick, bInDisp);
}

void gmk::Util::SetGameObjAccess(GfObjHandle InGameObjHandle, bool bInEnable)
{
	if (GfObjSetupGimmick* ObjSetup = GfObjUtil::GetSetupGimmick(InGameObjHandle))
	{
		ObjSetup->AttributeFlags.Set(GfObjAttributeFlag_Access, bInEnable);
		ObjSetup->AttributeFlags.Set(GfObjAttributeFlag_LookAt, bInEnable);
		ObjSetup->AttributeFlags.Set(GfObjAttributeFlag_Target, bInEnable);
	}

	GfObjAcc GameObjAcc(InGameObjHandle);

	GameObjAcc.SetAttribute(GfObjAttributeFlag_Access, bInEnable);
	GameObjAcc.SetAttribute(GfObjAttributeFlag_LookAt, bInEnable);
	GameObjAcc.SetAttribute(GfObjAttributeFlag_Target, bInEnable);
}

bool gmk::Util::IsGameObjRender(GfObjHandle InGameObjHandle)
{
	GfObjAcc GameObjAcc(InGameObjHandle);

	if (GfObj* GameObj = GameObjAcc.GetObj())
	{
		if (GfComModel* ModelComponent = GameObj->GetModelComponent())
		{
			return ModelComponent->IsRender();
		}
	}

	return false;
}

bool gmk::Util::IsValidView(GfObjHandle InGameObjHandle)
{
	if (uint32 MultiBindId = GfObjAcc(InGameObjHandle).GetMultiBindId())
	{
		mm::InlineVector<GfObjHandle, 768> WaitingGameObjHandles;
		bool bWaiting = false;

		if (GfObjManager::GetWaitingMultiBindObj(WaitingGameObjHandles, MultiBindId))
		{
			for (GfObjHandle WaitingGameObjHandle : WaitingGameObjHandles)
			{
				if (WaitingGameObjHandle != InGameObjHandle)
				{
					if (GfObjUtil::IsSearchEmptyResource(WaitingGameObjHandle))
					{
						bWaiting = false;

						break;
					}
					else
					{
						bWaiting = true;
					}
				}
			}
		}

		if (not bWaiting)
		{
			return true;
		}

		if (GfAssetMultiBind* MultiBind = GfObjManager::GetMultiBind(MultiBindId))
		{
			if (MultiBind->GetBoundObjHandles().GetSize() < MultiBind->GetCapacity())
			{
				return true;
			}
		}
	}

	return GfGameObjManager::IsValidGameObj(InGameObjHandle, false);
}

bool gmk::Util::IsEnemyHoming(GfObjHandle InGameObjHandle)
{
	if (GfObj* GameObj = GfObjUtil::GetObj(InGameObjHandle))
	{
		if (GfComBehaviorEnemy* BehaviorComponent = GameObj->GetBehaviorEnemyComponent())
		{
			if (BehaviorComponent->GetState() == GfEnemyState_FieldHome)
			{
				return true;
			}
		}
	}

	return false;
}

bool gmk::Util::CanPopSquadMember(GfObjHandle InGameObjHandle)
{
	if (GfGameUtil::IsGameObjWait(InGameObjHandle))
	{
		return false;
	}

	if (not IsValidGameObj(InGameObjHandle))
	{
		return false;
	}

	if (IsEnemyHoming(InGameObjHandle))
	{
		return false;
	}

	return true;
}

void gmk::Util::ApplyMapPartFade(uint32 InPartId, bool bInReset)
{
	if (const GfFieldPartInfo* PartInfo = GfFieldParts::FindPartInfo(InPartId))
	{
		if (PartInfo->FadeInDuration)
		{
			GfFieldParts::SetDisp(InPartId, true, bInReset);
		}
		else if (PartInfo->FadeOutDuration)
		{
			GfFieldParts::SetDisp(InPartId, false, bInReset);
		}
	}
}

void gmk::Util::ReqDrawHelpMessage(uint32 InTextId)
{
	GfMenuCommonTextWindowParams Params;

	Params.Text = ui::Str(fld_helpms, InTextId);

	GfPlayFactory::CreateCommonMessage(Params);
}

void gmk::Util::SetOpenMainMenuEnable(bool bInEnable)
{
	GfGameManager::SetStopMainMenuOpenForGmk(not bInEnable);
}

uint32 gmk::Util::GetFieldSkillSettingId(gmk::Obj* InObj)
{
	const bdat::Sheet* Sheet = InObj->GetSheet();
	uint32 BdatId = InObj->GetId();

	switch (InObj->GetType())
	{
		case gmk::Type_MapGimmick:
		{
			return FLD_MapGimmick_FSID(BdatId);
		}
		case gmk::Type_Jump:
		{
			return FLD_JumpGimmick_FSID(BdatId);
		}
		case gmk::Type_Warp:
		{
			return FLD_WarpGimmick_FSID(BdatId);
		}
		case gmk::Type_TreasureBox:
		{
			gmk::ObjTreasureBox* TreasureBoxObj = InObj->As<gmk::ObjTreasureBox>();

			if (TreasureBoxObj->IsNeedDig())
			{
				return FLD_TboxPop_FSID2(BdatId, Sheet);
			}
			else
			{
				return FLD_TboxPop_FSID(BdatId, Sheet);
			}
		}
	}

	return 0;
}

bool gmk::Util::IsPointObstructed(const mm::Vec3& InPoint)
{
	if (not IsCameraExist())
	{
		return false;
	}

	fw::ColiQueryResult QueryResult;
	fw::ColiQueryParams QueryParams;

	QueryParams.Type = fw::ColiQueryType_Check;
	QueryParams.Flags = fw::ColiQueryFlag_Grand | fw::ColiQueryFlag_GrandChar;
	QueryParams.MaterialFlags = fw::ColiMaterialFlag_Slide | fw::ColiMaterialFlag_Solid;

	return fw::ColiQuery::TestLineChar(QueryResult, GetCameraPos(), InPoint, QueryParams);
}

bool gmk::Util::IsCameraExist()
{
	if (ml::Scene* Scene = ml::Scene::GetPtr())
	{
		return Scene->GetCameraObj(0) != nullptr;
	}

	return false;
}

mm::Vec3 gmk::Util::GetCameraPos()
{
	return ml::Scene::GetPtr()->GetCameraObj(0)->GetRenderInfo().Transform.GetPosition();
}

bool gmk::Util::IsPlayerExist()
{
	return GfGameManager::GetControlMover() != GfObjHandle();
}

mm::Vec3 gmk::Util::GetPlayerPos()
{
	return GfObjUtil::GetObj(GfGameManager::GetControlMover())->GetTransformComponent()->GetPosition();
}

gmk::InterestPosType gmk::Util::GetInterestPosType()
{
	if (gmk::Manager* GmkManager = gmk::Manager::GetPtr())
	{
		return GmkManager->GetInterestPosType();
	}

	return gmk::InterestPosType_Camera;
}

bool gmk::Util::IsInterestPosExist()
{
	switch (GetInterestPosType())
	{
		case gmk::InterestPosType_Player:
		{
			return IsPlayerExist();
		}
		case gmk::InterestPosType_Camera:
		{
			return IsCameraExist();
		}
	}

	return false;
}

mm::Vec3 gmk::Util::GetInterestPos()
{
	switch (GetInterestPosType())
	{
		case gmk::InterestPosType_Player:
		{
			if (IsPlayerExist())
			{
				return GetPlayerPos();
			}

			break;
		}
		case gmk::InterestPosType_Camera:
		{
			if (IsCameraExist())
			{
				return GetCameraPos();
			}

			break;
		}
	}

	return mm::Vec3::Zero;
}

float gmk::Util::GetMobPopDistanceSqr()
{
	return GfFieldGimmick::GetMobSlotManager().GetPopDistanceSqr();
}

void gmk::Util::ResetMobPopDistanceSqr()
{
	GfFieldGimmick::GetMobSlotManager().ResetPopDistanceSqr();
}

bool gmk::Util::AddFailedPopDistanceSqr(float InDistanceSqr)
{
	return GfFieldGimmick::GetMobSlotManager().AddFailedPopDistanceSqr(InDistanceSqr);
}

bool gmk::Util::HasEyeBlink(gmk::Obj* InObj)
{
	uint32 MotionId = 0;

	switch (InObj->GetType())
	{
		case gmk::Type_Npc:
		case gmk::Type_RoutedNpc:
		case gmk::Type_BattleChallengePortal:
		{
			MotionId = FLD_NpcPop_Mot(InObj->GetId(), InObj->GetSheet());

			break;
		}
		case gmk::Type_Mob:
		case gmk::Type_RoutedMob:
		{
			MotionId = FLD_MobPop_Mot(InObj->GetId(), InObj->GetSheet());

			break;
		}
		case gmk::Type_Blade:
		{
			MotionId = FLD_BladePop_Mot(InObj->GetId());

			break;
		}
	}

	if (MotionId)
	{
		return not FLD_NpcMobMotionId_notEyeBlink(MotionId);
	}

	return false;
}

bool gmk::Util::IsNaviMeshExist(const mm::Vec3& InPos)
{
	mm::Vec3 NaviPos;

	return fw::NaviUtil::TestColi(NaviPos, InPos, 2.0f, 2.0f);
}

bool gmk::Util::GetPositionYSnap(mm::Vec3& OutPos, const mm::Vec3& InPos, float InRange)
{
	fw::ColiQueryParams QueryParams;

	QueryParams.Type = fw::ColiQueryType_ResultMany;
	QueryParams.Flags = fw::ColiQueryFlag_Grand | fw::ColiQueryFlag_GrandChar;
	QueryParams.MaterialFlags = fw::ColiMaterialFlag_Slide | fw::ColiMaterialFlag_Solid;

	return GetPositionYSnap(OutPos, InPos, InRange, QueryParams);
}

bool gmk::Util::GetPositionYSnap(mm::Vec3& OutPos, const mm::Vec3& InPos, float InRange, const fw::ColiQueryParams& InQueryParams)
{
	fw::ColiQueryResult QueryResult;

	fw::ColiQuery::TestLineChar(QueryResult, InPos, InPos - mm::Vec3(0.0f, InRange, 0.0f), InQueryParams);

	bool bAnyValid = false;

	if (QueryResult.bHit)
	{
		float BestDistanceSqr = mm::Math::Sqr(1000000.0f);

		for (uint32 i = 0; i < QueryResult.HitCount; ++i)
		{
			const fw::ColiQueryHit& Hit = QueryResult.Hits[i];

			if (Hit.Normal.Y >= 0.0f)
			{
				float DistanceSqr = mm::Vec3::DistanceSqr(InPos, Hit.Position);

				if (DistanceSqr < BestDistanceSqr)
				{
					OutPos = Hit.Position;

					BestDistanceSqr = DistanceSqr;
					bAnyValid = true;
				}
			}
		}
	}

	return bAnyValid;
}

bool gmk::Util::GetPositionRotationYSnap(mm::Vec3& OutPos, mm::Quat& OutRot, const mm::Vec3& InPos, float InRange)
{
	fw::ColiQueryParams QueryParams;

	QueryParams.Type = fw::ColiQueryType_ResultMany;
	QueryParams.Flags = fw::ColiQueryFlag_Grand | fw::ColiQueryFlag_GrandChar;
	QueryParams.MaterialFlags = fw::ColiMaterialFlag_Slide | fw::ColiMaterialFlag_Solid;

	return GetPositionRotationYSnap(OutPos, OutRot, InPos, InRange, QueryParams);
}

bool gmk::Util::GetPositionRotationYSnap(mm::Vec3& OutPos, mm::Quat& OutRot, const mm::Vec3& InPos, float InRange, const fw::ColiQueryParams& InQueryParams)
{
	fw::ColiQueryResult QueryResult;

	fw::ColiQuery::TestLineChar(QueryResult, InPos, InPos - mm::Vec3(0.0f, InRange, 0.0f), InQueryParams);

	if (not QueryResult.bHit)
	{
		return false;
	}

	const fw::ColiQueryHit* BestHit = nullptr;
	float BestDistanceSqr = MM_LARGE_FLOAT;

	for (uint32 i = 0; i < QueryResult.HitCount; ++i)
	{
		const fw::ColiQueryHit& Hit = QueryResult.Hits[i];

		if (Hit.Normal.Y >= 0.0f)
		{
			float DistanceSqr = mm::Vec3::DistanceSqr(InPos, Hit.Position);

			if (DistanceSqr < BestDistanceSqr)
			{
				BestHit = &Hit;
				BestDistanceSqr = DistanceSqr;
			}
		}
	}

	if (not BestHit)
	{
		return false;
	}

	OutPos = BestHit->Position;

	mm::Vec3 Axis = mm::Vec3::Cross(mm::Vec3::UnitY, BestHit->Normal);

	if (mm::Vec3::IsNearlyZero(Axis))
	{
		OutRot = mm::Quat::Identity;
	}
	else
	{
		OutRot = mm::Quat::NormalAngle(mm::Vec3::Normalize(Axis), mm::Vec3::Angle(mm::Vec3::UnitY, BestHit->Normal));
	}

	return true;
}

bool gmk::Util::GetWaterHeight(float& OutHeight, const mm::Vec3& InPos, float InRange)
{
	fw::ColiQueryResult QueryResult;
	fw::ColiQueryParams QueryParams;

	QueryParams.Type = fw::ColiQueryType_ResultOne;
	QueryParams.Flags = fw::ColiQueryFlag_Grand | fw::ColiQueryFlag_GrandChar;

	if (fw::ColiQuery::TestLineChar(QueryResult, InPos + mm::Vec3(0.0f, InRange * 0.5f, 0.0f), InPos - mm::Vec3(0.0f, InRange * 0.5f, 0.0f), QueryParams))
	{
		if (QueryResult.Hits[0].Material->Id == GfEnvMaterialId::GfEnvMaterialId_Water)
		{
			OutHeight = QueryResult.Hits[0].Position.Y;

			return true;
		}
	}

	return false;
}

bool gmk::Util::CheckPopPositionSafe(mm::Vec3& OutPosition, GfEnemyActType InActType, const mm::Vec3& InPosition, float InChestHeight)
{
	if (InActType == GfEnemyActType_Fly)
	{
		OutPosition = InPosition;

		return true;
	}

	fw::ColiQueryParams QueryParams;

	QueryParams.Type = fw::ColiQueryType_ResultMany;
	QueryParams.Flags = fw::ColiQueryFlag_Grand | fw::ColiQueryFlag_GrandChar;
	QueryParams.MaterialFlags = fw::ColiMaterialFlag_Slide | fw::ColiMaterialFlag_Solid;

	if (not GetPositionYSnap(OutPosition, InPosition, 10.0f, QueryParams))
	{
		return false;
	}

	if (not IsNaviMeshExist(OutPosition))
	{
		return false;
	}

	return CheckPopWaterHeight(InActType, OutPosition, InChestHeight);
}

bool gmk::Util::CheckPopWaterHeight(GfEnemyActType InActType, const mm::Vec3& InPosition, float InChestHeight)
{
	float WaterHeight;
	bool bWater = GetWaterHeight(WaterHeight, InPosition, 10.0f);

	switch (InActType)
	{
		case GfEnemyActType_Walk:
			return not bWater;
		case GfEnemyActType_Float:
			return bWater;
		case GfEnemyActType_Wade:
			return not bWater or (WaterHeight - InPosition.Y) < InChestHeight;
		case GfEnemyActType_Fly:
			return true;
	}

	return false;
}

bool gmk::Util::IsBattle()
{
	return GfGameManager::IsBattle();
}

void gmk::Util::InitDistCond(gmk::DistCond& InCond, float InRadius)
{
	InCond.RadiusSqr = mm::Math::Sqr(InRadius);
}

void gmk::Util::InitDistCond(gmk::DistHeightCond& InCond, float InRadius, float InHeight)
{
	InCond.RadiusSqr = mm::Math::Sqr(InRadius);
	InCond.HeightSqr = mm::Math::Sqr(InHeight);
}

bool gmk::Util::IsValidDistCond(const gmk::DistCond& InCond)
{
	return InCond.RadiusSqr > 0.0f;
}

bool gmk::Util::IsValidDistCond(const gmk::DistHeightCond& InCond)
{
	return InCond.RadiusSqr > 0.0f or InCond.HeightSqr > 0.0f;
}

bool gmk::Util::CheckDistCond(const gmk::DistCond& InCond, const mm::Vec3& InPosition)
{
	if (not IsInterestPosExist())
	{
		return false;
	}

	mm::Vec3 InterestPos = GetInterestPos();
	mm::Vec3 Distance = InterestPos - InPosition;

	if (mm::Vec3::LengthSqr(Distance) > InCond.RadiusSqr)
	{
		return false;
	}

	return true;
}

bool gmk::Util::CheckDistCond(const gmk::DistHeightCond& InCond, const mm::Vec3& InPosition)
{
	if (not IsInterestPosExist())
	{
		return false;
	}

	mm::Vec3 InterestPos = GetInterestPos();
	mm::Vec3 Distance = InterestPos - InPosition;

	if (mm::Math::Sqr(Distance.Y) > InCond.HeightSqr)
	{
		return false;
	}

	if (mm::Vec3::LengthSqrXZ(Distance) > InCond.RadiusSqr)
	{
		return false;
	}

	return true;
}

void gmk::Util::InitScenarioCond(gmk::ScenarioCond& InCond, uint16 InScenarioMin, uint16 InScenarioMax)
{
	if (InScenarioMax >= InScenarioMin)
	{
		InCond.ScenarioMin = InScenarioMin;
		InCond.ScenarioMax = InScenarioMax;
	}
	else
	{
		InCond.ScenarioMin = 0;
		InCond.ScenarioMax = 0;
	}
}

bool gmk::Util::IsValidScenarioCond(const gmk::ScenarioCond& InCond)
{
	return InCond.ScenarioMax;
}

bool gmk::Util::CheckScenarioCond(const gmk::ScenarioCond& InCond)
{
	return mm::Math::IsWithin(GfDataUtil::GetScenario(), InCond.ScenarioMin, InCond.ScenarioMax);
}

void gmk::Util::InitQuestCond(gmk::QuestCond& InCond, uint16 InQuest, uint8 InQuestMin, uint8 InQuestMax)
{
	if (InQuestMax >= InQuestMin)
	{
		InCond.QuestId = InQuest;
		InCond.QuestMin = InQuestMin;
		InCond.QuestMax = InQuestMax;
	}
	else
	{
		InCond.QuestId = 0;
		InCond.QuestMin = 0;
		InCond.QuestMax = 0;
	}
}

bool gmk::Util::IsValidQuestCond(const gmk::QuestCond& InCond)
{
	return InCond.QuestId and InCond.QuestMin <= InCond.QuestMax;
}

bool gmk::Util::CheckQuestCond(const gmk::QuestCond& InCond)
{
	GfQuestState QuestState = GfQuestUtil::GetState(GfQuestUtil::MakeHandle(InCond.QuestId));

	return mm::Math::IsWithin(QuestState, InCond.QuestMin, InCond.QuestMax);
}

void gmk::Util::InitGameCond(gmk::GameCond& InCond, uint16 InConditionId)
{
	InCond.ConditionId = InConditionId;
}

bool gmk::Util::IsValidGameCond(const gmk::GameCond& InCond)
{
	return InCond.ConditionId;
}

bool gmk::Util::CheckGameCond(const gmk::GameCond& InCond)
{
	return GfGameCondition::IsCondition(InCond.ConditionId);
}

void gmk::Util::InitTimeCond(gmk::TimeCond& InCond, uint32 InTimeRangeMask)
{
	InCond.TimeRangeMask = InTimeRangeMask;
}

bool gmk::Util::IsValidTimeCond(const gmk::TimeCond& InCond)
{
	return InCond.TimeRangeMask;
}

bool gmk::Util::CheckTimeCond(const gmk::TimeCond& InCond)
{
	return InCond.TimeRangeMask & GfFieldTime::GetTimeRangeFlags();
}

void gmk::Util::InitWeatherCond(gmk::WeatherCond& InCond, uint32 InWeatherPresetMask)
{
	InCond.WeatherPresetMask = InWeatherPresetMask;
}

bool gmk::Util::IsValidWeatherCond(const gmk::WeatherCond& InCond)
{
	return InCond.WeatherPresetMask;
}

bool gmk::Util::CheckWeatherCond(const gmk::WeatherCond& InCond)
{
	return InCond.WeatherPresetMask & GfFieldWeather::GetCurrentWeatherPresetFlags();
}

void gmk::Util::InitInOutCond(gmk::InOutCond& InCond, bool bInIn, bool bInOut)
{
	InCond.bIn = bInIn;
	InCond.bOut = bInOut;
}

bool gmk::Util::CheckInOutCond(const gmk::InOutCond& InCond)
{
	if (InCond.bIn and InCond.bOut)
	{
		return true;
	}

	if (GfGameManager::IsRoom())
	{
		return InCond.bIn;
	}
	else
	{
		return InCond.bOut;
	}
}

void gmk::Util::InitCloudCond(gmk::CloudCond& InCond, uint32 InCloudSeaType)
{
	InCond.CloudSeaType = InCloudSeaType;
}

bool gmk::Util::IsValidCloudCond(const gmk::CloudCond& InCond)
{
	return InCond.CloudSeaType != NO_INDEX;
}

bool gmk::Util::CheckCloudCond(const gmk::CloudCond& InCond)
{
	return InCond.CloudSeaType == GfFieldWeather::GetCurrentCloudSea();
}

void gmk::Util::InitGimmickCond(gmk::GimmickCond& InCond, uint8 InType, uint16 InId)
{
	if (InType and InId)
	{
		InCond.Type = InType;
		InCond.Id = InId;
	}
	else
	{
		InCond.Type = 0;
		InCond.Id = 0;
	}
}

bool gmk::Util::IsValidGimmickCond(const gmk::GimmickCond& InCond)
{
	return InCond.Id and InCond.Type;
}

bool gmk::Util::CheckGimmickCond(const gmk::GimmickCond& InCond)
{
	gmk::Type Type;

	switch (InCond.Type)
	{
		case 1:
			Type = gmk::Type_MapGimmick;
			break;
		case 2:
			Type = gmk::Type_Door;
			break;
		default:
			return false;
	}

	gmk::Obj* GmkObj = gmk::Manager::Get().FindObjById(Type, InCond.Id);

	if (not GmkObj)
	{
		return false;
	}

	if (not GmkObj->IsValid())
	{
		return false;
	}

	if (Type == gmk::Type_MapGimmick)
	{
		if (not GmkObj->As<gmk::ObjMapGimmick>()->IsFinished())
		{
			return false;
		}
	}
	else if (Type == gmk::Type_Door)
	{
		if (not GmkObj->As<gmk::ObjDoor>()->IsFinished())
		{
			return false;
		}
	}

	return true;
}
