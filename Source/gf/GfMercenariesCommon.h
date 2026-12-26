#pragma once

#include "gf.h"

MM_NAMESPACE(gf)

enum GfMercenariesConfigId : uint32
{
	GfMercenariesConfigId_RewardBonusRateLevel1 = 11,
	GfMercenariesConfigId_RewardBonusRateLevel2 = 12,
	GfMercenariesConfigId_RewardBonusRateLevel3 = 13,
	GfMercenariesConfigId_RewardBonusRateLevel4 = 14,
	GfMercenariesConfigId_RewardBonusRateLevel5 = 15,
	GfMercenariesConfigId_RewardAchievementRate = 16,
	GfMercenariesConfigId_MissionTimeMinRate = 17,
};

enum GfMercenariesMissionState : uint8
{
	GfMercenariesMissionState_None = 0,
	GfMercenariesMissionState_Ready = 1,
	GfMercenariesMissionState_Active = 2,
	GfMercenariesMissionState_Reward = 3,
	GfMercenariesMissionState_Complete = 4,
};

enum GfMercenariesRequestConditionType : uint8
{
	GfMercenariesRequestConditionType_None,
	GfMercenariesRequestConditionType_WeaponType,
	GfMercenariesRequestConditionType_Power,
	GfMercenariesRequestConditionType_Race,
	GfMercenariesRequestConditionType_Gender,
	GfMercenariesRequestConditionType_Arts,
	GfMercenariesRequestConditionType_FieldSkill,
	GfMercenariesRequestConditionType_Attribute,
};

struct GfMercenariesMissionConditionInfo
{
	GfMercenariesRequestConditionType ConditionType = GfMercenariesRequestConditionType_None;
	uint32 Param1 = 0;
	uint32 Param2 = 0;
	uint32 RequiredBladeCount = 0;
};

MM_NAMESPACE_END()
