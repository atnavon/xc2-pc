#pragma once

#include "gf.h"

#include "GfQuestCommon.h"
#include "GfSingleton.h"

#include "mm/InlineList.h"
#include "mm/InlineQueue.h"
#include "mm/InlineVector.h"

MM_NAMESPACE(gf)

enum GfQuestEventParamsType : uint8
{
	GfQuestEventParamsType_OrderQuest,
	GfQuestEventParamsType_CompleteQuest,
	GfQuestEventParamsType_CompleteChildQuest,
	GfQuestEventParamsType_ChangeCurrentQuest,
	GfQuestEventParamsType_ChangeQuestState,
	GfQuestEventParamsType_ChangeTaskState,
};

struct GfQuestEventParams
{
	GfQuestEventParamsType Type = {};
};

struct GfCompleteQuestInfo
{
	GfQuestHandle QuestHandle;
	GfQuestState State;
};

class GfQuestManager : public GfSingleton<GfQuestManager>
{
public:
	static void Update(const fw::UpdateInfo& InUpdateInfo);
	static void Event_ItemAdd(uint32 InItemId, int32 InCount);
	static void Event_MercenariesMissionState(uint32 InMissionId, GfMercenariesMissionState InState, GfMercenariesMissionState InPrevState);
	static void Event_PlayEvent(GfEventType InType, uint32 InEventId);
	static void Event_MapJump(GfEventType InType, const GfMapJumpEventParams& InParams);
	static void Event_BattleEnd();
	static void Event_WeatherChange(GfWeatherType InWeatherType, GfWeatherType InPrevWeatherType);
	static void Event_TimeRangeChange(GfTimeRange InTimeRange);
	static void SetupGame();
	static void UpdateOrderQuest();
	static void UpdateCurrentTaskCondition();
	static void UpdateAchievementTask();
	static void UpdateParallelTask();
	static void UpdateSortQuestTask();
	static void UpdateQuestTask(GfQuestHandle InQuestHandle);
	static void UpdateQuestState(GfQuestHandle InQuestHandle);
	static void CancelCondition(GfQuestHandle InQuestHandle);
	static void ResetQuest(GfQuestHandle InQuestHandle);
	static void AddEventListener(IGfQuestEvent* InEventListener);
	static void RemoveEventListener(IGfQuestEvent* InEventListener);
	static void FlushEvent(GfQuestEventParams* InEventParams);
	static void DestroyEvents();
	static void SetupAchievementTaskCheck();
	static void SetupParallelTaskCheck();
	static void CheckTask(GfQuestHandle InQuestHandle);
	static void CheckTaskAll();
	static void CheckTaskAllParallel();
	static void CheckQuestComplete(GfQuestHandle InQuestHandle, GfQuestState InState);
	static void RequestRefreshQuestTaskState();
	static void RequestOrderQuestForce();
	static void RequestOrderAchievementQuestForce();
	static void ResetBattleTaskForBattleEnd();
	static void ResetBattleTaskForPlayerDead();
	static void RefreshQuestTaskState();
	static void RefreshOrderQuestList();
	static void RegisterLinkQuests(GfQuestHandle InQuestHandle);
	static bool OpenOrder(GfQuestHandle InQuestHandle, bool bImmediate);
	static void AcceptOrder(GfQuestHandle InQuestHandle);
	static void OrderQuest(GfQuestHandle InQuestHandle);
	static void AddEntryQuest(GfQuestHandle InQuestHandle);
	static void AddCompleteQuest(GfQuestHandle InQuestHandle);
	static void RemoveOrder(GfQuestHandle InQuestHandle);
	static void SetCompleteQuest(GfQuestHandle InQuestHandle, GfQuestHandle InCompleteQuestHandle, GfQuestState InCompleteState);
	static void SetCurrentQuest(GfQuestHandle InQuestHandle);
	static void SetCurrentQuestScenario(GfQuestHandle InQuestHandle);
	static void SetCurrentQuestSelect(GfQuestHandle InQuestHandle);
	static GfQuestHandle GetCurrentQuest(GfQuestCategory InCategory = GfQuestCategory_None);
	static GfQuestHandle GetProgressCurrentQuest(GfQuestCategory InCategory = GfQuestCategory_None);
	static GfQuestHandle GetLastOrderQuest();
	static GfQuestHandle GetLastCompleteQuest();
	static GfQuestHandle GetOrderQuestByPurposeId(uint16 InPurposeId);
	static GfQuestHandle GetOrderQuest(uint32 InIndex);
	static GfQuestHandle GetOrderAchievementQuest(uint32 InIndex);
	static GfQuestHandle GetOrderAllQuest(uint32 InIndex);
	static GfQuestHandle GetReduceHpQuest(uint32 InIndex);
	static uint32 GetOrderQuestCount();
	static uint32 GetOrderAchievementQuestCount();
	static uint32 GetOrderAllQuestCount();
	static uint32 GetReduceHpQuestCount();
	static void GetLinkQuest(mm::InlineVector<GfQuestHandle, 16>& OutLinkQuestHandles, GfQuestHandle InQuestHandle);
	static bool GetReward(GfQuestReward& OutReward, GfQuestHandle InQuestHandle, bool bInNoPrecious);
	static void EventOrderQuest(GfQuestHandle InQuestHandle);
	static void EventCompleteQuest(GfQuestHandle InQuestHandle, GfQuestState InState);
	static void EventCompleteChildQuest(GfQuestHandle InQuestHandle);
	static void EventChangeCurrentQuest(GfQuestHandle InPrevQuestHandle, GfQuestHandle InNewQuestHandle);
	static void EventChangeQuestState(GfQuestHandle InQuestHandle, GfQuestState InPrevState, GfQuestState InNewState);
	static void EventChangeTaskState(const GfQuestTaskInfo& InTaskInfo);

	GfQuestManager();
	virtual ~GfQuestManager() override;

private:
	GfQuestHandle LastOrderQuestHandle;
	bool bRefreshQuestTaskState = false;
	bool bOrderQuestForce = false;
	bool bOrderAchievementQuestForce = false;
	mm::InlineQueue<IGfQuestEvent*, 16> EventListeners;
	mm::InlineQueue<GfQuestHandle, 128> CompleteQuests;
	mm::InlineQueue<GfCompleteQuestInfo, 128> PendingCompleteQuest;
	mm::InlineQueue<GfQuestHandle, 128> PendingRemoveOrderQuests;
	mm::InlineQueue<GfQuestHandle, 8000> OrderQuests;
	mm::InlineQueue<GfQuestHandle, 15000> OrderAchievementQuests;
	mm::InlineQueue<GfQuestHandle, 1024> ParallelCheckQuests;
	mm::InlineQueue<GfQuestHandle, 15000> AchievementCheckQuests;
	mm::InlineQueue<GfQuestHandle, 1024> ReduceHpQuests;
	mm::InlineList<GfQuestEventParams*, 256> PendingEventParams;
	mm::InlineVector<mm::InlineVector<GfQuestHandle, 16>, 64> LinkQuestsTable;
};

MM_NAMESPACE_END()
