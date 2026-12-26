#pragma once

#include "gf.h"

#include "GfQuestCommon.h"

MM_NAMESPACE(gf)

class GfDataMercenaries : public mm::NoInstance
{
public:
	static GfMercenaryTeamData* GetTeamData(uint32 InTeamId);
	static GfMercenaryTeamData* GetTeamDataByIndex(uint32 InIndex);
	static uint32 GetTeamIdByIndex(uint32 InIndex);
	static uint32 GetTeamIdByBlade(uint32 InBladeId);
	static uint32 GetMissionIdByBlade(uint32 InBladeId);
	static uint32 GetTeamIdByMissionId(uint32 InMissionId);
	static uint32 GetTeamLeader(uint32 InTeamId);
	static uint32 GetReserveMax();
	static uint32 GetTeamMax();
	static uint32 GetLevel();
	static void SetLevel(uint32 InLevel);
	static void SetPoint(uint32 InPoint);
	static uint32 GetPoint();
	static uint32 GetPointMax();
	static bool IsValidTeamId(uint32 InTeamId);
	static uint32 GetTeamCount();
	static uint32 GetTeamPower(uint32 InTeamId);
	static uint32 GetTeamMaleCount(uint32 InTeamId);
	static uint32 GetTeamFemaleCount(uint32 InTeamId);
	static uint32 GetTeamAnimalCount(uint32 InTeamId);
	static uint32 GetTeamMission(uint32 InTeamId);
	static GfElapsedTime GetTeamMissionTime(uint32 InTeamId);
	static uint32 GetTeamMissionTime(uint32 InTeamId, uint32 InMissionId);
	static bool IsTeamStateEmpty(uint32 InTeamId);
	static bool IsTeamStateReward(uint32 InTeamId);
	static GfMercenariesMissionState GetMissionState(uint32 InMissionId);
	static void SetMissionState(uint32 InMissionId, GfMercenariesMissionState InState);
	static bool IsMissionComplete(uint32 InMissionId);
	static bool IsMissionCompleteFlag(uint32 InMissionId);
	static bool IsNewMission(uint32 InMissionId);
	static uint32 GetMissionCategory(uint32 InMissionId);
	static bool IsOrderOnlyOne(uint32 InMissionId);
	static bool IsEnableOrder(uint32 InMissionId);
	static uint32 GetMissionTime(uint32 InMissionId);
	static GfQuestHandle GetMissionQuestHandle(uint32 InMissionId);
	static uint32 GetMissionIdByQuest(GfQuestHandle InQuestHandle);
	static uint32 GetMissionPurposeId(uint32 InMissionId);
	static GfQuestTaskType GetMissionTaskType(uint32 InMissionId);
	static uint32 GetMissionMapId(uint32 InMissionId);
	static uint32 GetMissionZoneId(uint32 InMissionId);
	static bool GetZoneMission(mm::InlineVector<uint16, 500>& OutMissionIds, uint32 InZoneId);
	static bool IsMissionOrderTeam(uint32 InMissionId);
	static bool IsMissionOrderParty(uint32 InMissionId);
	static ui::Str GetMissionZoneName(uint32 InMissionId);
	static ui::Str GetMissionTitle(uint32 InMissionId);
	static ui::Str GetMissionSummary(uint32 InMissionId);
	static uint32 GetMissionFieldSkill(uint32 InMissionId, uint32 InIndex);
	static ui::Str GetMissionFieldSkillName(uint32 InMissionId, uint32 InSkillIndex);
	static bool GetMissionCondition(GfMercenariesMissionConditionInfo& OutConditionInfo, uint32 InMissionId, uint32 InConditionIndex);
	static void ClearNewMission(uint32 InMissionId);
	static uint32 GetMissionRewardId(uint32 InMissionId);
	static uint32 GetRewardAchievementRatio();
	static uint32 GetBladeWithLeader(uint32 InMissionId);
};

MM_NAMESPACE_END()
