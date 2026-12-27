#include "Npc.h"

#include "INpc.h"
#include "NpcGroup.h"
#include "Obj.h"
#include "Set.h"
#include "Util.h"

#include "gf/GfBdat_FLD_NpcGroupId.h"
#include "gf/GfBdat_FLD_NpcPop.h"

gmk::Npc::Npc()
{
}

gmk::Npc::~Npc()
{
}

void gmk::Npc::Create(const gmk::NpcParams& InParams)
{
	Dispose();

	const bdat::Sheet* Sheet = InParams.Sheet;
	const uint32 BdatId = InParams.Id;

	Params = InParams;

	GroupId = FLD_NpcPop_Group(BdatId, Sheet);
	BattleReaction = (GfBattleReaction)FLD_NpcPop_BattleReaction(BdatId, Sheet);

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
		PopConditionId = FLD_NpcPop_Condition(BdatId, Sheet);
		PopScenarioMin = FLD_NpcPop_ScenarioFlagMin(BdatId, Sheet);
		PopScenarioMax = FLD_NpcPop_ScenarioFlagMax(BdatId, Sheet);
		PopQuestId = FLD_NpcPop_QuestFlag(BdatId, Sheet);
		PopQuestMin = FLD_NpcPop_QuestFlagMin(BdatId, Sheet);
		PopQuestMax = FLD_NpcPop_QuestFlagMax(BdatId, Sheet);
		PopTimeMask = FLD_NpcPop_TimeRange(BdatId, Sheet);
	}

	gmk::Util::InitGameCond(PopCondition, PopConditionId);
	gmk::Util::InitScenarioCond(PopScenario, PopScenarioMin, PopScenarioMax);
	gmk::Util::InitQuestCond(PopQuest, PopQuestId, PopQuestMin, PopQuestMax);
	gmk::Util::InitTimeCond(PopTime, PopTimeMask);

	float PopRadius = FLD_NpcPop_Visible_XZ(BdatId, Sheet);
	float PopHeight = FLD_NpcPop_Visible_Y(BdatId, Sheet);
	float DepopRadius = mm::Math::Max(FLD_NpcPop_Invisible_XZ(BdatId, Sheet), PopRadius + 1.0f);
	float DepopHeight = mm::Math::Max(FLD_NpcPop_Invisible_Y(BdatId, Sheet), PopHeight + 1.0f);

	gmk::Util::InitDistCond(PopDistance, PopRadius, PopHeight);
	gmk::Util::InitDistCond(DepopDistance, DepopRadius, DepopHeight);

	Params.Obj->GetSet()->GetNpcManager().AddNpc(this);
}

void gmk::Npc::Dispose()
{
	if (Params.Obj)
	{
		Params.Obj->GetSet()->GetNpcManager().RemoveNpc(this);
	}

	Params = gmk::NpcParams();
}

void gmk::Npc::RemoveGameObj(GfObjHandle InGameObjHandle)
{
	UnbindGameObj(InGameObjHandle);

	if (Group->GetGameObjHandle() == InGameObjHandle)
	{
		Group->DisposeGameObj(false);
	}
}

void gmk::Npc::SetGroup(gmk::NpcGroup* InGroup)
{
	Group = InGroup;
}

bool gmk::Npc::FindPopPosRot(mm::Vec3& OutPosition, mm::Vec3& OutRotation)
{
	return Params.Interface->INpc_FindPopPosRot(OutPosition, OutRotation);
}

void gmk::Npc::BindGameObj(GfObjHandle InGameObjHandle)
{
	gmk::Util::BindGameObj(InGameObjHandle, Params.Obj);

	Params.Interface->INpc_OnPopGameObj(InGameObjHandle);
}

void gmk::Npc::UnbindGameObj(GfObjHandle InGameObjHandle)
{
	Params.Interface->INpc_OnDepopGameObj(InGameObjHandle);

	gmk::Util::UnbindGameObj(InGameObjHandle);
}

void gmk::Npc::ApplyGameObjDisp()
{
	Params.Obj->ApplyDisp();
}

bool gmk::Npc::IsPopCondMatchedExceptDist() const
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

bool gmk::Npc::IsPopDistCondMatched() const
{
	mm::Vec3 CheckPos;

	if (not Params.Interface->INpc_GetCheckPos(CheckPos))
	{
		return false;
	}

	return gmk::Util::CheckDistCond(PopDistance, CheckPos);
}

bool gmk::Npc::IsDepopDistCondMatched() const
{
	mm::Vec3 CheckPos;

	if (not Params.Interface->INpc_GetCheckPos(CheckPos))
	{
		return false;
	}

	return not gmk::Util::CheckDistCond(DepopDistance, CheckPos);
}

GfObjHandle gmk::Npc::GetGameObjHandle() const
{
	if (Group)
	{
		if (GfObjHandle GameObjHandle = Group->GetGameObjHandle())
		{
			if (gmk::Util::GetBoundGameObj(GameObjHandle) == Params.Obj)
			{
				return GameObjHandle;
			}
		}
	}

	return GfObjHandle();
}

const bdat::Sheet* gmk::Npc::GetSheet() const
{
	return Params.Sheet;
}

uint32 gmk::Npc::GetId() const
{
	return Params.Id;
}

bool gmk::Npc::IsActive() const
{
	if (not Group)
	{
		return false;
	}

	if (Group->GetActiveNpc() != this)
	{
		return false;
	}

	return true;
}
