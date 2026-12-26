#include "GfSmallComMissionComplete.h"

#include "GfDataMercenaries.h"
#include "GfGameMercenaries.h"
#include "GfMercenariesCommon.h"
#include "GfReqSmallComManager.h"

GfSmallComHandle GfSmallComMissionComplete::Create(uint32 InMissionId)
{
	GfMercenariesMissionState State = GfDataMercenaries::GetMissionState(InMissionId);

	if (not mm::OneOf(State, GfMercenariesMissionState_Active, GfMercenariesMissionState_Reward))
	{
		return GfSmallComHandle();
	}

	return GfReqSmallComManager::AddRequest(mm::New<GfSmallComMissionComplete>(MM_TAG_ALLOC(GfMem_Program), InMissionId));
}

GfSmallComMissionComplete::GfSmallComMissionComplete(uint32 InMissionId)
	: GfSmallCom(GfSmallComType_MissionComplete)
{
	MissionId = InMissionId;
}

bool GfSmallComMissionComplete::Update(const fw::UpdateInfo& InUpdateInfo)
{
	GfMercenariesMissionState State = GfDataMercenaries::GetMissionState(MissionId);

	if (State == GfMercenariesMissionState_Reward)
	{
		GfGameMercenaries::ExecMissionReward(MissionId);
	}
	else if (State == GfMercenariesMissionState_Active)
	{
		uint32 TeamId = GfDataMercenaries::GetTeamIdByMissionId(MissionId);

		GfGameMercenaries::SetMissionCompleteForce(MissionId);
		GfGameMercenaries::ExecMissionRewardAchievementBonusForBlade(MissionId);
		GfGameMercenaries::ExecMissionAchievementForBlade(MissionId);
		GfGameMercenaries::ClearTeamMember(TeamId);

		return false;
	}

	return true;
}
