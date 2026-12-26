#pragma once

#include "gf.h"

MM_NAMESPACE(gf)

constexpr uint32 GF_QUEST_ID_MAX = 16000;
constexpr uint32 GF_QUEST_ID_INVALID = 30000;
constexpr uint32 GF_QUEST_TASK_MAX = 4;
constexpr uint32 GF_QUEST_REWARD_ITEM_MAX = 4;

MM_HANDLE_TYPE_COND(GfQuestHandle, uint32, 0, uint16 Id, uint16 AchievementIndex, , Id > 0 and Id < GF_QUEST_ID_INVALID);

enum GfQuestCategory : uint8
{
	GfQuestCategory_None,
	GfQuestCategory_Scenario = 1,
	GfQuestCategory_Blade = 2,
	GfQuestCategory_Side = 3,
	GfQuestCategory_Mercenaries = 5,
	GfQuestCategory_Achievement = 6,
	GfQuestCategory_COUNT,
};

enum GfQuestState : uint8
{
	GfQuestState_NotOrder,
	GfQuestState_Order,
	GfQuestState_CompleteA,
	GfQuestState_CompleteB,
};

enum GfQuestTaskType : uint8
{
	GfQuestTaskType_None = 0,
	GfQuestTaskType_Battle = 1,
	GfQuestTaskType_ItemSet = 2,
	GfQuestTaskType_Collect = 3,
	GfQuestTaskType_UseItem = 4,
	GfQuestTaskType_Reach = 5,
	GfQuestTaskType_Talk = 6,
	GfQuestTaskType_Event = 7,
	GfQuestTaskType_Gimmick = 8,
	GfQuestTaskType_Mercenaries = 9,
	GfQuestTaskType_Condition = 10,
	GfQuestTaskType_FieldSkill = 11,
	GfQuestTaskType_StatCount = 12,
};

enum GfQuestIconType : uint8
{
	GfQuestIconType_None,
	GfQuestIconType_Scenario,
	GfQuestIconType_Quest,
	GfQuestIconType_Objective,
};

struct GfQuestTaskInfo
{
	GfQuestHandle QuestHandle;
	uint8 TaskIndex = 0;
	GfQuestTaskType TaskType = GfQuestTaskType_None;
	uint16 PurposeId = 0;
	uint16 TaskId = 0;
};

struct GfQuestReward
{
	uint32 Money = 0;
	uint16 Coin = 0;
	uint16 Sp = 0;
	uint32 Exp = 0;
	uint16 DevelopZoneId = 0;
	uint16 DevelopPoints = 0;
	uint16 TrustPoints = 0;
	uint16 MercenaryPoints = 0;
	GfIdea Idea = GfIdea_Bravery;
	uint16 IdeaValue = 0;
	uint16 ItemIds[GF_QUEST_REWARD_ITEM_MAX] = {};
	uint8 ItemAmounts[GF_QUEST_REWARD_ITEM_MAX] = {};
	uint16 BladeId = 0;
};

enum GfQuestTargetCollectType : uint8
{
	GfQuestTargetCollectType_None,
	GfQuestTargetCollectType_Treasure,
	GfQuestTargetCollectType_Precious,
	GfQuestTargetCollectType_Enemy,
	GfQuestTargetCollectType_Collection,
};

enum GfQuestReachType : uint8
{
	GfQuestReachType_None,
	GfQuestReachType_DiscoverLandmark,
	GfQuestReachType_ArriveLandmark,
	GfQuestReachType_ArrivePlace,
};

MM_NAMESPACE_END()
