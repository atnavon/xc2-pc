#include "GfQuestManager.h"

#include "GfBdat_FLD_QuestCollect.h"
#include "GfDataBlade.h"
#include "GfDataQuest.h"
#include "GfGameBladeKizunaRing.h"
#include "GfGameCondition.h"
#include "GfGameMercenaries.h"
#include "GfGameUtil.h"
#include "GfItemUtil.h"
#include "GfManager.h"
#include "GfPlayComWaitEvent.h"
#include "GfPlayFactory.h"
#include "GfQuestEvent.h"
#include "GfQuestListAcc.h"
#include "GfQuestTarget.h"
#include "GfQuestTaskUtil.h"
#include "GfQuestUtil.h"
#include "GfSaveData.h"
#include "GfSmallComAchievement.h"
#include "GfSmallComBattleTaskReset.h"
#include "GfSmallComRefreshCompass.h"
#include "IGfEvent.h"
#include "IGfQuestEvent.h"

struct GfQuestEventParamsChangeTaskState : GfQuestEventParams
{
	GfQuestTaskInfo TaskInfo;

	GfQuestEventParamsChangeTaskState()
	{
		Type = GfQuestEventParamsType_ChangeTaskState;
	}
};

struct GfQuestEventParamsCompleteQuest : GfQuestEventParams
{
	GfQuestHandle QuestHandle;
	GfQuestState State;

	GfQuestEventParamsCompleteQuest()
	{
		Type = GfQuestEventParamsType_CompleteQuest;
	}
};

struct GfQuestEventParamsChangeCurrentQuest : GfQuestEventParams
{
	GfQuestHandle PrevQuestHandle;
	GfQuestHandle NewQuestHandle;

	GfQuestEventParamsChangeCurrentQuest()
	{
		Type = GfQuestEventParamsType_ChangeCurrentQuest;
	}
};

struct GfQuestEventParamsOrderQuest : GfQuestEventParams
{
	GfQuestHandle QuestHandle;

	GfQuestEventParamsOrderQuest()
	{
		Type = GfQuestEventParamsType_OrderQuest;
	}
};

struct GfQuestEventParamsCompleteChildQuest : GfQuestEventParams
{
	GfQuestHandle QuestHandle;

	GfQuestEventParamsCompleteChildQuest()
	{
		Type = GfQuestEventParamsType_CompleteChildQuest;
	}
};

struct GfQuestEventParamsChangeQuestState : GfQuestEventParams
{
	GfQuestHandle QuestHandle;
	GfQuestState PrevState;
	GfQuestState NewState;

	GfQuestEventParamsChangeQuestState()
	{
		Type = GfQuestEventParamsType_ChangeQuestState;
	}
};

void GfQuestManager::Update(const fw::UpdateInfo& InUpdateInfo)
{
	UpdateOrderQuest();
	UpdateCurrentTaskCondition();

	GfQuestTarget::Update();
}

void GfQuestManager::Event_ItemAdd(uint32 InItemId, int32 InCount)
{
	uint32 Count = mm::Math::Abs(InCount);

	for (uint32 i = 0; i < Count; ++i)
	{
		GfQuestTaskUtil::UpdateGetItemTask(InItemId, InCount > 0);
	}

	CheckTaskAll();
}

void GfQuestManager::Event_MercenariesMissionState(uint32 InMissionId, GfMercenariesMissionState InState, GfMercenariesMissionState InPrevState)
{
	CheckTaskAll();
}

void GfQuestManager::Event_PlayEvent(GfEventType InType, uint32 InEventId)
{
	if (InType == GfEventType_EventPlayStart)
	{
		GfQuestTaskUtil::CompleteEventTask(InEventId);
	}
}

void GfQuestManager::Event_MapJump(GfEventType InType, const GfMapJumpEventParams& InParams)
{
	if (InType == GfEventType_MapJumpFadeIn)
	{
		This->bOrderAchievementQuestForce = true;
		This->bOrderQuestForce = true;

		SetupParallelTaskCheck();
		RefreshQuestTaskState();
	}

	GfQuestTarget::Event_MapJump(InType, InParams);
}

void GfQuestManager::Event_BattleEnd()
{
	GfSmallComBattleTaskReset::Create();
}

void GfQuestManager::Event_WeatherChange(GfWeatherType InWeatherType, GfWeatherType InPrevWeatherType)
{
	CheckTaskAll();
}

void GfQuestManager::Event_TimeRangeChange(GfTimeRange InTimeRange)
{
	CheckTaskAll();
}

void GfQuestManager::SetupGame()
{
	This->OrderQuests.Clear();
	This->OrderAchievementQuests.Clear();
	This->CompleteQuests.Clear();
	This->AchievementCheckQuests.Clear();
	This->ParallelCheckQuests.Clear();
	This->ReduceHpQuests.Clear();
	This->LinkQuestsTable.Clear();

	RefreshOrderQuestList();
	DestroyEvents();

	This->LastOrderQuestHandle = GfQuestHandle();
}

void GfQuestManager::UpdateOrderQuest()
{
	UpdateAchievementTask();
	UpdateParallelTask();

	if (not This->PendingEventParams.IsEmpty() or not This->PendingCompleteQuest.IsEmpty() or not This->PendingRemoveOrderQuests.IsEmpty())
	{
		UpdateSortQuestTask();
		SetupAchievementTaskCheck();
		GfGameMercenaries::UpdateMissionAutoStart();
	}

	for (GfQuestHandle QuestHandle : This->OrderQuests)
	{
		if (GfQuestUtil::GetState(QuestHandle) == GfQuestState_Order)
		{
			CancelCondition(GfQuestUtil::GetParent(QuestHandle));
		}
	}

	for (GfQuestHandle QuestHandle : This->OrderAchievementQuests)
	{
		if (GfQuestUtil::GetState(QuestHandle) == GfQuestState_Order)
		{
			CancelCondition(GfQuestUtil::GetParent(QuestHandle));
		}
	}

	for (const GfCompleteQuestInfo& CompleteInfo : This->PendingCompleteQuest)
	{
		CheckQuestComplete(CompleteInfo.QuestHandle, CompleteInfo.State);
	}

	for (GfQuestHandle QuestHandle : This->PendingRemoveOrderQuests)
	{
		RemoveOrder(QuestHandle);
	}

	for (GfQuestEventParams* EventParams : This->PendingEventParams)
	{
		FlushEvent(EventParams);
	}

	if (This->bRefreshQuestTaskState)
	{
		This->bRefreshQuestTaskState = false;

		RefreshQuestTaskState();
	}

	This->PendingRemoveOrderQuests.Clear();
	This->PendingCompleteQuest.Clear();

	DestroyEvents();
}

void GfQuestManager::UpdateCurrentTaskCondition()
{
	static GfQuestHandle LastCheckQuestHandle;
	static uint32 LastCheckConditionBitmap = 0;

	GfQuestHandle CurrentQuestHandle = GetProgressCurrentQuest();
	uint32 CurrentConditionBitmap = 0;

	if (CurrentQuestHandle)
	{
		uint16 PurposeId = GfDataQuest::GetPurposeId(CurrentQuestHandle);

		for (uint32 i = 0; i < GF_QUEST_TASK_MAX; ++i)
		{
			if (uint32 ConditionId = GfQuestListAcc::GetTaskConditionId(PurposeId, i))
			{
				if (GfGameCondition::IsCondition(ConditionId))
				{
					mm::Bit::Set(CurrentConditionBitmap, i);
				}
			}
		}
	}

	if (CurrentQuestHandle == LastCheckQuestHandle and CurrentConditionBitmap == LastCheckConditionBitmap)
	{
		return;
	}

	uint32 TaskIndex = 0;

	for (uint32 i = 0; i < GF_QUEST_TASK_MAX; ++i)
	{
		if (mm::Bit::Test(CurrentConditionBitmap, i) != mm::Bit::Test(LastCheckConditionBitmap, i))
		{
			TaskIndex = i;

			break;
		}
	}

	EventChangeTaskState(GfQuestTaskUtil::GetInfo(CurrentQuestHandle, TaskIndex));

	LastCheckQuestHandle = CurrentQuestHandle;
	LastCheckConditionBitmap = CurrentConditionBitmap;
}

void GfQuestManager::UpdateAchievementTask()
{
	if (This->AchievementCheckQuests.IsEmpty())
	{
		SetupAchievementTaskCheck();
	}

	for (uint32 i = 0; i < 8 or This->bOrderAchievementQuestForce; ++i)
	{
		if (This->AchievementCheckQuests.IsEmpty())
		{
			break;
		}

		GfQuestHandle QuestHandle = This->AchievementCheckQuests.PopFront();

		if (GfBladeAchievementQuestData* AchievementQuestData = GfDataQuest::GetAchievementQuestData(QuestHandle))
		{
			if (GfGameBladeKizunaRing::IsCompleteLevel(*AchievementQuestData))
			{
				GfQuestState State = GfQuestTaskUtil::UpdateTask(QuestHandle);

				if (State >= GfQuestState_CompleteA)
				{
					if (not This->PendingCompleteQuest.ContainsWhere([QuestHandle, State](const GfCompleteQuestInfo& IterCompleteInfo)
					{
						return IterCompleteInfo.QuestHandle == QuestHandle and IterCompleteInfo.State == State;
					}))
					{
						GfCompleteQuestInfo& CompleteInfo = This->PendingCompleteQuest.PushBack();

						CompleteInfo.QuestHandle = QuestHandle;
						CompleteInfo.State = State;
					}
				}
			}

			if (AchievementQuestData->BladeId == GfBladeId_Yuuou and not GfDataBlade::IsActivateUnuse(GfBladeId_Yuuou))
			{
				GfQuestTaskInfo TaskInfo = GfQuestTaskUtil::GetInfo(GfDataQuest::GetNextQuestA(QuestHandle), 0);

				if (TaskInfo.TaskType == GfQuestTaskType_Collect
					and FLD_QuestCollect_Category(TaskInfo.TaskId) == GfItemCategory_PreciousOwnerBonus
					and not GfQuestTaskUtil::IsCompleteFlag(TaskInfo))
				{
					bool bAnyMissing = false;

					for (uint32 j = GfPreciousItemId_Deeds_First; j <= GfPreciousItemId_Deeds_Last; ++j)
					{
						if (GfItemUtil::GetBoxItemCount(j) == 0)
						{
							bAnyMissing = true;

							break;
						}
					}

					if (not bAnyMissing)
					{
						GfQuestTaskUtil::CompleteTask(TaskInfo);
					}
				}
			}
		}
	}

	This->bOrderAchievementQuestForce = false;
}

void GfQuestManager::UpdateParallelTask()
{
	if (This->ParallelCheckQuests.IsEmpty())
	{
		SetupParallelTaskCheck();
	}

	for (uint32 i = 0; i < 8 or This->bOrderQuestForce; ++i)
	{
		if (This->ParallelCheckQuests.IsEmpty())
		{
			break;
		}

		GfQuestHandle QuestHandle = This->ParallelCheckQuests.PopFront();

		UpdateQuestTask(QuestHandle);
	}

	This->bOrderQuestForce = false;
}

void GfQuestManager::UpdateSortQuestTask()
{
	for (GfQuestHandle QuestHandle : This->OrderQuests)
	{
		if (GfQuestListAcc::GetCategory(QuestHandle) == GfQuestCategory_Side)
		{
			UpdateQuestTask(QuestHandle);
		}
	}

	for (const GfCompleteQuestInfo& CompleteInfo : This->PendingCompleteQuest)
	{
		CheckQuestComplete(CompleteInfo.QuestHandle, CompleteInfo.State);
	}

	This->PendingCompleteQuest.Clear();

	for (GfQuestHandle QuestHandle : This->OrderQuests)
	{
		if (GfQuestListAcc::GetCategory(QuestHandle) != GfQuestCategory_Side)
		{
			UpdateQuestTask(QuestHandle);
		}
	}

	for (const GfCompleteQuestInfo& CompleteInfo : This->PendingCompleteQuest)
	{
		CheckQuestComplete(CompleteInfo.QuestHandle, CompleteInfo.State);
	}

	This->PendingCompleteQuest.Clear();
}

void GfQuestManager::UpdateQuestTask(GfQuestHandle InQuestHandle)
{
	if (not GfQuestUtil::IsComplete(InQuestHandle))
	{
		GfQuestState State = GfQuestTaskUtil::UpdateTask(InQuestHandle);

		if (State >= GfQuestState_CompleteA)
		{
			if (not This->PendingCompleteQuest.ContainsWhere([InQuestHandle, State](const GfCompleteQuestInfo& IterCompleteInfo)
			{
				return IterCompleteInfo.QuestHandle == InQuestHandle and IterCompleteInfo.State == State;
			}))
			{
				GfCompleteQuestInfo& CompleteInfo = This->PendingCompleteQuest.PushBack();

				CompleteInfo.QuestHandle = InQuestHandle;
				CompleteInfo.State = State;
			}
		}
	}
}

void GfQuestManager::UpdateQuestState(GfQuestHandle InQuestHandle)
{
	if (GfQuestUtil::GetState(InQuestHandle) == GfQuestState_Order)
	{
		CancelCondition(GfQuestUtil::GetParent(InQuestHandle));
	}
}

void GfQuestManager::CancelCondition(GfQuestHandle InQuestHandle)
{
	uint32 ConditionId = GfQuestListAcc::GetCancelCondition(InQuestHandle);

	if (ConditionId and not GfGameCondition::IsCondition(ConditionId))
	{
		GfQuestHandle NextQuestHandle = GfDataQuest::GetNextQuestA(InQuestHandle);

		while (NextQuestHandle)
		{
			if (not GfQuestUtil::IsNotOrder(NextQuestHandle))
			{
				ResetQuest(NextQuestHandle);
			}

			if (not GfQuestUtil::IsNotOrder(GfDataQuest::GetNextQuestA(NextQuestHandle)))
			{
				NextQuestHandle = GfDataQuest::GetNextQuestA(NextQuestHandle);
			}
			else
			{
				NextQuestHandle = GfDataQuest::GetNextQuestB(NextQuestHandle);
			}
		}

		ResetQuest(InQuestHandle);

		GfQuestUtil::RemoveOrderParentQuest(InQuestHandle);

		This->bRefreshQuestTaskState = true;
	}
}

void GfQuestManager::ResetQuest(GfQuestHandle InQuestHandle)
{
	if (GfQuestUtil::IsParent(InQuestHandle))
	{
		if (InQuestHandle == GfDataQuest::GetSelectQuest())
		{
			SetCurrentQuestSelect(InQuestHandle);
		}

		GfQuestUtil::RemoveOrderParentQuest(InQuestHandle);

		RequestRefreshQuestTaskState();
	}
	else
	{
		if (This->OrderQuests.Remove(InQuestHandle))
		{
			This->ParallelCheckQuests.Remove(InQuestHandle);
			This->ReduceHpQuests.Remove(InQuestHandle);
		}

		if (This->OrderAchievementQuests.Remove(InQuestHandle))
		{
			This->AchievementCheckQuests.Remove(InQuestHandle);
		}
	}

	GfQuestHandle ChildQuestHandle = GfQuestUtil::GetChild(InQuestHandle);

	GfQuestTaskUtil::ClearTask(InQuestHandle);
	GfQuestUtil::SetState(InQuestHandle, GfQuestState_NotOrder);

	if (ChildQuestHandle)
	{
		ResetQuest(ChildQuestHandle);
	}
}

void GfQuestManager::AddEventListener(IGfQuestEvent* InEventListener)
{
	This->EventListeners.PushBack(InEventListener);
}

void GfQuestManager::RemoveEventListener(IGfQuestEvent* InEventListener)
{
	This->EventListeners.Remove(InEventListener);
}

void GfQuestManager::FlushEvent(GfQuestEventParams* InEventParams)
{
	switch (InEventParams->Type)
	{
		case GfQuestEventParamsType_OrderQuest:
		{
			const GfQuestEventParamsOrderQuest* Params = mm::BaseCast<GfQuestEventParamsOrderQuest>(InEventParams);

			for (IGfQuestEvent* EventListener : This->EventListeners)
			{
				EventListener->IGfQuestEvent_OrderQuest(Params->QuestHandle);
			}

			break;
		}
		case GfQuestEventParamsType_CompleteQuest:
		{
			const GfQuestEventParamsCompleteQuest* Params = mm::BaseCast<GfQuestEventParamsCompleteQuest>(InEventParams);

			for (IGfQuestEvent* EventListener : This->EventListeners)
			{
				EventListener->IGfQuestEvent_CompleteQuest(Params->QuestHandle, Params->State);
			}

			break;
		}
		case GfQuestEventParamsType_CompleteChildQuest:
		{
			const GfQuestEventParamsCompleteChildQuest* Params = mm::BaseCast<GfQuestEventParamsCompleteChildQuest>(InEventParams);

			for (IGfQuestEvent* EventListener : This->EventListeners)
			{
				EventListener->IGfQuestEvent_CompleteChildQuest(Params->QuestHandle);
			}

			break;
		}
		case GfQuestEventParamsType_ChangeCurrentQuest:
		{
			const GfQuestEventParamsChangeCurrentQuest* Params = mm::BaseCast<GfQuestEventParamsChangeCurrentQuest>(InEventParams);

			for (IGfQuestEvent* EventListener : This->EventListeners)
			{
				EventListener->IGfQuestEvent_ChangeCurrentQuest(Params->PrevQuestHandle, Params->NewQuestHandle);
			}

			break;
		}
		case GfQuestEventParamsType_ChangeQuestState:
		{
			const GfQuestEventParamsChangeQuestState* Params = mm::BaseCast<GfQuestEventParamsChangeQuestState>(InEventParams);

			for (IGfQuestEvent* EventListener : This->EventListeners)
			{
				EventListener->IGfQuestEvent_ChangeQuestState(Params->QuestHandle, Params->PrevState, Params->NewState);
			}

			break;
		}
		case GfQuestEventParamsType_ChangeTaskState:
		{
			const GfQuestEventParamsChangeTaskState* Params = mm::BaseCast<GfQuestEventParamsChangeTaskState>(InEventParams);

			for (IGfQuestEvent* EventListener : This->EventListeners)
			{
				EventListener->IGfQuestEvent_ChangeTaskState(Params->TaskInfo);
			}

			break;
		}
	}
}

void GfQuestManager::DestroyEvents()
{
	for (GfQuestEventParams* EventParams : This->PendingEventParams)
	{
		mm::Delete(GfMem_Program, EventParams);
	}

	This->PendingEventParams.Clear();
}

void GfQuestManager::SetupAchievementTaskCheck()
{
	for (GfQuestHandle QuestHandle : This->OrderAchievementQuests)
	{
		if (not This->AchievementCheckQuests.Contains(QuestHandle))
		{
			This->AchievementCheckQuests.PushBack(QuestHandle);
		}
	}
}

void GfQuestManager::SetupParallelTaskCheck()
{
	for (GfQuestHandle QuestHandle : This->OrderQuests)
	{
		if (not This->ParallelCheckQuests.Contains(QuestHandle))
		{
			This->ParallelCheckQuests.PushBack(QuestHandle);
		}
	}
}

void GfQuestManager::CheckTask(GfQuestHandle InQuestHandle)
{
	GfQuestTaskUtil::UpdateTask(InQuestHandle);
}

void GfQuestManager::CheckTaskAll()
{
	if (GfQuestHandle SelectQuestHandle = GfDataQuest::GetSelectQuest())
	{
		CheckTask(SelectQuestHandle);
	}

	if (GfQuestHandle ScenarioQuestHandle = GfDataQuest::GetScenarioQuest())
	{
		CheckTask(ScenarioQuestHandle);
	}

	CheckTaskAllParallel();
	SetupAchievementTaskCheck();
	GfGameMercenaries::UpdateMissionAutoStart();
}

void GfQuestManager::CheckTaskAllParallel()
{
	SetupParallelTaskCheck();

	GfSmallComRefreshCompass::Create();
}

void GfQuestManager::CheckQuestComplete(GfQuestHandle InQuestHandle, GfQuestState InState)
{
	GfQuestHandle ParentQuestHandle = GfQuestUtil::GetParent(InQuestHandle);

	GfQuestUtil::SetState(InQuestHandle, InState);
	GfQuestUtil::RewardCompleteItem(InQuestHandle);

	This->PendingRemoveOrderQuests.PushBack(InQuestHandle);

	EventCompleteChildQuest(InQuestHandle);

	GfQuestHandle NextQuestHandle;
	uint32 EventId;

	if (InState == GfQuestState_CompleteB)
	{
		NextQuestHandle = GfDataQuest::GetNextQuestB(InQuestHandle);
		EventId = GfDataQuest::GetCallEventB(InQuestHandle);
	}
	else
	{
		NextQuestHandle = GfDataQuest::GetNextQuestA(InQuestHandle);
		EventId = GfDataQuest::GetCallEventA(InQuestHandle);
	}

	if (NextQuestHandle)
	{
		AcceptOrder(NextQuestHandle);
	}

	if (not GfManager::IsExecModeTheater() and EventId)
	{
		if (not GfPlayComWaitEvent::IsActive() and GfQuestTaskUtil::HasBattleTask(InQuestHandle))
		{
			GfPlayFactory::CreateEventWait(3.0f);
		}

		GfPlayFactory::CreateOneEvent(EventId);
	}

	if (not NextQuestHandle)
	{
		if (GfDataQuest::IsDispUI(ParentQuestHandle))
		{
			GfPlayFactory::CreateQuestComplete(ParentQuestHandle, InQuestHandle, InState);
		}
		else
		{
			SetCompleteQuest(ParentQuestHandle, InQuestHandle, InState);
		}

		if (GfQuestUtil::IsScenario(ParentQuestHandle) and ParentQuestHandle == GetCurrentQuest())
		{
			SetCurrentQuestScenario(GfQuestHandle());
		}
	}
}

void GfQuestManager::RequestRefreshQuestTaskState()
{
	This->bRefreshQuestTaskState = true;
}

void GfQuestManager::RequestOrderQuestForce()
{
	This->bOrderQuestForce = true;

	SetupParallelTaskCheck();
}

void GfQuestManager::RequestOrderAchievementQuestForce()
{
	This->bOrderAchievementQuestForce = true;
}

void GfQuestManager::ResetBattleTaskForBattleEnd()
{
	mm::InlineVector<uint16, 128> EnemyIds;

	for (GfQuestHandle QuestHandle : This->OrderQuests)
	{
		GfQuestTaskUtil::ResetBattleTaskForBattleEnd(EnemyIds, QuestHandle);
	}

	for (uint16 EnemyId : EnemyIds)
	{
		GfGameUtil::ClearEnemyRepopCounter(EnemyId);
	}
}

void GfQuestManager::ResetBattleTaskForPlayerDead()
{
	for (GfQuestHandle QuestHandle : This->OrderQuests)
	{
		GfQuestTaskUtil::ResetBattleTaskForPlayerDead(QuestHandle);
	}

	for (GfQuestHandle QuestHandle : This->OrderAchievementQuests)
	{
		GfQuestTaskUtil::ResetBattleTaskForPlayerDead(QuestHandle);
	}
}

void GfQuestManager::RefreshQuestTaskState()
{
	if (GfQuestHandle CurrentQuestHandle = GetProgressCurrentQuest())
	{
		for (IGfQuestEvent* EventListener : This->EventListeners)
		{
			EventListener->IGfQuestEvent_RefreshTaskState(CurrentQuestHandle);
		}
	}
}

void GfQuestManager::RefreshOrderQuestList()
{
	This->OrderQuests.Clear();
	This->OrderAchievementQuests.Clear();
	This->AchievementCheckQuests.Clear();
	This->ParallelCheckQuests.Clear();
	This->ReduceHpQuests.Clear();
	This->LinkQuestsTable.Clear();

	GfQuestHandle QuestHandle;
	GfQuestListIter QuestIter;

	GfQuestListAcc::IterQuestStart(QuestIter, GfQuestCategory_None);

	while (GfQuestListAcc::IterQuestNext(QuestIter, QuestHandle))
	{
		if (GfQuestListAcc::IsAutoStart(QuestHandle))
		{
			if (GfQuestUtil::IsParent(QuestHandle) and not GfQuestUtil::IsOrder(QuestHandle) and not GfQuestUtil::IsComplete(QuestHandle))
			{
				OrderQuest(QuestHandle);
			}
		}
	}

	GfQuestListAcc::IterQuestStart(QuestIter, GfQuestCategory_None);

	while (GfQuestListAcc::IterQuestNext(QuestIter, QuestHandle))
	{
		RegisterLinkQuests(QuestHandle);

		GfQuestCategory QuestCategory = GfDataQuest::GetQuestCategory(QuestHandle);

		if (QuestCategory != GfQuestCategory_Mercenaries)
		{
			if (not GfQuestUtil::IsParent(QuestHandle) and GfQuestUtil::IsOrder(QuestHandle) and not GfQuestUtil::IsComplete(QuestHandle))
			{
				AddEntryQuest(QuestHandle);

				GfQuestTaskUtil::SetupOrderTaskForInitialize(QuestHandle);
			}
		}
	}

	GfGameBladeKizunaRing::RefreshOrderQuestList();
}

void GfQuestManager::RegisterLinkQuests(GfQuestHandle InQuestHandle)
{
	if (GfQuestUtil::IsAchievementQuest(InQuestHandle))
	{
		return;
	}

	GfQuestHandle LinkQuestHandle = GfQuestUtil::MakeHandle(GfQuestListAcc::GetLinkedQuestId(InQuestHandle));

	if (not LinkQuestHandle)
	{
		return;
	}

	uint32 Index = This->LinkQuestsTable.IndexOfWhere([LinkQuestHandle](const mm::InlineVector<GfQuestHandle, 16>& IterLinkedQuests)
	{
		return IterLinkedQuests[0] == LinkQuestHandle;
	});

	if (Index == NO_INDEX)
	{
		Index = This->LinkQuestsTable.GetSize();

		This->LinkQuestsTable.Add();
	}

	This->LinkQuestsTable[Index].Add(InQuestHandle);
}

bool GfQuestManager::OpenOrder(GfQuestHandle InQuestHandle, bool bImmediate)
{
	if (not GfQuestUtil::IsParent(InQuestHandle))
	{
		InQuestHandle = GfQuestUtil::GetParent(InQuestHandle);

		if (not InQuestHandle)
		{
			return false;
		}
	}

	if (GfQuestUtil::IsOrder(InQuestHandle))
	{
		return false;
	}

	if (GfQuestUtil::IsComplete(InQuestHandle))
	{
		return false;
	}

	GfQuestHandle NextQuestHandle = GfDataQuest::GetNextQuestA(InQuestHandle);

	if (not NextQuestHandle)
	{
		return false;
	}

	OrderQuest(InQuestHandle);

	if (GfQuestUtil::IsDispUI(InQuestHandle))
	{
		GfPlayFactory::CreateQuestOrder(InQuestHandle, bImmediate);
	}

	return true;
}

void GfQuestManager::AcceptOrder(GfQuestHandle InQuestHandle)
{
	if (GfQuestUtil::IsComplete(InQuestHandle))
	{
		GfQuestUtil::SetState(InQuestHandle, GfQuestState_NotOrder);
	}

	if (GfQuestUtil::IsParent(InQuestHandle))
	{
		GfQuestUtil::SetOrderTiming(InQuestHandle);
		GfQuestUtil::SetState(InQuestHandle, GfQuestState_Order);

		if (GfDataQuest::GetQuestCategory(InQuestHandle) == GfQuestCategory_Scenario)
		{
			SetCurrentQuestScenario(InQuestHandle);
		}
	}
	else
	{
		AddEntryQuest(InQuestHandle);

		GfQuestUtil::SetState(InQuestHandle, GfQuestState_Order);
		GfQuestTaskUtil::SetupOrderTask(InQuestHandle);
	}
}

void GfQuestManager::OrderQuest(GfQuestHandle InQuestHandle)
{
	AcceptOrder(InQuestHandle);

	if (GfQuestHandle NextQuestHandle = GfDataQuest::GetNextQuestA(InQuestHandle))
	{
		AcceptOrder(NextQuestHandle);
	}

	EventOrderQuest(InQuestHandle);
}

void GfQuestManager::AddEntryQuest(GfQuestHandle InQuestHandle)
{
	auto InsertFunc = [InQuestHandle](GfQuestHandle IterQuestHandle)
	{
		GfQuestCategory QuestCategory = GfDataQuest::GetQuestCategory(InQuestHandle);
		GfQuestCategory IterQuestCategory = GfDataQuest::GetQuestCategory(IterQuestHandle);

		if (QuestCategory < IterQuestCategory)
		{
			return true;
		}

		if (QuestCategory == GfQuestCategory_Achievement)
		{
			if (GfQuestUtil::IsAchievementQuest(InQuestHandle) and not GfQuestUtil::IsAchievementQuest(IterQuestHandle))
			{
				return true;
			}
			else if (not GfQuestUtil::IsAchievementQuest(InQuestHandle) and GfQuestUtil::IsAchievementQuest(IterQuestHandle))
			{
				return false;
			}

			const GfBladeAchievementQuestData* AchievementQuestData = GfDataQuest::GetAchievementQuestData(InQuestHandle);
			const GfBladeAchievementQuestData* IterAchievementQuestData = GfDataQuest::GetAchievementQuestData(IterQuestHandle);

			if (AchievementQuestData and IterAchievementQuestData)
			{
				if (AchievementQuestData->Line == GfBladeAchievementLine_Key and IterAchievementQuestData->Line != GfBladeAchievementLine_Key)
				{
					return true;
				}

				return AchievementQuestData->Level < IterAchievementQuestData->Level;
			}
		}

		return InQuestHandle.Id < IterQuestHandle.Id;
	};

	if (GfQuestUtil::IsAchievementQuest(InQuestHandle))
	{
		This->OrderAchievementQuests.InsertWhere(InsertFunc, InQuestHandle);
	}
	else
	{
		if (not This->OrderQuests.Contains(InQuestHandle))
		{
			This->OrderQuests.InsertWhere(InsertFunc, InQuestHandle);
		}

		This->LastOrderQuestHandle = InQuestHandle;

		if (GfQuestTaskUtil::IsReduceHpQuest(InQuestHandle))
		{
			This->ReduceHpQuests.PushBack(InQuestHandle);
		}
	}
}

void GfQuestManager::AddCompleteQuest(GfQuestHandle InQuestHandle)
{
	if (This->CompleteQuests.IsFull())
	{
		This->CompleteQuests.PopFront();
	}

	This->CompleteQuests.PushBack(InQuestHandle);
}

void GfQuestManager::RemoveOrder(GfQuestHandle InQuestHandle)
{
	if (not InQuestHandle)
	{
		return;
	}

	if (not GfQuestUtil::IsAchievementQuest(InQuestHandle))
	{
		if (GfQuestUtil::IsOrder(InQuestHandle) or not GfQuestUtil::IsComplete(InQuestHandle))
		{
			return;
		}
	}

	if (GfQuestUtil::IsParent(InQuestHandle))
	{
		GfQuestHandle CurrentQuestHandle = GetCurrentQuest();

		GfQuestUtil::RemoveOrderParentQuest(InQuestHandle);

		if (GfDataQuest::GetQuestCategory(InQuestHandle) == GfQuestCategory_Scenario)
		{
			if (CurrentQuestHandle == GfDataQuest::GetScenarioQuest())
			{
				SetCurrentQuestScenario(GfQuestHandle());
			}
		}
		else if (InQuestHandle == CurrentQuestHandle)
		{
			if (GfDataQuest::GetScenarioQuest())
			{
				if (GfQuestHandle LastOrderQuestHandle = GfQuestUtil::GetLastOrderCategoryQuest(GfQuestCategory_Scenario))
				{
					SetCurrentQuest(LastOrderQuestHandle);
				}
			}
			else if (InQuestHandle == GfDataQuest::GetSelectQuest())
			{
				SetCurrentQuestSelect(GfQuestUtil::GetLastOrderInvalidCategoryQuest(GfQuestCategory_Scenario));
			}
		}

		CheckTask(GetProgressCurrentQuest());

		This->bRefreshQuestTaskState = true;
	}
	else
	{
		GfQuestTaskUtil::UnregisterTaskAchievement(InQuestHandle);

		if (GfQuestUtil::IsAchievementQuest(InQuestHandle))
		{
			This->OrderAchievementQuests.Remove(InQuestHandle);
			This->AchievementCheckQuests.Remove(InQuestHandle);
		}
		else
		{
			This->OrderQuests.Remove(InQuestHandle);
			This->ParallelCheckQuests.Remove(InQuestHandle);
			This->ReduceHpQuests.Remove(InQuestHandle);
		}
	}
}

void GfQuestManager::SetCompleteQuest(GfQuestHandle InQuestHandle, GfQuestHandle InCompleteQuestHandle, GfQuestState InCompleteState)
{
	if (InCompleteQuestHandle)
	{
		if (GfQuestHandle ParentQuestHandle = GfDataQuest::GetParentQuest(InCompleteQuestHandle))
		{
			GfQuestUtil::SetState(ParentQuestHandle, InCompleteState);

			EventCompleteQuest(ParentQuestHandle, InCompleteState);
		}

		This->PendingRemoveOrderQuests.PushBack(InQuestHandle);

		if (not GfQuestUtil::IsAchievementQuest(InQuestHandle) and GfDataQuest::GetQuestCategory(InQuestHandle) != GfQuestCategory_Scenario)
		{
			GfSmallComAchievement::CreateTotal(GfStatsId_QuestClear, 1);
		}
	}

	GfQuestUtil::RewardCompleteItem(InQuestHandle);

	RemoveOrder(InQuestHandle);

	if (not GfGameMercenaries::IsQuestMission(InQuestHandle))
	{
		GfQuestReward Reward;

		if (GetReward(Reward, InCompleteQuestHandle, false))
		{
			if (GfQuestUtil::IsAchievementQuest(InCompleteQuestHandle))
			{
				if (GfBladeAchievementQuestData* AchievementQuestData = GfDataQuest::GetAchievementQuestData(InCompleteQuestHandle))
				{
					Reward.BladeId = AchievementQuestData->BladeId;
				}
			}

			GfQuestUtil::ExecReward(Reward);
		}
	}
}

void GfQuestManager::SetCurrentQuest(GfQuestHandle InQuestHandle)
{
	InQuestHandle = GfQuestUtil::GetParent(InQuestHandle);

	if (GfQuestUtil::IsOrder(InQuestHandle))
	{
		if (GfDataQuest::GetQuestCategory(InQuestHandle) == GfQuestCategory_Scenario)
		{
			SetCurrentQuestScenario(InQuestHandle);
		}
		else
		{
			SetCurrentQuestSelect(InQuestHandle);
		}
	}
}

void GfQuestManager::SetCurrentQuestScenario(GfQuestHandle InQuestHandle)
{
	GfQuestHandle PrevQuestHandle = GetCurrentQuest();

	GfDataQuest::SetScenarioQuest(InQuestHandle);
	GfDataQuest::SetSelectQuest(GfQuestHandle());

	if (InQuestHandle)
	{
		GfQuestUtil::AddOrderParentQuest(InQuestHandle);
	}

	GfQuestManager::EventChangeCurrentQuest(PrevQuestHandle, InQuestHandle);
}

void GfQuestManager::SetCurrentQuestSelect(GfQuestHandle InQuestHandle)
{
	GfQuestHandle PrevQuestHandle = GetCurrentQuest();

	GfDataQuest::SetSelectQuest(InQuestHandle);

	if (not InQuestHandle)
	{
		GfQuestHandle LastOrderParentQuest = GfQuestUtil::GetLastOrderParentQuest();

		if (LastOrderParentQuest
			and GfDataQuest::GetQuestCategory(LastOrderParentQuest) != GfQuestCategory_Scenario
			and LastOrderParentQuest != PrevQuestHandle)
		{
			GfDataQuest::SetSelectQuest(LastOrderParentQuest);
			GfQuestManager::EventChangeCurrentQuest(PrevQuestHandle, LastOrderParentQuest);
		}
	}
	else
	{
		if (GfDataQuest::IsDispUI(InQuestHandle))
		{
			GfQuestUtil::AddOrderParentQuest(InQuestHandle);
			GfQuestManager::EventChangeCurrentQuest(PrevQuestHandle, InQuestHandle);
		}
	}
}

GfQuestHandle GfQuestManager::GetCurrentQuest(GfQuestCategory InCategory)
{
	if (InCategory == GfQuestCategory_None)
	{
		if (GfQuestHandle SelectQuestHandle = GfDataQuest::GetSelectQuest())
		{
			return SelectQuestHandle;
		}

		if (GfQuestHandle ScenariQuestHandle = GfDataQuest::GetScenarioQuest())
		{
			return ScenariQuestHandle;
		}
	}
	else if (InCategory == GfQuestCategory_Scenario)
	{
		if (GfQuestHandle ScenarioQuestHandle = GfDataQuest::GetScenarioQuest())
		{
			return ScenarioQuestHandle;
		}
	}
	else
	{
		if (GfQuestHandle SelectQuestHandle = GfDataQuest::GetSelectQuest())
		{
			if (GfDataQuest::GetQuestCategory(SelectQuestHandle) == InCategory)
			{
				return SelectQuestHandle;
			}
		}
	}

	return GfQuestHandle();
}

GfQuestHandle GfQuestManager::GetProgressCurrentQuest(GfQuestCategory InCategory)
{
	GfQuestHandle ProgressQuestHandle = GfQuestUtil::GetProgressQuest(GetCurrentQuest(InCategory));

	if (not ProgressQuestHandle)
	{
		return GfQuestHandle();
	}

	return ProgressQuestHandle;
}

GfQuestHandle GfQuestManager::GetLastOrderQuest()
{
	return This->LastOrderQuestHandle;
}

GfQuestHandle GfQuestManager::GetLastCompleteQuest()
{
	GfQuestHandle QuestHandle;

	This->CompleteQuests.TryPeekBack(QuestHandle);

	return QuestHandle;
}

GfQuestHandle GfQuestManager::GetOrderQuestByPurposeId(uint16 InPurposeId)
{
	for (GfQuestHandle QuestHandle : This->OrderQuests)
	{
		if (GfQuestListAcc::GetPurposeId(QuestHandle) == InPurposeId)
		{
			return QuestHandle;
		}
	}
	for (GfQuestHandle QuestHandle : This->OrderAchievementQuests)
	{
		if (GfQuestListAcc::GetPurposeId(QuestHandle) == InPurposeId)
		{
			return QuestHandle;
		}
	}

	return GfQuestHandle();
}

GfQuestHandle GfQuestManager::GetOrderQuest(uint32 InIndex)
{
	if (InIndex < This->OrderQuests.GetSize())
	{
		return This->OrderQuests[InIndex];
	}

	return GfQuestHandle();
}

GfQuestHandle GfQuestManager::GetOrderAchievementQuest(uint32 InIndex)
{
	if (InIndex < This->OrderAchievementQuests.GetSize())
	{
		return This->OrderAchievementQuests[InIndex];
	}

	return GfQuestHandle();
}

GfQuestHandle GfQuestManager::GetOrderAllQuest(uint32 InIndex)
{
	if (InIndex < This->OrderQuests.GetSize())
	{
		return This->OrderQuests[InIndex];
	}

	InIndex -= This->OrderQuests.GetSize();

	if (InIndex < This->OrderAchievementQuests.GetSize())
	{
		return This->OrderAchievementQuests[InIndex];
	}

	return GfQuestHandle();
}

GfQuestHandle GfQuestManager::GetReduceHpQuest(uint32 InIndex)
{
	return This->ReduceHpQuests[InIndex];
}

uint32 GfQuestManager::GetOrderQuestCount()
{
	return This->OrderQuests.GetSize();
}

uint32 GfQuestManager::GetOrderAchievementQuestCount()
{
	return This->OrderAchievementQuests.GetSize();
}

uint32 GfQuestManager::GetOrderAllQuestCount()
{
	return This->OrderQuests.GetSize() + This->OrderAchievementQuests.GetSize();
}

uint32 GfQuestManager::GetReduceHpQuestCount()
{
	return This->ReduceHpQuests.GetSize();
}

void GfQuestManager::GetLinkQuest(mm::InlineVector<GfQuestHandle, 16>& OutLinkQuestHandles, GfQuestHandle InQuestHandle)
{
	if (not InQuestHandle)
	{
		return;
	}

	if (InQuestHandle == GetProgressCurrentQuest())
	{
		for (const mm::InlineVector<GfQuestHandle, 16>& LinkQuests : This->LinkQuestsTable)
		{
			if (LinkQuests[0] == InQuestHandle)
			{
				for (GfQuestHandle QuestHandle : LinkQuests)
				{
					OutLinkQuestHandles.Add(QuestHandle);
				}

				return;
			}
		}
	}

	OutLinkQuestHandles.Add(InQuestHandle);
}

bool GfQuestManager::GetReward(GfQuestReward& OutReward, GfQuestHandle InQuestHandle, bool bInNoPrecious)
{
	if (not InQuestHandle)
	{
		if (This->CompleteQuests.IsEmpty())
		{
			return false;
		}

		InQuestHandle = This->CompleteQuests.GetTail();
	}

	InQuestHandle = GfQuestUtil::GetParent(InQuestHandle);

	uint32 RewardId = 0;

	if (GfQuestUtil::IsComplete(InQuestHandle))
	{
		switch (GfQuestUtil::GetState(InQuestHandle))
		{
			case GfQuestState_CompleteA:
				RewardId = GfDataQuest::GetRewardSetA(InQuestHandle);
				break;
			case GfQuestState_CompleteB:
				RewardId = GfDataQuest::GetRewardSetB(InQuestHandle);
				break;
		}
	}
	else
	{
		RewardId = GfDataQuest::GetRewardSetA(InQuestHandle);

		if (not RewardId)
		{
			RewardId = GfDataQuest::GetRewardSetB(InQuestHandle);
		}
	}

	if (not RewardId)
	{
		return false;
	}

	return GfQuestUtil::GetReward(OutReward, RewardId, bInNoPrecious);
}

void GfQuestManager::EventOrderQuest(GfQuestHandle InQuestHandle)
{
	if (not InQuestHandle)
	{
		return;
	}

	if (This->PendingEventParams.IsFull())
	{
		return;
	}

	GfQuestEventParamsOrderQuest* EventParams = mm::New<GfQuestEventParamsOrderQuest>(MM_TAG_ALLOC(GfMem_Program));

	EventParams->QuestHandle = InQuestHandle;

	This->PendingEventParams.Add(EventParams);
}

void GfQuestManager::EventCompleteQuest(GfQuestHandle InQuestHandle, GfQuestState InState)
{
	if (not InQuestHandle)
	{
		return;
	}

	if (This->PendingEventParams.IsFull())
	{
		return;
	}

	GfQuestEventParamsCompleteQuest* EventParams = mm::New<GfQuestEventParamsCompleteQuest>(MM_TAG_ALLOC(GfMem_Program));

	EventParams->QuestHandle = InQuestHandle;
	EventParams->State = InState;

	This->PendingEventParams.Add(EventParams);
}

void GfQuestManager::EventCompleteChildQuest(GfQuestHandle InQuestHandle)
{
	if (not InQuestHandle)
	{
		return;
	}

	if (This->PendingEventParams.IsFull())
	{
		return;
	}

	GfQuestEventParamsCompleteChildQuest* EventParams = mm::New<GfQuestEventParamsCompleteChildQuest>(MM_TAG_ALLOC(GfMem_Program));

	EventParams->QuestHandle = InQuestHandle;

	This->PendingEventParams.Add(EventParams);
}

void GfQuestManager::EventChangeCurrentQuest(GfQuestHandle InPrevQuestHandle, GfQuestHandle InNewQuestHandle)
{
	if (InPrevQuestHandle == InNewQuestHandle)
	{
		return;
	}

	if (This->PendingEventParams.IsFull())
	{
		return;
	}

	GfQuestEventParamsChangeCurrentQuest* EventParams = mm::New<GfQuestEventParamsChangeCurrentQuest>(MM_TAG_ALLOC(GfMem_Program));

	EventParams->PrevQuestHandle = InPrevQuestHandle;
	EventParams->NewQuestHandle = InNewQuestHandle;

	This->PendingEventParams.Add(EventParams);
}

void GfQuestManager::EventChangeQuestState(GfQuestHandle InQuestHandle, GfQuestState InPrevState, GfQuestState InNewState)
{
	if (not InQuestHandle)
	{
		return;
	}

	if (InPrevState == InNewState)
	{
		return;
	}

	if (This->PendingEventParams.IsFull())
	{
		return;
	}

	GfQuestEventParamsChangeQuestState* EventParams = mm::New<GfQuestEventParamsChangeQuestState>(MM_TAG_ALLOC(GfMem_Program));

	EventParams->QuestHandle = InQuestHandle;
	EventParams->PrevState = InPrevState;
	EventParams->NewState = InNewState;

	This->PendingEventParams.Add(EventParams);
}

void GfQuestManager::EventChangeTaskState(const GfQuestTaskInfo& InTaskInfo)
{
	if (This->PendingEventParams.IsFull())
	{
		return;
	}

	GfQuestEventParamsChangeTaskState* EventParams = mm::New<GfQuestEventParamsChangeTaskState>(MM_TAG_ALLOC(GfMem_Program));

	EventParams->TaskInfo = InTaskInfo;

	This->PendingEventParams.Add(EventParams);
}

GfQuestManager::GfQuestManager()
{
	GfQuestEvent::Build();
	GfQuestTarget::Build();

	GfQuestUtil::ClearOrderParentQuest();
}

GfQuestManager::~GfQuestManager()
{
	DestroyEvents();

	GfQuestTarget::Destroy();
	GfQuestEvent::Destroy();
}
