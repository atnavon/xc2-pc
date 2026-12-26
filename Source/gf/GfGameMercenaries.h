#pragma once

#include "gf.h"

#include "GfQuestCommon.h"
#include "GfSingleton.h"

#include "mm/InlineVector.h"

MM_NAMESPACE(gf)

class GfGameMercenaries : public GfSingleton<GfGameMercenaries>
{
public:
	static void Update(const fw::UpdateInfo& InUpdateInfo);
	static void Event_MercenariesMissionState(uint32 InMissionId, GfMercenariesMissionState InState, GfMercenariesMissionState InPrevState);
	static void Event_MapJump(GfEventType InType, const GfMapJumpEventParams& InParams);
	static void QuestEvent_OrderQuest(GfQuestHandle InQuestHandle);
	static void QuestEvent_CompleteQuest(GfQuestHandle InQuestHandle, GfQuestState InState);
	static void UpdateMissionAutoStart();
	static bool IsQuestMission(GfQuestHandle InQuestHandle);
	static void AddPoint(uint32 InAmount);
	static void SetLevel(uint32 InLevel);
	static void SetMissionState(uint32 InMissionId, GfMercenariesMissionState InState);
	static void SetMissionComplete(uint32 InMissionId);
	static void ApplyMercenariesLevel(GfQuestHandle InQuestHandle);
	static void ApplyDestroyMission();
	static void RebuildAutoStartList();
	static void ExecMissionReward(uint32 InMissionId);
	static void ExecMissionRewardAchievementBonusForBlade(uint32 InMissionId);
	static void ExecMissionAchievementForBlade(uint32 InMissionId);
	static void SetMissionCompleteForce(uint32 InMissionId);
	static void CancelMission(uint32 InMissionId);
	static bool OrderMission(uint32 InTeamId, uint32 InMissionId);
	static bool AddTeamMember(uint32 InTeamId, uint32 InBladeId);
	static void ClearTeamMember(uint32 InTeamId);
	static void ClearTeamMemberForHana(uint32 InTeamId);
	static void StopMissionTime(bool bInEnable);
	static uint32 GetRewardGold(uint32 InMissionId);
	static uint32 GetRewardGoldBonus(uint32 InMissionId);
	static uint32 GetRewardExp(uint32 InMissionId);
	static uint32 GetRewardExpBonus(uint32 InMissionId);
	static uint32 GetRewardDevelop(uint32 InMissionId);
	static uint32 GetRewardDevelopBonus(uint32 InMissionId);
	static uint32 GetRewardTrust(uint32 InMissionId);
	static uint32 GetRewardMercenariesPoint(uint32 InMissionId);

	GfGameMercenaries();
	virtual ~GfGameMercenaries() override;

private:
	bool bStopMissionTime = false;
	mm::InlineVector<uint16, 512> AutoStartMissionIds;
};

MM_NAMESPACE_END()
