#pragma once

#include "gf.h"

#include "GfQuestCommon.h"

#include "ui/Str.h"

MM_NAMESPACE(gf)

struct GfQuestTaskLogInfo
{
	GfQuestHandle QuestHandle;
	GfQuestTaskType Type = GfQuestTaskType_None;
	uint32 Max = 0;
	uint32 Count = 0;
	uint32 ItemId = 0;
	uint32 ItemCategory = 0;
	ui::Str Text;
	bool bComplete = false;
};

class GfQuestTaskUtil : public mm::NoInstance
{
public:
	static GfQuestTaskInfo GetInfo(GfQuestHandle InQuestHandle, uint32 InTaskIndex = 0);
	static GfQuestTaskInfo GetInfo(GfQuestHandle InQuestHandle, uint32 InTaskIndex, uint32 InPurposeId);
	static void SetupOrderTask(GfQuestHandle InQuestHandle);
	static void SetupOrderTaskForInitialize(GfQuestHandle InQuestHandle);
	static void RefreshTaskParams(GfQuestHandle InQuestHandle);
	static void ClearTask(GfQuestHandle InQuestHandle);
	static GfQuestState UpdateTask(GfQuestHandle InQuestHandle);
	static void RegisterTaskAchievement(GfQuestHandle InQuestHandle);
	static void UnregisterTaskAchievement(GfQuestHandle InQuestHandle);
	static void IncreaseTaskAchievementStats(uint32 InStatsId, uint32 InCount);
	static void SetupAchievementCount(const GfQuestTaskInfo& InTaskInfo);
	static void UpdateGetItemTask(uint32 InItemId, bool bInIsAdd);
	static void UpdateUseItemTask(uint32 InItemId, uint32 InDriverId);
	static void UpdateBattleTask(uint32 InArrangeId);
	static void CompleteTask(const GfQuestTaskInfo& InTaskInfo);
	static void CompleteReachTask(GfQuestReachType InType, uint32 InPlaceId);
	static void CompleteTalkTask(uint32 InTaskId, GfQuestHandle InExcludeQuestHandle);
	static void CompleteEventTask(uint32 InEventId);
	static void CompleteGimmickTask(gmk::Type InType, uint32 InId);
	static void RemoveQuestItem(const GfQuestTaskInfo& InTaskInfo);
	static void ResetCollectUseCount(const GfQuestTaskInfo& InTaskInfo);
	static bool IncreaseCollectUseCount(const GfQuestTaskInfo& InTaskInfo, uint32 InItemId);
	static bool DecreaseCollectUseCount(const GfQuestTaskInfo& InTaskInfo, uint32 InItemId);
	static void ResetSuppressCount(const GfQuestTaskInfo& InTaskInfo);
	static bool IncreaseSuppressCount(const GfQuestTaskInfo& InTaskInfo);
	static bool ResetBattleTaskForBattleEnd(mm::InlineVector<uint16, 128>& OutEnemyIds, GfQuestHandle InQuestHandle);
	static void ResetBattleTaskForPlayerDead(GfQuestHandle InQuestHandle);
	static bool GetBattleTaskEnemyIds(mm::InlineVector<uint16, 128>& OutEnemyIds, const GfQuestTaskInfo& InTaskInfo);
	static bool IsReduceHpQuest(GfQuestHandle InQuestHandle);
	static uint32 GetReduceHpLimit(GfQuestHandle InQuestHandle, GfObjHandle InObjHandle);
	static bool IsReduceHpObj(GfQuestHandle InQuestHandle, GfObjHandle InObjHandle);
	static bool HasBattleTask(GfQuestHandle InQuestHandle);
	static uint32 GetGimmickTaskId(gmk::Type InType, uint32 InTaskId);
	static uint8 GetGimmickTaskEndCheck(gmk::Type InType, uint32 InId);
	static bool SetCompleteFlag(const GfQuestTaskInfo& InTaskInfo, bool bInComplete);
	static bool IsCompleteFlag(const GfQuestTaskInfo& InTaskInfo);
	static bool GetLogInfo(GfQuestTaskLogInfo& OutTaskLogInfo, GfQuestHandle InQuestHandle, uint32 InTaskIndex);
	static bool GetCount(const GfQuestTaskInfo& InTaskInfo, uint32& OutMax, uint32& OutCount, uint32& OutItemId, uint32& OutItemCategory);
	static bool IsHideUI(const GfQuestTaskInfo& InTaskInfo);
	static bool IsEnableCondition(const GfQuestTaskInfo& InTaskInfo);
	static uint32 GetCollectUseCount(const GfQuestTaskInfo& InTaskInfo);
	static uint32 GetCollectUseLimit(const GfQuestTaskInfo& InTaskInfo);
	static uint32 GetCollectUseItem(const GfQuestTaskInfo& InTaskInfo);
	static uint32 GetCollectUseItemCategory(const GfQuestTaskInfo& InTaskInfo);
	static uint32 GetCollectUseFlagIndex(const GfQuestTaskInfo& InTaskInfo);
	static uint32 GetSuppressCount(const GfQuestTaskInfo& InTaskInfo);
	static uint32 GetSuppressLimit(const GfQuestTaskInfo& InTaskInfo);
	static bool GetGenericFlagInfo(const GfQuestTaskInfo& InTaskInfo, uint32& OutSize, uint32& OutIndex, uint32& OutMin, uint32& OutMax);
	static bool GetWeatherType(GfWeatherType& OutWeatherType, const GfQuestTaskInfo& InTaskInfo);
	static bool GetTimeRange(GfTimeRange& OutTimeRange, const GfQuestTaskInfo& InTaskInfo);
	static bool GetRequiredCharacters(mm::InlineVector<uint16, 3>& OutCharIds, const GfQuestTaskInfo& InTaskInfo);
	static bool IsExistActivateEnemy(const GfQuestTaskInfo& InTaskInfo);
};

MM_NAMESPACE_END()
