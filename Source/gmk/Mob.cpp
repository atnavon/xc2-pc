#include "Mob.h"

#include "IMob.h"
#include "Obj.h"
#include "Set.h"
#include "Squad.h"
#include "Util.h"

#include "gf/GfBdat_FLD_MobGroupList.h"
#include "gf/GfBdat_FLD_MobPop.h"
#include "gf/GfBdat_FLD_NpcGroupId.h"
#include "gf/GfBdat_FLD_NpcMobMotionId.h"
#include "gf/GfObjAcc.h"
#include "gf/GfObjFactory.h"
#include "gf/GfObjManager.h"
#include "gf/GfObjSetupMob.h"
#include "gf/GfObjUtil.h"

#include "mm/InlineString.h"
#include "mm/Vector.h"

gmk::Mob::Mob()
{
}

gmk::Mob::~Mob()
{
	Dispose();
}

void gmk::Mob::Create(const gmk::MobParams& InParams)
{
	Dispose();

	const bdat::Sheet* Sheet = InParams.Sheet;
	const uint32 BdatId = InParams.Id;

	Params = InParams;
	GroupId = FLD_MobPop_Group(BdatId, Sheet);
	SquadId = FLD_MobPop_squadId(BdatId, Sheet);
	MotionId = FLD_MobPop_Mot(BdatId, Sheet);

	uint16 PopScenarioMin;
	uint16 PopScenarioMax;
	uint16 PopQuestId;
	uint8 PopQuestMin;
	uint8 PopQuestMax;
	uint32 PopTimeMask;
	uint16 PopConditionId;

	if (GroupId)
	{
		PopConditionId = FLD_NpcGroupId_Condition(GroupId);
		PopScenarioMin = FLD_NpcGroupId_ScenarioFlagMin(GroupId);
		PopScenarioMax = FLD_NpcGroupId_ScenarioFlagMax(GroupId);
		PopQuestId = FLD_NpcGroupId_QuestFlag(GroupId);
		PopQuestMin = FLD_NpcGroupId_QuestFlagMin(GroupId);
		PopQuestMax = FLD_NpcGroupId_QuestFlagMax(GroupId);
		PopTimeMask = FLD_NpcGroupId_TimeRange(GroupId);
	}
	else
	{
		PopConditionId = FLD_MobPop_Condition(BdatId, Sheet);
		PopScenarioMin = FLD_MobPop_ScenarioFlagMin(BdatId, Sheet);
		PopScenarioMax = FLD_MobPop_ScenarioFlagMax(BdatId, Sheet);
		PopQuestId = FLD_MobPop_QuestFlag(BdatId, Sheet);
		PopQuestMin = FLD_MobPop_QuestFlagMin(BdatId, Sheet);
		PopQuestMax = FLD_MobPop_QuestFlagMax(BdatId, Sheet);
		PopTimeMask = FLD_MobPop_TimeRange(BdatId, Sheet);
	}

	gmk::Util::InitGameCond(PopCondition, PopConditionId);
	gmk::Util::InitScenarioCond(PopScenario, PopScenarioMin, PopScenarioMax);
	gmk::Util::InitQuestCond(PopQuest, PopQuestId, PopQuestMin, PopQuestMax);
	gmk::Util::InitTimeCond(PopTime, PopTimeMask);

	BattleReaction = (GfBattleReaction)FLD_MobPop_BattleReaction(BdatId, Sheet);

	float PopRadius = FLD_MobPop_Visible_XZ(BdatId, Sheet);
	float PopHeight = FLD_MobPop_Visible_Y(BdatId, Sheet);
	float DepopRadius = mm::Math::Max(FLD_MobPop_Invisible_XZ(BdatId, Sheet), PopRadius + 1.0f);
	float DepopHeight = mm::Math::Max(FLD_MobPop_Invisible_Y(BdatId, Sheet), PopHeight + 1.0f);

	gmk::Util::InitDistCond(PopDistance, PopRadius, PopHeight);
	gmk::Util::InitDistCond(DepopDistance, DepopRadius, DepopHeight);

	GameObjHandles = mm::New<mm::Vector<GfObjHandle>>(MM_TAG_ALLOC(GfMem_Program));

	CreateSquad(SquadId);

	UpdateFunc = &gmk::Mob::SeqUpdatePopDepop;
}

void gmk::Mob::Dispose()
{
	UpdateFunc = nullptr;
	CondFlags.Clear();

	DisposeSquad();
	DisposeGameObjs(false);

	mm::SafeDelete(GfMem_Program, GameObjHandles);

	Params = gmk::MobParams();
}

void gmk::Mob::Update(float InDeltaTime)
{
	if (not IsValid())
	{
		return;
	}

	UpdateFunc.TryInvoke(this, InDeltaTime);
}

void gmk::Mob::SeqUpdatePopDepop(float InDeltaTime)
{
	if (not gmk::Util::IsInterestPosExist())
	{
		return;
	}

	UpdatePopDepopCond();

	if (CanPopGameObj())
	{
		CreateGameObjs();

		Params.Interface->IMob_OnCreateGameObjs(GameObjHandles->GetCapacity());
	}
	else if (CanDepopGameObj())
	{
		DisposeGameObjs(true);
	}

	if (CondFlags.Test(gmk::MobCondFlag_PopDist))
	{
		UpdatePopInfo();
	}
}

void gmk::Mob::SeqWaitFadeOut(float InDeltaTime)
{
	if (not GameObjHandles->IsEmpty())
	{
		return;
	}

	GameObjHandles->Finalize();

	DisposePopInfo();

	UpdateFunc = &gmk::Mob::SeqUpdatePopDepop;
}

void gmk::Mob::CreateGameObjs()
{
	DisposeGameObjs(false);
	CreatePopInfo(Params.Sheet, Params.Id);

	GameObjHandles->Initialize(GfMem_Program, PopInfo.Count);
}

void gmk::Mob::DisposeGameObjs(bool bInFadeOut)
{
	if (not IsGameObjExist())
	{
		return;
	}

	uint32 GameObjCount = GetGameObjCount();

	for (uint32 i = 0; i < GameObjCount; ++i)
	{
		GfObjHandle GameObjHandle = GetGameObjHandle(i);

		if (bInFadeOut)
		{
			gmk::Util::DisposeGameObj(GameObjHandle, 1.0f);
		}
		else
		{
			gmk::Util::DestroyGameObj(GameObjHandle);
		}
	}

	if (bInFadeOut)
	{
		UpdateFunc = &gmk::Mob::SeqWaitFadeOut;
	}
	else
	{
		GameObjHandles->Finalize();

		DisposePopInfo();
	}
}

void gmk::Mob::RemoveGameObj(GfObjHandle InGameObjHandle)
{
	if (not InGameObjHandle)
	{
		return;
	}

	GameObjHandles->Remove(InGameObjHandle);
}

void gmk::Mob::CreateSquad(uint32 InSquadId)
{
	DisposeSquad();

	if (InSquadId)
	{
		gmk::SquadParams SquadParams;

		SquadParams.SetId = Params.Obj->GetSet()->GetId();
		SquadParams.LeaderObjIndex = InSquadId - 1;
		SquadParams.MemberCount = 1;

		Squad = mm::New<gmk::Squad>(MM_TAG_ALLOC(GfMem_Program));
		Squad->Create(SquadParams);
	}
}

void gmk::Mob::DisposeSquad()
{
	mm::SafeRelease(Squad);
}

void gmk::Mob::CreatePopInfo(const bdat::Sheet* InSheet, uint32 InBdatId)
{
	DisposePopInfo();

	PopInfo.ScaleMin = FLD_MobPop_ScaleMin(InBdatId, InSheet);
	PopInfo.ScaleMax = FLD_MobPop_ScaleMax(InBdatId, InSheet);
	PopInfo.MotionSpeedMin = FLD_MobPop_MotSpeedMin(InBdatId, InSheet);
	PopInfo.MotionSpeedMax = FLD_MobPop_MotSpeedMax(InBdatId, InSheet);
	PopInfo.GroupId = FLD_MobPop_Group(InBdatId, InSheet);
	PopInfo.MotionId = FLD_MobPop_Mot(InBdatId, InSheet);
	PopInfo.MountPoint = FLD_MobPop_MountPoint(InBdatId, InSheet);
	PopInfo.MountResourceId = FLD_MobPop_MountObject(InBdatId, InSheet);
	PopInfo.MountPoint2 = FLD_MobPop_MountPoint2(InBdatId, InSheet);
	PopInfo.MountResourceId2 = FLD_MobPop_MountObject2(InBdatId, InSheet);
	PopInfo.SquadId = FLD_MobPop_squadId(InBdatId, InSheet);

	if (PopInfo.GroupId)
	{
		PopInfo.GroupMemberCount = FLD_NpcGroupId_memberNum(PopInfo.GroupId);
	}

	uint16 MobId = FLD_MobPop_MobID(InBdatId, InSheet);
	uint16 MobGroupId = FLD_MobPop_MOBGroupID(InBdatId, InSheet);

	if (MobId)
	{
		PopInfo.MobIds.Add(MobId);
	}
	else if (MobGroupId)
	{
		for (uint32 i = 0; i < PopInfo.MobIds.GetCapacity(); ++i)
		{
			if (uint16 MobGroupMobId = FLD_MobGroupList_MOBID(MobGroupId, i))
			{
				PopInfo.MobIds.Add(MobGroupMobId);
			}
		}
	}
	else
	{
		PopInfo.MobIds.Add(0);
	}

	uint8 PopMin = FLD_MobPop_PopMin(InBdatId, InSheet);
	uint8 PopMax = FLD_MobPop_PopMax(InBdatId, InSheet);

	PopInfo.Count = mm::ThreadRand::Int(PopMin, PopMax);
}

void gmk::Mob::DisposePopInfo()
{
	PopInfo.Count = 0;
	PopInfo.MobIds.Clear();
}

void gmk::Mob::UpdatePopInfo()
{
	if (not Params.Obj->CanCreateGameObj())
	{
		return;
	}

	if (gmk::Util::IsBattle())
	{
		if (BattleReaction == GfBattleReaction_Flee)
		{
			return;
		}
	}

	if (PopInfo.Count == GetGameObjCount())
	{
		return;
	}

	uint32 MobId = PopInfo.MobIds.Rand();

	if (PopInfo.SquadId)
	{
		if (GetGameObjCount())
		{
			if (not GfObjAcc(GetGameObjHandle(0)).IsValidTransform())
			{
				return;
			}
		}
		else
		{
			MobId = PopInfo.MobIds[0];
		}
	}

	GfObjHandle GameObjHandle;
	mm::Vec3 PopPosition;
	mm::Vec3 PopRotation;

	if (MobId)
	{
		if (Params.Interface->IMob_FindPopPosRot(PopPosition, PopRotation))
		{
			GameObjHandle = GfObjFactory::CreateGmkMob(MobId, PopInfo.MountPoint, PopInfo.MountResourceId, PopInfo.MountPoint2, PopInfo.MountResourceId2);
		}
	}
	else
	{
		PopPosition = Params.Obj->GetPosition();
		PopRotation = Params.Obj->GetRotation();
		GameObjHandle = GfObjFactory::CreateMobNull();
	}

	if (not GameObjHandle)
	{
		if (Params.Obj->GetType() != gmk::Type_Mob)
		{
			return;
		}

		if (not gmk::Util::IsInterestPosExist())
		{
			return;
		}

		gmk::Util::AddFailedPopDistanceSqr(mm::Vec3::DistanceSqr(gmk::Util::GetInterestPos(), Params.Obj->GetPosition()));
	}
	else
	{
		GfObjSetupMob* GameObjSetup = GfObjUtil::GetSetupMob(GameObjHandle);
		uint8 Scale = mm::ThreadRand::Int(PopInfo.ScaleMin, PopInfo.ScaleMax);
		uint8 MotionSpeed = mm::ThreadRand::Int(PopInfo.MotionSpeedMin, PopInfo.MotionSpeedMax);

		GameObjSetup->Scale *= mm::Vec3(Scale / 100.0f);
		GameObjSetup->MotionSpeed = MotionSpeed;

		if (PopInfo.MotionId)
		{
			GameObjSetup->AsmState = FLD_NpcMobMotionId_cmdName(PopInfo.MotionId);

			if (not GameObjSetup->AsmState.IsEmpty())
			{
				GameObjSetup->AsmState[0] = 'S';
			}
		}
		else
		{
			if (Params.Obj->GetType() == gmk::Type_RoutedMob)
			{
				GameObjSetup->AsmState = "S_move";
			}
			else
			{
				GameObjSetup->AsmState = "S_idle";
			}
		}

		GameObjSetup->Position = PopPosition;
		GameObjSetup->Rotation = PopRotation;

		GameObjHandles->Add(GameObjHandle);

		if (PopInfo.GroupId and PopInfo.GroupMemberCount)
		{
			GfObjManager::SetMultiBind(GameObjHandle, PopInfo.GroupId, PopInfo.GroupMemberCount, false);
		}

		gmk::Util::BindGameObj(GameObjHandle, Params.Obj);
		ApplyDisp(GameObjHandle);

		Params.Interface->IMob_OnPopGameObj(GameObjHandle);
	}
}

void gmk::Mob::UpdatePopDepopCond()
{
	CondFlags.Set(gmk::MobCondFlag_PopCommon, IsPopCondMatchedExceptDist());
	CondFlags.Set(gmk::MobCondFlag_PopDist, IsPopDistCondMatched());
	CondFlags.Set(gmk::MobCondFlag_DepopDist, IsDepopDistCondMatched());
}

bool gmk::Mob::IsPopCondMatchedExceptDist() const
{
	if (gmk::Util::IsValidScenarioCond(PopScenario) and not gmk::Util::CheckScenarioCond(PopScenario))
	{
		return false;
	}

	if (gmk::Util::IsValidQuestCond(PopQuest) and not gmk::Util::CheckQuestCond(PopQuest))
	{
		return false;
	}

	if (gmk::Util::IsValidTimeCond(PopTime) and not gmk::Util::CheckTimeCond(PopTime))
	{
		return false;
	}

	if (gmk::Util::IsValidGameCond(PopCondition) and not gmk::Util::CheckGameCond(PopCondition))
	{
		return false;
	}

	if (gmk::Util::IsBattle())
	{
		if (BattleReaction == GfBattleReaction_Vanish)
		{
			return false;
		}
	}

	return true;
}

bool gmk::Mob::IsPopDistCondMatched() const
{
	mm::Vec3 CheckPos;

	if (not Params.Interface->IMob_GetCheckPos(CheckPos))
	{
		return false;
	}

	if (not gmk::Util::CheckDistCond(PopDistance, CheckPos))
	{
		return false;
	}

	if (not gmk::Util::IsInterestPosExist())
	{
		return false;
	}

	if (mm::Vec3::DistanceSqr(gmk::Util::GetInterestPos(), CheckPos) > gmk::Util::GetMobPopDistanceSqr())
	{
		return false;
	}

	return true;
}

bool gmk::Mob::IsDepopDistCondMatched() const
{
	mm::Vec3 CheckPos;

	if (not Params.Interface->IMob_GetCheckPos(CheckPos))
	{
		return false;
	}

	if (not gmk::Util::CheckDistCond(DepopDistance, CheckPos))
	{
		return true;
	}

	return false;
}

void gmk::Mob::SetDisp(bool bInDisp)
{
	bDisp = bInDisp;

	ApplyDisp();
}

void gmk::Mob::ApplyDisp()
{
	if (not IsValid())
	{
		return;
	}

	uint32 GameObjCount = GetGameObjCount();

	for (uint32 i = 0; i < GameObjCount; ++i)
	{
		ApplyDisp(GetGameObjHandle(i));
	}
}

void gmk::Mob::ApplyDisp(GfObjHandle InGameObjHandle)
{
	if (gmk::Util::GetBoundGameObj(InGameObjHandle))
	{
		gmk::Util::SetGameObjDisp(InGameObjHandle, bDisp);
	}
}

bool gmk::Mob::CanPopGameObj() const
{
	if (IsGameObjExist())
	{
		return false;
	}

	return CondFlags.Test(gmk::MobCondFlag_PopCommon) and CondFlags.Test(gmk::MobCondFlag_PopDist);
}

bool gmk::Mob::CanDepopGameObj() const
{
	if (not IsGameObjExist())
	{
		return false;
	}

	return not CondFlags.Test(gmk::MobCondFlag_PopCommon) or CondFlags.Test(gmk::MobCondFlag_DepopDist);
}

bool gmk::Mob::IsPopFinished() const
{
	if (mm::Math::IsWithin(GfObjManager::GetObjCapacity(GfObjType_Mob), 1, GfObjManager::GetObjCount(GfObjType_Mob)))
	{
		return true;
	}

	if (not CondFlags.Test(gmk::MobCondFlag_PopCommon) or not CondFlags.Test(gmk::MobCondFlag_PopDist))
	{
		return true;
	}

	return GetPopCountMax() == GetGameObjCount();
}

bool gmk::Mob::IsValid() const
{
	if (not GameObjHandles)
	{
		return false;
	}

	if (SquadId)
	{
		if (not Squad)
		{
			return false;
		}

		if (not Squad->IsValid())
		{
			return false;
		}
	}

	return true;
}

bool gmk::Mob::IsValidView() const
{
	if (not IsPopFinished())
	{
		return false;
	}

	uint32 GameObjCount = GetGameObjCount();

	for (uint32 i = 0; i < GameObjCount; ++i)
	{
		if (GfObjHandle GameObjHandle = GetGameObjHandle(i))
		{
			if (not GfObjUtil::IsSearchEmptyResource(GameObjHandle))
			{
				if (not gmk::Util::IsValidView(GameObjHandle))
				{
					return false;
				}
			}
		}
	}

	return true;
}

bool gmk::Mob::IsGameObjExist() const
{
	if (not GameObjHandles)
	{
		return false;
	}

	uint32 GameObjCount = GetGameObjCount();

	for (uint32 i = 0; i < GameObjCount; ++i)
	{
		if (GetGameObjHandle(i))
		{
			return true;
		}
	}

	return false;
}

uint32 gmk::Mob::GetPopCountMax() const
{
	return PopInfo.Count;
}

uint32 gmk::Mob::GetGameObjCount() const
{
	return GameObjHandles->GetSize();
}

GfObjHandle gmk::Mob::GetGameObjHandle(uint32 InIndex) const
{
	return (*GameObjHandles)[InIndex];
}

gmk::Squad* gmk::Mob::GetSquad() const
{
	return Squad;
}
