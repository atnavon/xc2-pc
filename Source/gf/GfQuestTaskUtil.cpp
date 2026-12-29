#include "GfQuestTaskUtil.h"

#include "GfBdat_CHR_EnArrange.h"
#include "GfBdat_FLD_Achievement.h"
#include "GfBdat_FLD_ConditionEnv.h"
#include "GfBdat_FLD_ConditionFlag.h"
#include "GfBdat_FLD_ConditionList.h"
#include "GfBdat_FLD_ConditionPT.h"
#include "GfBdat_FLD_EnemyGroup.h"
#include "GfBdat_FLD_QuestBattle.h"
#include "GfBdat_FLD_QuestCollect.h"
#include "GfBdat_FLD_QuestCondition.h"
#include "GfBdat_FLD_QuestEvent.h"
#include "GfBdat_FLD_QuestGimmick.h"
#include "GfBdat_FLD_QuestReach.h"
#include "GfBdat_FLD_QuestTalk.h"
#include "GfBdat_FLD_QuestUse.h"
#include "GfBdat_FLD_RequestItemSet.h"
#include "GfBdat_RSC_En.h"
#include "GfDataAchievement.h"
#include "GfDataBlade.h"
#include "GfDataDriver.h"
#include "GfDataEnemy.h"
#include "GfDataFlags.h"
#include "GfDataItem.h"
#include "GfDataManager.h"
#include "GfDataMap.h"
#include "GfDataObjAcc.h"
#include "GfDataQuest.h"
#include "GfGameArena.h"
#include "GfGameBladeKizunaRing.h"
#include "GfGameCondition.h"
#include "GfGameManager.h"
#include "GfGameObjManager.h"
#include "GfItemBox.h"
#include "GfItemUtil.h"
#include "GfMomoManager.h"
#include "GfObjAcc.h"
#include "GfObjSetup.h"
#include "GfObjUtil.h"
#include "GfPlayComTalk.h"
#include "GfQuestListAcc.h"
#include "GfQuestManager.h"
#include "GfQuestUtil.h"
#include "GfSaveData.h"
#include "GfSmallComPopup.h"

#include "bdat/Sheet.h"

#include "btl/BattleManager.h"

#include "gmk/Common.h"

GfQuestTaskInfo GfQuestTaskUtil::GetInfo(GfQuestHandle InQuestHandle, uint32 InTaskIndex)
{
	GfQuestTaskInfo TaskInfo;

	TaskInfo.QuestHandle = InQuestHandle;
	TaskInfo.TaskIndex = InTaskIndex;
	TaskInfo.PurposeId = GfDataQuest::GetPurposeId(InQuestHandle);

	if (TaskInfo.PurposeId)
	{
		TaskInfo.TaskType = GfQuestListAcc::GetTaskType(TaskInfo.PurposeId, InTaskIndex);

		if (TaskInfo.TaskType)
		{
			TaskInfo.TaskId = GfQuestListAcc::GetTaskId(TaskInfo.PurposeId, InTaskIndex);
		}
	}

	return TaskInfo;
}

GfQuestTaskInfo GfQuestTaskUtil::GetInfo(GfQuestHandle InQuestHandle, uint32 InTaskIndex, uint32 InPurposeId)
{
	GfQuestTaskInfo TaskInfo;

	TaskInfo.QuestHandle = InQuestHandle;
	TaskInfo.TaskIndex = InTaskIndex;
	TaskInfo.PurposeId = InPurposeId;

	if (InQuestHandle and not InPurposeId)
	{
		TaskInfo.PurposeId = GfDataQuest::GetPurposeId(InQuestHandle);
	}

	if (TaskInfo.PurposeId)
	{
		TaskInfo.TaskType = GfQuestListAcc::GetTaskType(TaskInfo.PurposeId, InTaskIndex);

		if (TaskInfo.TaskType)
		{
			TaskInfo.TaskId = GfQuestListAcc::GetTaskId(TaskInfo.PurposeId, InTaskIndex);
		}
	}

	return TaskInfo;
}

void GfQuestTaskUtil::SetupOrderTask(GfQuestHandle InQuestHandle)
{
	if (GfQuestUtil::IsAchievementQuest(InQuestHandle))
	{
		if (GfBladeAchievementQuestData* AchievementQuestData = GfDataQuest::GetAchievementQuestData(InQuestHandle))
		{
			GfDataBlade::SetupAchievementQuest(*AchievementQuestData);

			RefreshTaskParams(InQuestHandle);

			GfQuestState State = UpdateTask(InQuestHandle);

			if (State >= GfQuestState_CompleteA and GfGameBladeKizunaRing::IsCompleteLevel(*AchievementQuestData))
			{
				GfQuestManager::CheckQuestComplete(InQuestHandle, State);
			}
		}
	}
	else
	{
		RegisterTaskAchievement(InQuestHandle);
		RefreshTaskParams(InQuestHandle);
	}
}

void GfQuestTaskUtil::SetupOrderTaskForInitialize(GfQuestHandle InQuestHandle)
{
	if (GfQuestUtil::IsAchievementQuest(InQuestHandle))
	{
		GfDataBlade::SetupAchievementQuest(*GfDataQuest::GetAchievementQuestData(InQuestHandle));

		RefreshTaskParams(InQuestHandle);
	}
	else
	{
		RegisterTaskAchievement(InQuestHandle);
	}
}

void GfQuestTaskUtil::RefreshTaskParams(GfQuestHandle InQuestHandle)
{
	GfQuestHandle QuestHandle = InQuestHandle;

	if (GfQuestUtil::IsParent(InQuestHandle))
	{
		QuestHandle = GfDataQuest::GetNextQuestA(InQuestHandle);
	}

	if (uint32 PurposeId = GfDataQuest::GetPurposeId(QuestHandle))
	{
		for (uint32 i = 0; i < GF_QUEST_TASK_MAX; ++i)
		{
			GfQuestTaskInfo TaskInfo = GetInfo(QuestHandle, i, PurposeId);

			if (TaskInfo.TaskType == GfQuestTaskType_Collect)
			{
				ResetCollectUseCount(TaskInfo);

				uint32 CollectItemId = FLD_QuestCollect_ItemID(TaskInfo.TaskId);
				uint32 CollectCount = FLD_QuestCollect_Count(TaskInfo.TaskId);
				uint32 CollectCategory = FLD_QuestCollect_Category(TaskInfo.TaskId);
				uint32 BoxCount = 0;

				if (CollectItemId)
				{
					BoxCount = GfItemUtil::GetBoxItemCount(CollectItemId);
				}
				else if (CollectCategory)
				{
					BoxCount = GfItemUtil::GetBoxItemCountByCategory(CollectCategory);
				}

				uint32 AddCount = mm::Math::Min(BoxCount, CollectCount);

				for (uint32 j = 0; j < AddCount; ++j)
				{
					IncreaseCollectUseCount(TaskInfo, CollectItemId);
				}
			}
			else if (TaskInfo.TaskType == GfQuestTaskType_StatCount)
			{
				SetupAchievementCount(TaskInfo);
			}
		}
	}
}

void GfQuestTaskUtil::ClearTask(GfQuestHandle InQuestHandle)
{
	for (uint32 i = 0; i < GF_QUEST_TASK_MAX; ++i)
	{
		GfQuestTaskInfo TaskInfo = GetInfo(InQuestHandle, i);

		switch (TaskInfo.TaskType)
		{
			case GfQuestTaskType_Battle:
				ResetSuppressCount(TaskInfo);
				break;
			case GfQuestTaskType_Collect:
				ResetCollectUseCount(TaskInfo);
				break;
		}

		if (IsCompleteFlag(TaskInfo))
		{
			SetCompleteFlag(TaskInfo, false);
		}
	}
}

GfQuestState GfQuestTaskUtil::UpdateTask(GfQuestHandle InQuestHandle)
{
	uint32 PurposeId = GfDataQuest::GetPurposeId(InQuestHandle);

	if (not PurposeId)
	{
		return GfQuestState_NotOrder;
	}

	GfQuestState ResultState = GfQuestState_NotOrder;
	uint32 Precondition = GfQuestListAcc::GetTaskPrecondition(PurposeId);
	uint32 TaskCount = 0;
	uint32 CompleteTaskCount = 0;

	for (uint32 i = 0; i < GF_QUEST_TASK_MAX; ++i)
	{
		GfQuestTaskInfo TaskInfo = GetInfo(InQuestHandle, i, PurposeId);
		GfQuestState CompleteState = GfQuestListAcc::GetTaskBranch(PurposeId, i) == 1 ? GfQuestState_CompleteB : GfQuestState_CompleteA;

		if (TaskInfo.TaskType == GfQuestTaskType_None)
		{
			break;
		}

		if (TaskInfo.TaskType != GfQuestTaskType_Talk and not TaskInfo.TaskId)
		{
			break;
		}

		TaskCount++;

		if (IsCompleteFlag(TaskInfo))
		{
			CompleteTaskCount++;
			ResultState = CompleteState;
		}
		else
		{
			switch (TaskInfo.TaskType)
			{
				case GfQuestTaskType_Battle:
				{
					btl::BattleManager::NotifyQuestTask(TaskInfo.TaskId);

					if ((not FLD_QuestBattle_DeadAll(TaskInfo.TaskId) or not IsExistActivateEnemy(TaskInfo))
						and GetSuppressCount(TaskInfo) >= GetSuppressLimit(TaskInfo))
					{
						SetCompleteFlag(TaskInfo, true);

						CompleteTaskCount++;
						ResultState = CompleteState;

						break;
					}

					GfObjHandle EnemyObjHandle;
					bool bComplete = false;
					uint32 ReduceEnemyHp = FLD_QuestBattle_ReduceEnemyHP(TaskInfo.TaskId);

					if (ReduceEnemyHp != 0)
					{
						mm::InlineVector<uint32, 16> EnemyIds;
						uint32 EnemyId = FLD_QuestBattle_EnemyID(TaskInfo.TaskId);
						uint32 EnemyGroupId = FLD_QuestBattle_EnemyGroupID(TaskInfo.TaskId);

						if (EnemyId)
						{
							EnemyIds.Add(EnemyId);
						}
						else if (EnemyGroupId)
						{
							for (uint32 j = 0; j < FLD_EnemyGroup_EnemyID_COUNT; ++j)
							{
								if (uint32 GroupEnemyId = FLD_EnemyGroup_EnemyID(EnemyGroupId, j))
								{
									EnemyIds.Add(GroupEnemyId);
								}
							}
						}

						if (not EnemyIds.IsEmpty())
						{
							for (GfObjHandle ObjHandle : *GfGameObjManager::GetObjList(GfObjType_Enemy))
							{
								GfDataObjAcc DataAcc(ObjHandle);
								uint32 EnemyIdIndex = EnemyIds.IndexOf(DataAcc.GetId());

								if (EnemyIdIndex == NO_INDEX)
								{
									continue;
								}

								GfObjSetup* ObjSetup = GfObjUtil::GetSetup(ObjHandle);

								if (not ObjSetup or GfObjUseIsEvent(ObjSetup->Use))
								{
									continue;
								}

								uint32 Hp = DataAcc.GetHp();

								if (Hp == 0)
								{
									continue;
								}

								if (Hp <= (uint32)(ReduceEnemyHp / 100.0f * DataAcc.GetHpMax()))
								{
									bComplete = true;

									break;
								}

								EnemyIds.RemoveAt(EnemyIdIndex);
								EnemyObjHandle = ObjHandle;

								if (EnemyIds.IsEmpty())
								{
									break;
								}
							}
						}
					}

					uint32 ReducePcHp = FLD_QuestBattle_ReducePCHP(TaskInfo.TaskId);

					if (not bComplete and ReducePcHp != 0)
					{
						GfObjHandle DriverObjHandle = GfGameManager::GetPartyLeader();
						GfDataObjAcc DataAcc(DriverObjHandle);

						if (DataAcc.GetHp() <= (uint32)(ReducePcHp / 100.0f * DataAcc.GetHpMax()))
						{
							GfObjAcc DriverObjAcc(DriverObjHandle);

							bComplete = DriverObjAcc.IsBattle();

							if (bComplete and EnemyObjHandle)
							{
								GfObjAcc EnemyObjAcc(EnemyObjHandle);

								bComplete = EnemyObjAcc.IsBattle();
							}
						}
					}

					if (bComplete)
					{
						SetCompleteFlag(TaskInfo, true);

						CompleteTaskCount++;
						ResultState = CompleteState;
					}

					break;
				}
				case GfQuestTaskType_ItemSet:
				{
					bool bComplete = true;

					for (uint32 j = 0; j < FLD_RequestItemSet_ItemID_COUNT; ++j)
					{
						uint32 ItemId = FLD_RequestItemSet_ItemID(TaskInfo.TaskId, j);

						if (not ItemId)
						{
							break;
						}

						uint32 ItemCount = FLD_RequestItemSet_Count(TaskInfo.TaskId, j);

						if (ItemCount != 0 and GfItemUtil::GetBoxItemCount(ItemId) < ItemCount)
						{
							bComplete = false;

							break;
						}
					}

					if (bComplete)
					{
						SetCompleteFlag(TaskInfo, true);

						CompleteTaskCount++;
						ResultState = CompleteState;
					}

					break;
				}
				case GfQuestTaskType_Collect:
				{
					if (GetCollectUseCount(TaskInfo) >= GetCollectUseLimit(TaskInfo))
					{
						SetCompleteFlag(TaskInfo, true);
						RemoveQuestItem(TaskInfo);

						CompleteTaskCount++;
						ResultState = CompleteState;
					}

					break;
				}
				case GfQuestTaskType_Mercenaries:
				{
					CompleteTaskCount++;
					ResultState = CompleteState;

					break;
				}
				case GfQuestTaskType_Condition:
				{
					uint32 BladeId = 0;

					if (GfBladeAchievementQuestData* AchievementQuestData = GfDataQuest::GetAchievementQuestData(TaskInfo.QuestHandle))
					{
						BladeId = AchievementQuestData->BladeId;
					}

					uint32 ConditionId = FLD_QuestCondition_ConditionID(TaskInfo.TaskId);

					if (GfGameCondition::IsConditionWithBlade(ConditionId, BladeId))
					{
						SetCompleteFlag(TaskInfo, true);

						CompleteTaskCount++;
						ResultState = CompleteState;
					}

					break;
				}
				case GfQuestTaskType_FieldSkill:
				case GfQuestTaskType_StatCount:
				{
					if (GfBladeAchievementQuestData* AchievementQuestData = GfDataQuest::GetAchievementQuestData(TaskInfo.QuestHandle))
					{
						SetupAchievementCount(TaskInfo);

						if (GfDataAchievement::IsQuestCountComplete(*AchievementQuestData))
						{
							SetCompleteFlag(TaskInfo, true);

							CompleteTaskCount++;
							ResultState = CompleteState;
						}
					}

					break;
				}
			}
		}
	}

	if (CompleteTaskCount == 0 or (Precondition != 1 and TaskCount != CompleteTaskCount))
	{
		return GfQuestState_NotOrder;
	}

	return ResultState;
}

void GfQuestTaskUtil::RegisterTaskAchievement(GfQuestHandle InQuestHandle)
{
	if (uint16 PurposeId = GfDataQuest::GetPurposeId(InQuestHandle))
	{
		GfGameData& GameData = GfDataManager::GetGameData();

		for (uint32 i = 0; i < GF_QUEST_TASK_MAX; ++i)
		{
			GfQuestTaskInfo TaskInfo = GetInfo(InQuestHandle, i, PurposeId);

			if (TaskInfo.TaskType == GfQuestTaskType_StatCount)
			{
				int32 Index = mm::Algo::IndexOfWhere(GameData.AchievementTasks, GameData.AchievementTasks + GameData.AchievementTaskCount, [InQuestHandle, PurposeId, i](const GfAchievementTaskData& IterTaskData)
				{
					return IterTaskData.QuestId == InQuestHandle.Id and IterTaskData.PurposeId == PurposeId and IterTaskData.TaskIndex == i;
				});

				if (Index == NO_INDEX)
				{
					GfAchievementTaskData& AchievementTaskData = GameData.AchievementTasks[GameData.AchievementTaskCount++];

					AchievementTaskData.QuestId = InQuestHandle.Id;
					AchievementTaskData.PurposeId = PurposeId;
					AchievementTaskData.TaskIndex = i;
					AchievementTaskData.Count = 0;
				}
			}
		}
	}
}

void GfQuestTaskUtil::UnregisterTaskAchievement(GfQuestHandle InQuestHandle)
{
	if (uint16 PurposeId = GfDataQuest::GetPurposeId(InQuestHandle))
	{
		GfGameData& GameData = GfDataManager::GetGameData();

		for (uint32 i = 0; i < GF_QUEST_TASK_MAX; ++i)
		{
			GfQuestTaskInfo TaskInfo = GetInfo(InQuestHandle, i, PurposeId);

			if (TaskInfo.TaskType == GfQuestTaskType_StatCount)
			{
				int32 Index = mm::Algo::IndexOfWhere(GameData.AchievementTasks, GameData.AchievementTasks + GameData.AchievementTaskCount, [InQuestHandle, PurposeId, i](const GfAchievementTaskData& IterTaskData)
				{
					return IterTaskData.QuestId == InQuestHandle.Id and IterTaskData.PurposeId == PurposeId and IterTaskData.TaskIndex == i;
				});

				if (Index != NO_INDEX)
				{
					for (uint32 j = Index + 1; j < GameData.AchievementTaskCount; ++j)
					{
						GameData.AchievementTasks[j - 1] = GameData.AchievementTasks[j];
					}

					GameData.AchievementTasks[--GameData.AchievementTaskCount] = GfAchievementTaskData();
				}
			}
		}
	}
}

void GfQuestTaskUtil::IncreaseTaskAchievementStats(uint32 InStatsId, uint32 InCount)
{
	GfGameData& GameData = GfDataManager::GetGameData();

	for (uint32 i = 0; i < GameData.AchievementTaskCount; ++i)
	{
		GfAchievementTaskData& AchievementTask = GameData.AchievementTasks[i];

		if (uint32 TaskId = GfQuestListAcc::GetTaskId(AchievementTask.PurposeId, AchievementTask.TaskIndex))
		{
			if (InStatsId == FLD_Achievement_StatsID(TaskId))
			{
				uint32 CountMax = FLD_Achievement_Count(TaskId);

				if (AchievementTask.Count < CountMax)
				{
					uint32 AddCount;
					uint32 SetCount;

					GfDataAchievement::GetAddCount(AddCount, SetCount, InStatsId, InCount, AchievementTask.Count, CountMax);

					if (AddCount != 0)
					{
						AchievementTask.Count += AddCount;

						if (AchievementTask.Count >= CountMax)
						{
							GfQuestHandle QuestHandle = GfQuestUtil::MakeHandle(AchievementTask.QuestId);
							GfQuestTaskInfo QuestTaskInfo = GetInfo(QuestHandle, AchievementTask.TaskIndex);

							SetCompleteFlag(QuestTaskInfo, true);
						}
					}
				}
			}
		}
	}
}

void GfQuestTaskUtil::SetupAchievementCount(const GfQuestTaskInfo& InTaskInfo)
{
	if (GfQuestUtil::IsAchievementQuest(InTaskInfo.QuestHandle))
	{
		if (GfBladeAchievementQuestData* AchievementQuestData = GfDataQuest::GetAchievementQuestData(InTaskInfo.QuestHandle))
		{
			if (GfGameBladeKizunaRing::IsCompleteLevel(*AchievementQuestData))
			{
				uint32 AchievementCount = GfDataAchievement::GetTotalCount(*AchievementQuestData);

				if (AchievementCount != NO_INDEX)
				{
					GfDataAchievement::SetQuestCount(*AchievementQuestData, AchievementCount);
				}
				else
				{
					GfDataAchievement::SetupTotalCount(*AchievementQuestData);
				}

				if (not (AchievementQuestData->Flags & GfBladeAchievementQuestFlag_CountComplete) and GfDataAchievement::IsQuestCountComplete(*AchievementQuestData))
				{
					AchievementQuestData->Flags |= GfBladeAchievementQuestFlag_CountComplete;
				}
			}
		}
	}
}

static bool UpdateGetItemTaskInternal(GfQuestHandle InQuestHandle, uint32 InItemId, uint32 InItemCategory, bool bInIsAdd)
{
	for (uint32 i = 0; i < GF_QUEST_TASK_MAX; ++i)
	{
		GfQuestTaskInfo TaskInfo = GfQuestTaskUtil::GetInfo(InQuestHandle, i);

		if (TaskInfo.TaskType == GfQuestTaskType_Collect)
		{
			uint32 TaskItemId = FLD_QuestCollect_ItemID(TaskInfo.TaskId);
			uint32 TaskItemCategory = FLD_QuestCollect_Category(TaskInfo.TaskId);

			if (InItemId == TaskItemId or (InItemCategory and InItemCategory == TaskItemCategory))
			{
				if (GfQuestTaskUtil::IsEnableCondition(TaskInfo))
				{
					bool bSuccess = false;

					if (bInIsAdd)
					{
						bSuccess = GfQuestTaskUtil::IncreaseCollectUseCount(TaskInfo, InItemId);
					}
					else
					{
						bSuccess = GfQuestTaskUtil::DecreaseCollectUseCount(TaskInfo, InItemId);
					}

					if (bSuccess)
					{
						GfQuestManager::EventChangeTaskState(TaskInfo);

						return true;
					}
				}
			}
		}
	}

	return false;
}

void GfQuestTaskUtil::UpdateGetItemTask(uint32 InItemId, bool bInIsAdd)
{
	if (not InItemId)
	{
		return;
	}

	uint32 ItemCategory = GfDataItem::GetCategory(InItemId);
	bool bFoundCurrent = false;
	GfQuestHandle CurrentQuestHandle = GfQuestManager::GetProgressCurrentQuest();

	for (uint32 i = 0; i < GfQuestManager::GetOrderQuestCount(); ++i)
	{
		GfQuestHandle QuestHandle = GfQuestManager::GetOrderQuest(i);

		if (QuestHandle == CurrentQuestHandle)
		{
			if (UpdateGetItemTaskInternal(QuestHandle, InItemId, ItemCategory, bInIsAdd))
			{
				bFoundCurrent = true;

				break;
			}
		}
	}

	if (not bFoundCurrent)
	{
		for (uint32 i = 0; i < GfQuestManager::GetOrderQuestCount(); ++i)
		{
			GfQuestHandle QuestHandle = GfQuestManager::GetOrderQuest(i);

			if (QuestHandle != CurrentQuestHandle)
			{
				if (UpdateGetItemTaskInternal(QuestHandle, InItemId, ItemCategory, bInIsAdd))
				{
					break;
				}
			}
		}
	}

	for (uint32 i = 0; i < GfQuestManager::GetOrderAchievementQuestCount(); ++i)
	{
		GfQuestHandle QuestHandle = GfQuestManager::GetOrderAchievementQuest(i);

		UpdateGetItemTaskInternal(QuestHandle, InItemId, ItemCategory, bInIsAdd);
	}
}

static void UpdateUseItemTaskInternal(GfQuestHandle InQuestHandle, uint32 InItemId, uint32 InItemCategory, const GfBladeIdList& InBladeIds)
{
	for (uint32 i = 0; i < GF_QUEST_TASK_MAX; ++i)
	{
		GfQuestTaskInfo TaskInfo = GfQuestTaskUtil::GetInfo(InQuestHandle, i);

		if (TaskInfo.TaskType == GfQuestTaskType_UseItem)
		{
			uint32 TaskItemId = FLD_QuestUse_ItemID(TaskInfo.TaskId);
			uint32 TaskItemCategory = FLD_QuestUse_Category(TaskInfo.TaskId);

			if (not InBladeIds.IsEmpty())
			{
				uint32 TaskBladeId = FLD_QuestUse_bladeID(TaskInfo.TaskId);

				if (TaskBladeId and not InBladeIds.Contains(TaskBladeId))
				{
					continue;
				}
			}

			if (not GfQuestTaskUtil::IsEnableCondition(TaskInfo))
			{
				continue;
			}

			if (InItemId == TaskItemId or (InItemCategory and InItemCategory == TaskItemCategory))
			{
				if (GfQuestTaskUtil::GetCollectUseCount(TaskInfo) < GfQuestTaskUtil::GetCollectUseLimit(TaskInfo))
				{
					GfQuestTaskUtil::IncreaseCollectUseCount(TaskInfo, InItemId);

					if (GfQuestTaskUtil::GetCollectUseCount(TaskInfo) >= GfQuestTaskUtil::GetCollectUseLimit(TaskInfo))
					{
						GfQuestTaskUtil::SetCompleteFlag(TaskInfo, true);

						return;
					}
				}
			}
		}
	}
}

void GfQuestTaskUtil::UpdateUseItemTask(uint32 InItemId, uint32 InDriverId)
{
	if (not InItemId)
	{
		return;
	}

	uint32 ItemCategory = GfDataItem::GetCategory(InItemId);

	for (uint32 i = 0; i < GfQuestManager::GetOrderQuestCount(); ++i)
	{
		GfQuestHandle QuestHandle = GfQuestManager::GetOrderQuest(i);

		UpdateUseItemTaskInternal(QuestHandle, InItemId, ItemCategory, GfBladeIdList());
	}

	GfBladeIdList BladeIdList;

	GfDataBlade::GetListDriver(BladeIdList, InDriverId);
	GfMomoManager::AddOtherBladeId(BladeIdList);

	for (uint32 i = 0; i < GfQuestManager::GetOrderAchievementQuestCount(); ++i)
	{
		GfQuestHandle QuestHandle = GfQuestManager::GetOrderAchievementQuest(i);

		UpdateUseItemTaskInternal(QuestHandle, InItemId, ItemCategory, BladeIdList);
	}
}

void GfQuestTaskUtil::UpdateBattleTask(uint32 InArrangeId)
{
	if (GfGameArena::IsActive())
	{
		return;
	}

	uint32 GenusId = RSC_En_TypeGenus(GfDataEnemy::GetResourceIdByArrangeId(InArrangeId));
	uint32 Race = CHR_EnArrange_Race(InArrangeId);
	uint32 QuestCount = GfQuestManager::GetOrderAllQuestCount();

	for (uint32 i = 0; i < QuestCount; ++i)
	{
		GfQuestHandle QuestHandle = GfQuestManager::GetOrderAllQuest(i);
		uint32 PurposeId = GfDataQuest::GetPurposeId(QuestHandle);

		if (not PurposeId)
		{
			continue;
		}

		for (uint32 j = 0; j < GF_QUEST_TASK_MAX; ++j)
		{
			GfQuestTaskInfo TaskInfo = GetInfo(QuestHandle, j, PurposeId);

			if (TaskInfo.TaskType == GfQuestTaskType_Battle)
			{
				if (not IsEnableCondition(TaskInfo))
				{
					continue;
				}

				bool bMatch = false;

				if (uint32 TaskArrangeId = FLD_QuestBattle_EnemyID(TaskInfo.TaskId))
				{
					bMatch = TaskArrangeId == InArrangeId;
				}
				else if (uint32 TaskGroupId = FLD_QuestBattle_EnemyGroupID(TaskInfo.TaskId))
				{
					bMatch = GfQuestUtil::IsEnemyGroup(TaskGroupId, InArrangeId);
				}
				else if (uint32 TaskGenusId = FLD_QuestBattle_EnemySpeciesID(TaskInfo.TaskId))
				{
					bMatch = TaskGenusId == GenusId;
				}
				else if (uint32 TaskRace = FLD_QuestBattle_EnemyRaceID(TaskInfo.TaskId))
				{
					bMatch = TaskRace == Race;
				}

				if (bMatch and IncreaseSuppressCount(TaskInfo))
				{
					GfQuestManager::EventChangeTaskState(TaskInfo);
				}
			}
		}
	}
}

void GfQuestTaskUtil::CompleteTask(const GfQuestTaskInfo& InTaskInfo)
{
	if (GfQuestUtil::IsOrder(InTaskInfo.QuestHandle) and InTaskInfo.PurposeId and not IsCompleteFlag(InTaskInfo))
	{
		SetCompleteFlag(InTaskInfo, true);
	}
}

void GfQuestTaskUtil::CompleteReachTask(GfQuestReachType InType, uint32 InPlaceId)
{
	for (uint32 i = 0; i < GfQuestManager::GetOrderAllQuestCount(); ++i)
	{
		GfQuestHandle QuestHandle = GfQuestManager::GetOrderAllQuest(i);

		for (uint32 j = 0; j < GF_QUEST_TASK_MAX; ++j)
		{
			GfQuestTaskInfo TaskInfo = GetInfo(QuestHandle, j);

			if (TaskInfo.TaskType == GfQuestTaskType_Reach)
			{
				GfQuestReachType TaskReachType = (GfQuestReachType)FLD_QuestReach_Category(TaskInfo.TaskId);
				uint32 TaskReachPlaceId = FLD_QuestReach_PlaceID(TaskInfo.TaskId);

				if (TaskReachType == InType and TaskReachPlaceId == InPlaceId)
				{
					if (uint32 ConditionId = GfQuestListAcc::GetTaskConditionId(TaskInfo.PurposeId, TaskInfo.TaskIndex))
					{
						if (not GfGameCondition::IsConditionWithoutEnv(ConditionId))
						{
							continue;
						}
					}

					if (not IsCompleteFlag(TaskInfo))
					{
						SetCompleteFlag(TaskInfo, true);

						break;
					}
				}
			}
		}
	}
}

void GfQuestTaskUtil::CompleteTalkTask(uint32 InTaskId, GfQuestHandle InExcludeQuestHandle)
{
	for (uint32 i = 0; i < GfQuestManager::GetOrderAllQuestCount(); ++i)
	{
		GfQuestHandle QuestHandle = GfQuestManager::GetOrderAllQuest(i);

		if (QuestHandle == InExcludeQuestHandle)
		{
			continue;
		}

		if (not GfQuestUtil::IsOrder(QuestHandle))
		{
			continue;
		}

		for (uint32 j = 0; j < GF_QUEST_TASK_MAX; ++j)
		{
			GfQuestTaskInfo TaskInfo = GetInfo(QuestHandle, j);

			if (TaskInfo.TaskType == GfQuestTaskType_Talk and TaskInfo.TaskId == InTaskId)
			{
				if (not IsEnableCondition(TaskInfo))
				{
					continue;
				}

				if (not IsCompleteFlag(TaskInfo))
				{
					SetCompleteFlag(TaskInfo, true);

					for (uint32 k = 0; k < GF_QUEST_TASK_MAX; ++k)
					{
						TaskInfo = GetInfo(QuestHandle, k);

						if (TaskInfo.TaskType == GfQuestTaskType_Talk and not FLD_QuestTalk_NpcID(TaskInfo.TaskId) and FLD_QuestTalk_DummyGroup(TaskInfo.TaskId))
						{
							if (not IsCompleteFlag(TaskInfo))
							{
								SetCompleteFlag(TaskInfo, true);
							}
						}
					}

					return;
				}
			}
		}
	}
}

void GfQuestTaskUtil::CompleteEventTask(uint32 InEventId)
{
	for (uint32 i = 0; i < GfQuestManager::GetOrderQuestCount(); ++i)
	{
		GfQuestHandle QuestHandle = GfQuestManager::GetOrderQuest(i);

		for (uint32 j = 0; j < GF_QUEST_TASK_MAX; ++j)
		{
			GfQuestTaskInfo TaskInfo = GetInfo(QuestHandle, j);

			if (TaskInfo.TaskType == GfQuestTaskType_Event and FLD_QuestEvent_EventID(TaskInfo.TaskId) == InEventId)
			{
				if (not IsCompleteFlag(TaskInfo))
				{
					SetCompleteFlag(TaskInfo, true);
				}

				return;
			}
		}
	}
}

void GfQuestTaskUtil::CompleteGimmickTask(gmk::Type InType, uint32 InId)
{
	if (not InId)
	{
		return;
	}

	uint32 MapId = GfGameManager::GetMapId();

	for (uint32 i = 0; i < GfQuestManager::GetOrderQuestCount(); ++i)
	{
		GfQuestHandle QuestHandle = GfQuestManager::GetOrderQuest(i);

		for (uint32 j = 0; j < GF_QUEST_TASK_MAX; ++j)
		{
			GfQuestTaskInfo TaskInfo = GetInfo(QuestHandle, j);

			if (TaskInfo.TaskType == GfQuestTaskType_Gimmick)
			{
				uint32 TaskMapId = FLD_QuestGimmick_MapID(TaskInfo.TaskId);

				if (TaskMapId == MapId)
				{
					if (IsEnableCondition(TaskInfo) and GetGimmickTaskId(InType, TaskInfo.TaskId) == InId)
					{
						if (not IsCompleteFlag(TaskInfo))
						{
							SetCompleteFlag(TaskInfo, true);

							return;
						}
					}
				}
			}
		}
	}
}

void GfQuestTaskUtil::RemoveQuestItem(const GfQuestTaskInfo& InTaskInfo)
{
	if (InTaskInfo.TaskType == GfQuestTaskType_Collect)
	{
		if (FLD_QuestCollect_Deduct(InTaskInfo.TaskId))
		{
			uint32 ItemId = FLD_QuestCollect_ItemID(InTaskInfo.TaskId);
			uint32 Count = FLD_QuestCollect_Count(InTaskInfo.TaskId);

			GfItemUtil::DecItemBox(ItemId, Count);
		}
	}
}

void GfQuestTaskUtil::ResetCollectUseCount(const GfQuestTaskInfo& InTaskInfo)
{
	if (GfQuestUtil::IsAchievementQuest(InTaskInfo.QuestHandle))
	{
		if (GfBladeAchievementQuestData* AchievementQuestData = GfDataQuest::GetAchievementQuestData(InTaskInfo.QuestHandle))
		{
			GfDataAchievement::ResetQuestCount(*AchievementQuestData);
		}
	}
	else
	{
		uint32 FlagIndex = GetCollectUseFlagIndex(InTaskInfo);

		GfDataFlags::Set(GfFlag8_QuestCollectUseCount_Start, FlagIndex, 0);
	}
}

bool GfQuestTaskUtil::IncreaseCollectUseCount(const GfQuestTaskInfo& InTaskInfo, uint32 InItemId)
{
	if (GfQuestUtil::IsAchievementQuest(InTaskInfo.QuestHandle))
	{
		if (GfBladeAchievementQuestData* AchievementQuestData = GfDataQuest::GetAchievementQuestData(InTaskInfo.QuestHandle))
		{
			if (GfGameBladeKizunaRing::IsCompleteLevel(*AchievementQuestData))
			{
				return GfDataAchievement::IncreaseQuestCount(*AchievementQuestData, 1);
			}
		}
	}
	else
	{
		if (InTaskInfo.QuestHandle.Id == 2745 and not GfItemBox::GetNoEquipItemHandle(InItemId))
		{
			return false;
		}

		uint32 FlagIndex = GetCollectUseFlagIndex(InTaskInfo);
		uint8 Count = GfDataFlags::Get(GfFlag8_QuestCollectUseCount_Start, FlagIndex);

		if (Count < UINT8_MAX)
		{
			GfDataFlags::Set(GfFlag8_QuestCollectUseCount_Start, FlagIndex, Count + 1);

			return true;
		}
	}

	return false;
}

bool GfQuestTaskUtil::DecreaseCollectUseCount(const GfQuestTaskInfo& InTaskInfo, uint32 InItemId)
{
	if (GfQuestUtil::IsAchievementQuest(InTaskInfo.QuestHandle))
	{
		if (GfBladeAchievementQuestData* AchievementQuestData = GfDataQuest::GetAchievementQuestData(InTaskInfo.QuestHandle))
		{
			return GfDataAchievement::DecreaseQuestCount(*AchievementQuestData, 1);
		}
	}
	else
	{
		uint32 FlagIndex = GetCollectUseFlagIndex(InTaskInfo);
		uint8 Count = GfDataFlags::Get(GfFlag8_QuestCollectUseCount_Start, FlagIndex);

		if (Count > 0)
		{
			GfDataFlags::Set(GfFlag8_QuestCollectUseCount_Start, FlagIndex, Count - 1);

			return true;
		}
	}

	return false;
}

void GfQuestTaskUtil::ResetSuppressCount(const GfQuestTaskInfo& InTaskInfo)
{
	if (GfQuestUtil::IsAchievementQuest(InTaskInfo.QuestHandle))
	{
		if (GfBladeAchievementQuestData* AchievementQuestData = GfDataQuest::GetAchievementQuestData(InTaskInfo.QuestHandle))
		{
			AchievementQuestData->QuestCount = 0;
		}
	}
	else
	{
		GfDataFlags::SetSize(8, FLD_QuestBattle_CountFlag(InTaskInfo.TaskId), 0);
	}
}

bool GfQuestTaskUtil::IncreaseSuppressCount(const GfQuestTaskInfo& InTaskInfo)
{
	if (GfQuestUtil::IsAchievementQuest(InTaskInfo.QuestHandle))
	{
		if (GfBladeAchievementQuestData* AchievementQuestData = GfDataQuest::GetAchievementQuestData(InTaskInfo.QuestHandle))
		{
			if (GfDataDriver::IsActivateParty(GfDataBlade::GetDriverId(AchievementQuestData->BladeId)) and GfGameBladeKizunaRing::IsCompleteLevel(*AchievementQuestData))
			{
				GfDataAchievement::IncreaseQuestCount(*AchievementQuestData, 1);

				return true;
			}
		}

		return false;
	}
	else
	{
		uint32 Index = FLD_QuestBattle_CountFlag(InTaskInfo.TaskId);
		uint32 Count = GfDataFlags::GetSize(8, Index);

		if (Count < UINT8_MAX)
		{
			GfDataFlags::SetSize(8, Index, Count + 1);
		}

		return true;
	}
}

bool GfQuestTaskUtil::ResetBattleTaskForBattleEnd(mm::InlineVector<uint16, 128>& OutEnemyIds, GfQuestHandle InQuestHandle)
{
	for (uint32 i = 0; i < GF_QUEST_TASK_MAX; ++i)
	{
		GfQuestTaskInfo TaskInfo = GetInfo(InQuestHandle, i);

		if (TaskInfo.TaskType != GfQuestTaskType_Battle)
		{
			continue;
		}

		if (GfQuestListAcc::GetCountCancel(InQuestHandle) != 0)
		{
			uint32 SuppressCount = GetSuppressCount(TaskInfo);

			if (SuppressCount != 0 and SuppressCount < GetSuppressLimit(TaskInfo))
			{
				ResetSuppressCount(TaskInfo);
				GetBattleTaskEnemyIds(OutEnemyIds, TaskInfo);
			}
		}
	}

	return not OutEnemyIds.IsEmpty();
}

void GfQuestTaskUtil::ResetBattleTaskForPlayerDead(GfQuestHandle InQuestHandle)
{
	for (uint32 i = 0; i < GF_QUEST_TASK_MAX; ++i)
	{
		GfQuestTaskInfo TaskInfo = GetInfo(InQuestHandle, i);

		if (TaskInfo.TaskType != GfQuestTaskType_Battle)
		{
			continue;
		}

		if (FLD_QuestBattle_DeadAll(TaskInfo.TaskId) != 0 or GfQuestListAcc::GetCountCancel(InQuestHandle) != 0)
		{
			if (GetSuppressCount(TaskInfo) != 0)
			{
				ResetSuppressCount(TaskInfo);
			}
		}
	}
}

bool GfQuestTaskUtil::GetBattleTaskEnemyIds(mm::InlineVector<uint16, 128>& OutEnemyIds, const GfQuestTaskInfo& InTaskInfo)
{
	if (uint32 EnemyId = FLD_QuestBattle_EnemyID(InTaskInfo.TaskId))
	{
		if (not OutEnemyIds.IsFull())
		{
			OutEnemyIds.Add(EnemyId);
		}
	}
	else if (uint32 EnemyGroupId = FLD_QuestBattle_EnemyGroupID(InTaskInfo.TaskId))
	{
		for (uint32 i = 0; i < FLD_EnemyGroup_EnemyID_COUNT; ++i)
		{
			uint32 GroupEnemyId = FLD_EnemyGroup_EnemyID(EnemyGroupId, i);

			if (GroupEnemyId and not OutEnemyIds.IsFull())
			{
				OutEnemyIds.Add(GroupEnemyId);
			}
		}
	}

	return not OutEnemyIds.IsEmpty();
}

bool GfQuestTaskUtil::IsReduceHpQuest(GfQuestHandle InQuestHandle)
{
	for (uint32 i = 0; i < GF_QUEST_TASK_MAX; ++i)
	{
		GfQuestTaskInfo TaskInfo = GetInfo(InQuestHandle, i);

		if (TaskInfo.TaskType != GfQuestTaskType_Battle)
		{
			continue;
		}

		if (FLD_QuestBattle_EnemyGroupID(TaskInfo.TaskId) != 0
			or FLD_QuestBattle_EnemyID(TaskInfo.TaskId) != 0
			or FLD_QuestBattle_ReduceEnemyHP(TaskInfo.TaskId) != 0
			or FLD_QuestBattle_ReducePCHP(TaskInfo.TaskId) != 0)
		{
			return true;
		}
	}

	return false;
}

uint32 GfQuestTaskUtil::GetReduceHpLimit(GfQuestHandle InQuestHandle, GfObjHandle InObjHandle)
{
	if (not GfDataQuest::GetPurposeId(InQuestHandle))
	{
		return 0;
	}

	if (GfObjUtil::GetType(InObjHandle) == GfObjType_Enemy)
	{
		uint32 EnemyId = GfObjUtil::GetId(InObjHandle);

		for (uint32 i = 0; i < GF_QUEST_TASK_MAX; ++i)
		{
			GfQuestTaskInfo TaskInfo = GetInfo(InQuestHandle, i);

			if (TaskInfo.TaskType != GfQuestTaskType_Battle)
			{
				continue;
			}

			if (GfQuestUtil::IsEnemyGroup(FLD_QuestBattle_EnemyGroupID(TaskInfo.TaskId), EnemyId)
				or FLD_QuestBattle_EnemyID(TaskInfo.TaskId) == EnemyId)
			{
				return FLD_QuestBattle_ReduceEnemyHP(TaskInfo.TaskId);
			}
		}

		return 0;
	}
	else if (InObjHandle == GfGameManager::GetPartyLeader())
	{
		for (uint32 i = 0; i < GF_QUEST_TASK_MAX; ++i)
		{
			GfQuestTaskInfo TaskInfo = GetInfo(InQuestHandle, i);

			if (TaskInfo.TaskType == GfQuestTaskType_Battle)
			{
				if (uint32 ReduceHp = FLD_QuestBattle_ReducePCHP(TaskInfo.TaskId))
				{
					return ReduceHp;
				}
			}
		}
	}

	return 0;
}

bool GfQuestTaskUtil::IsReduceHpObj(GfQuestHandle InQuestHandle, GfObjHandle InObjHandle)
{
	return GetReduceHpLimit(InQuestHandle, InObjHandle) != 0;
}

bool GfQuestTaskUtil::HasBattleTask(GfQuestHandle InQuestHandle)
{
	for (uint32 i = 0; i < GF_QUEST_TASK_MAX; ++i)
	{
		GfQuestTaskInfo TaskInfo = GetInfo(InQuestHandle, i);

		if (TaskInfo.TaskType == GfQuestTaskType_Battle)
		{
			return true;
		}

		if (TaskInfo.TaskType == GfQuestTaskType_Gimmick and FLD_QuestGimmick_EnemyWaveID(TaskInfo.TaskId) != 0)
		{
			return true;
		}
	}

	return false;
}

uint32 GfQuestTaskUtil::GetGimmickTaskId(gmk::Type InType, uint32 InTaskId)
{
	switch (InType)
	{
		case gmk::Type_TreasureBox:
			return FLD_QuestGimmick_TboxPopID(InTaskId);
		case gmk::Type_Collection:
			return FLD_QuestGimmick_CollectionPopID_1(InTaskId);
		case gmk::Type_Salvage:
			return FLD_QuestGimmick_SalvagePointID(InTaskId);
		case gmk::Type_MapGimmick:
			return FLD_QuestGimmick_MapGimmickID(InTaskId);
		case gmk::Type_Jump:
			return FLD_QuestGimmick_JumpGimmickID(InTaskId);
		case gmk::Type_Warp:
			return FLD_QuestGimmick_WarpGimmickID(InTaskId);
		case gmk::Type_Door:
			return FLD_QuestGimmick_DoorGimmickID(InTaskId);
		case gmk::Type_Elevator:
			return FLD_QuestGimmick_ElevatorGimmickID(InTaskId);
		case gmk::Type_EnemyWave:
			return FLD_QuestGimmick_EnemyWaveID(InTaskId);
	}

	return 0;
}

uint8 GfQuestTaskUtil::GetGimmickTaskEndCheck(gmk::Type InType, uint32 InId)
{
	if (not InId)
	{
		return 0;
	}

	for (uint32 IterGimmickId : FLD_QuestGimmick)
	{
		if (InId == GetGimmickTaskId(InType, IterGimmickId))
		{
			return FLD_QuestGimmick_EndCheck(IterGimmickId);
		}
	}

	return 0;
}

bool GfQuestTaskUtil::SetCompleteFlag(const GfQuestTaskInfo& InTaskInfo, bool bInComplete)
{
	bool bPrevComplete = IsCompleteFlag(InTaskInfo);

	if (bPrevComplete == bInComplete)
	{
		return false;
	}

	if (GfQuestUtil::IsAchievementQuest(InTaskInfo.QuestHandle))
	{
		if (GfBladeAchievementQuestData* AchievementQuestData = GfDataQuest::GetAchievementQuestData(InTaskInfo.QuestHandle))
		{
			if (GfGameBladeKizunaRing::IsCompleteLevel(*AchievementQuestData))
			{
				if (GfQuestUtil::IsParent(InTaskInfo.QuestHandle))
				{
					mm::Flag::Set(AchievementQuestData->Flags, GfBladeAchievementQuestFlag_ParentQuestComplete, bInComplete);
				}
				else
				{
					mm::Flag::Set(AchievementQuestData->Flags, GfBladeAchievementQuestFlag_ChildQuestComplete, bInComplete);
				}

				GfDataAchievement::SetQuestCountComplete(*AchievementQuestData);

				GfQuestManager::EventChangeTaskState(InTaskInfo);

				return bInComplete and not bPrevComplete;
			}
		}
	}
	else
	{
		GfDataFlags::SetSize(1, GfQuestListAcc::GetTaskFlagIndex(InTaskInfo.PurposeId, InTaskInfo.TaskIndex), bInComplete);

		if (bInComplete and not bPrevComplete)
		{
			GfSmallComPopup::CreateQuest(InTaskInfo.QuestHandle);
		}

		GfQuestManager::EventChangeTaskState(InTaskInfo);

		return bInComplete and not bPrevComplete;
	}

	return false;
}

bool GfQuestTaskUtil::IsCompleteFlag(const GfQuestTaskInfo& InTaskInfo)
{
	if (not InTaskInfo.PurposeId)
	{
		return false;
	}

	if (GfQuestUtil::IsAchievementQuest(InTaskInfo.QuestHandle))
	{
		if (GfBladeAchievementQuestData* AchievementQuestData = GfDataQuest::GetAchievementQuestData(InTaskInfo.QuestHandle))
		{
			if (GfQuestUtil::IsParent(InTaskInfo.QuestHandle))
			{
				return AchievementQuestData->Flags & GfBladeAchievementQuestFlag_ParentQuestComplete;
			}
			else
			{
				return AchievementQuestData->Flags & GfBladeAchievementQuestFlag_ChildQuestComplete;
			}
		}
	}
	else
	{
		return GfDataFlags::GetSize(1, GfQuestListAcc::GetTaskFlagIndex(InTaskInfo.PurposeId, InTaskInfo.TaskIndex));
	}

	return false;
}

bool GfQuestTaskUtil::GetLogInfo(GfQuestTaskLogInfo& OutTaskLogInfo, GfQuestHandle InQuestHandle, uint32 InTaskIndex)
{
	GfQuestHandle QuestHandle = InQuestHandle;
	GfQuestHandle ParentQuestHandle;

	if (QuestHandle)
	{
		ParentQuestHandle = GfDataQuest::GetParentQuest(QuestHandle);

		if (not ParentQuestHandle)
		{
			ParentQuestHandle = QuestHandle;
			QuestHandle = GfQuestUtil::GetProgressQuest(QuestHandle);
		}
	}

	if (not QuestHandle)
	{
		if (not ParentQuestHandle)
		{
			return false;
		}

		QuestHandle = GfQuestUtil::MakeHandle(ParentQuestHandle.Id + 1, ParentQuestHandle.AchievementIndex);
	}

	GfQuestTaskInfo TaskInfo = GetInfo(QuestHandle, InTaskIndex);

	if (not TaskInfo.PurposeId)
	{
		return false;
	}

	if (IsHideUI(TaskInfo))
	{
		return false;
	}

	OutTaskLogInfo.Type = TaskInfo.TaskType;
	OutTaskLogInfo.bComplete = IsCompleteFlag(TaskInfo) or GfPlayComTalk::GetQuestTargetNpc(TaskInfo.TaskIndex) != 0;
	OutTaskLogInfo.QuestHandle = TaskInfo.QuestHandle;

	uint32 Max;
	uint32 Count;
	uint32 ItemId;
	uint32 ItemCategory;

	if (GetCount(TaskInfo, Max, Count, ItemId, ItemCategory))
	{
		OutTaskLogInfo.Max = Max;
		OutTaskLogInfo.Count = OutTaskLogInfo.bComplete ? Max : Count;
		OutTaskLogInfo.ItemId = ItemId;
		OutTaskLogInfo.ItemCategory = ItemCategory;
	}

	OutTaskLogInfo.Text = ui::Str(GfDataQuest::GetTaskTextSheet(TaskInfo.PurposeId), GfQuestListAcc::GetTaskLogTextId(TaskInfo.PurposeId, TaskInfo.TaskIndex));

	return OutTaskLogInfo.Text.IsValid();
}

bool GfQuestTaskUtil::GetCount(const GfQuestTaskInfo& InTaskInfo, uint32& OutMax, uint32& OutCount, uint32& OutItemId, uint32& OutItemCategory)
{
	OutMax = 0;
	OutCount = 0;
	OutItemId = 0;
	OutItemCategory = 0;

	if (mm::OneOf(InTaskInfo.TaskType, GfQuestTaskType_Collect, GfQuestTaskType_UseItem))
	{
		OutCount = GetCollectUseCount(InTaskInfo);
		OutMax = GetCollectUseLimit(InTaskInfo);
		OutItemId = GetCollectUseItem(InTaskInfo);
		OutItemCategory = GetCollectUseItemCategory(InTaskInfo);

		return true;
	}
	else if (InTaskInfo.TaskType == GfQuestTaskType_Battle)
	{
		OutCount = GetSuppressCount(InTaskInfo);
		OutMax = GetSuppressLimit(InTaskInfo);

		return true;
	}
	else if (InTaskInfo.TaskType == GfQuestTaskType_Condition)
	{
		uint32 FlagSize;
		uint32 FlagIndex;
		uint32 FlagMin;
		uint32 FlagMax;

		if (GetGenericFlagInfo(InTaskInfo, FlagSize, FlagIndex, FlagMin, FlagMax))
		{
			OutCount = GfDataFlags::GetSize(FlagSize, FlagIndex);
			OutMax = FlagMax;

			return true;
		}
	}

	return false;
}

bool GfQuestTaskUtil::IsHideUI(const GfQuestTaskInfo& InTaskInfo)
{
	return GfQuestListAcc::IsTaskHideUI(InTaskInfo.PurposeId, InTaskInfo.TaskIndex);
}

bool GfQuestTaskUtil::IsEnableCondition(const GfQuestTaskInfo& InTaskInfo)
{
	uint32 ConditionId = GfQuestListAcc::GetTaskConditionId(InTaskInfo.PurposeId, InTaskInfo.TaskIndex);

	if (not ConditionId)
	{
		return true;
	}

	if (InTaskInfo.QuestHandle.Id == 2020)
	{
		return GfGameCondition::IsConditionWithMap(ConditionId, GfMapId_Gula);
	}
	else
	{
		return GfGameCondition::IsCondition(ConditionId);
	}
}

uint32 GfQuestTaskUtil::GetCollectUseCount(const GfQuestTaskInfo& InTaskInfo)
{
	if (GfQuestUtil::IsAchievementQuest(InTaskInfo.QuestHandle))
	{
		if (GfBladeAchievementQuestData* AchievementQuestData = GfDataQuest::GetAchievementQuestData(InTaskInfo.QuestHandle))
		{
			return GfDataAchievement::GetQuestCount(*AchievementQuestData);
		}
	}
	else
	{
		uint32 FlagIndex = GetCollectUseFlagIndex(InTaskInfo);

		return GfDataFlags::Get(GfFlag8_QuestCollectUseCount_Start, FlagIndex);
	}

	return 0;
}

uint32 GfQuestTaskUtil::GetCollectUseLimit(const GfQuestTaskInfo& InTaskInfo)
{
	if (GfQuestUtil::IsAchievementQuest(InTaskInfo.QuestHandle))
	{
		if (GfBladeAchievementQuestData* AchievementQuestData = GfDataQuest::GetAchievementQuestData(InTaskInfo.QuestHandle))
		{
			return GfDataAchievement::GetQuestMax(*AchievementQuestData);
		}
	}
	else
	{
		switch (InTaskInfo.TaskType)
		{
			case GfQuestTaskType_Collect:
				return FLD_QuestCollect_Count(InTaskInfo.TaskId);
			case GfQuestTaskType_UseItem:
				return FLD_QuestUse_ItemNumber(InTaskInfo.TaskId);
		}
	}

	return 0;
}

uint32 GfQuestTaskUtil::GetCollectUseItem(const GfQuestTaskInfo& InTaskInfo)
{
	switch (InTaskInfo.TaskType)
	{
		case GfQuestTaskType_Collect:
			return FLD_QuestCollect_ItemID(InTaskInfo.TaskId);
		case GfQuestTaskType_UseItem:
			return FLD_QuestUse_ItemID(InTaskInfo.TaskId);
	}

	return 0;
}

uint32 GfQuestTaskUtil::GetCollectUseItemCategory(const GfQuestTaskInfo& InTaskInfo)
{
	switch (InTaskInfo.TaskType)
	{
		case GfQuestTaskType_Collect:
			return FLD_QuestCollect_Category(InTaskInfo.TaskId);
		case GfQuestTaskType_UseItem:
			return FLD_QuestUse_Category(InTaskInfo.TaskId);
	}

	return 0;
}

uint32 GfQuestTaskUtil::GetCollectUseFlagIndex(const GfQuestTaskInfo& InTaskInfo)
{
	return GfQuestListAcc::GetCollectUseFlagIndex(InTaskInfo.QuestHandle, InTaskInfo.TaskIndex);
}

uint32 GfQuestTaskUtil::GetSuppressCount(const GfQuestTaskInfo& InTaskInfo)
{
	if (GfQuestUtil::IsAchievementQuest(InTaskInfo.QuestHandle))
	{
		if (GfBladeAchievementQuestData* AchievementQuestData = GfDataQuest::GetAchievementQuestData(InTaskInfo.QuestHandle))
		{
			return GfDataAchievement::GetQuestCount(*AchievementQuestData);
		}
	}
	else
	{
		return GfDataFlags::GetSize(8, FLD_QuestBattle_CountFlag(InTaskInfo.TaskId));
	}

	return 0;
}

uint32 GfQuestTaskUtil::GetSuppressLimit(const GfQuestTaskInfo& InTaskInfo)
{
	if (GfQuestUtil::IsAchievementQuest(InTaskInfo.QuestHandle))
	{
		if (GfBladeAchievementQuestData* AchievementQuestData = GfDataQuest::GetAchievementQuestData(InTaskInfo.QuestHandle))
		{
			return GfDataAchievement::GetQuestMax(*AchievementQuestData);
		}
	}
	else
	{
		return FLD_QuestBattle_Count(InTaskInfo.TaskId);
	}

	return 0;
}

bool GfQuestTaskUtil::GetGenericFlagInfo(const GfQuestTaskInfo& InTaskInfo, uint32& OutSize, uint32& OutIndex, uint32& OutMin, uint32& OutMax)
{
	if (InTaskInfo.TaskType != GfQuestTaskType_Condition)
	{
		return false;
	}

	uint32 ConditionId = FLD_QuestCondition_ConditionID(InTaskInfo.TaskId);

	if (not ConditionId)
	{
		return false;
	}

	for (uint32 i = 0; i < FLD_ConditionList_ConditionType_COUNT; ++i)
	{
		if (FLD_ConditionList_ConditionType(ConditionId, i) == GfCondType_Flag)
		{
			uint32 FlagConditionId = FLD_ConditionList_Condition(ConditionId, i);

			if (not FlagConditionId)
			{
				break;
			}

			uint32 FlagSize = FLD_ConditionFlag_FlagType(FlagConditionId);
			uint32 FlagIndex = FLD_ConditionFlag_FlagID(FlagConditionId);
			bool bValid = false;

			if (FlagSize == 8)
			{
				bValid = (FlagIndex - (GfFlag8_Generic_Start + 1)) < 1500;
			}
			else if (FlagSize == 16)
			{
				bValid = (FlagIndex - (GfFlag16_Generic_Start + 1)) < 10;
			}

			if (bValid)
			{
				OutSize = FlagSize;
				OutIndex = FlagIndex;
				OutMin = FLD_ConditionFlag_FlagMin(FlagConditionId);
				OutMax = FLD_ConditionFlag_FlagMax(FlagConditionId);

				return true;
			}
		}
	}

	return false;
}

static bool GetConditionWeatherType(const GfQuestTaskInfo& InTaskInfo, uint32 InConditionId, GfWeatherType& OutWeatherType)
{
	if (not InConditionId)
	{
		return false;
	}

	uint32 MapId = 0;

	switch (InTaskInfo.TaskType)
	{
		case GfQuestTaskType_Collect:
			MapId = FLD_QuestCollect_MapID(InTaskInfo.TaskId);
			break;
		case GfQuestTaskType_Reach:
			MapId = FLD_QuestReach_MapID(InTaskInfo.TaskId);
			break;
		case GfQuestTaskType_Talk:
			MapId = FLD_QuestTalk_MapID(InTaskInfo.TaskId);
			break;
		case GfQuestTaskType_Condition:
			MapId = FLD_QuestCondition_MapID(InTaskInfo.TaskId);
			break;
	}

	if (not MapId)
	{
		return false;
	}

	for (uint32 i = 0; i < FLD_ConditionList_ConditionType_COUNT; ++i)
	{
		if (FLD_ConditionList_ConditionType(InConditionId, i) == GfCondType_Env)
		{
			if (uint32 EnvConditionId = FLD_ConditionList_Condition(InConditionId, i))
			{
				if (uint32 Weather = FLD_ConditionEnv_Weather(EnvConditionId))
				{
					GfWeatherPreset WeatherPreset = (GfWeatherPreset)(mm::Bit::Ctz(Weather) + 1);

					if (WeatherPreset == GfWeatherPreset_Default)
					{
						OutWeatherType = GfWeatherType_None;

						return true;
					}
					else
					{
						OutWeatherType = GfDataMap::GetWeatherType(MapId, WeatherPreset);

						return true;
					}
				}
			}
		}
	}

	return false;
}

bool GfQuestTaskUtil::GetWeatherType(GfWeatherType& OutWeatherType, const GfQuestTaskInfo& InTaskInfo)
{
	uint32 ConditionId = GfQuestListAcc::GetTaskConditionId(InTaskInfo.PurposeId, InTaskInfo.TaskIndex);

	if (GetConditionWeatherType(InTaskInfo, ConditionId, OutWeatherType))
	{
		return true;
	}

	if (InTaskInfo.TaskType == GfQuestTaskType_Condition)
	{
		if (GetConditionWeatherType(InTaskInfo, FLD_QuestCondition_ConditionID(InTaskInfo.TaskId), OutWeatherType))
		{
			return true;
		}
	}

	return false;
}

static bool GetConditionTimeRange(uint32 InConditionId, GfTimeRange& OutTimeRange)
{
	if (not InConditionId)
	{
		return false;
	}

	for (uint32 i = 0; i < FLD_ConditionList_ConditionType_COUNT; ++i)
	{
		if (FLD_ConditionList_ConditionType(InConditionId, i) == GfCondType_Env)
		{
			if (uint32 EnvConditionId = FLD_ConditionList_Condition(InConditionId, i))
			{
				if (uint32 TimeRange = FLD_ConditionEnv_TimeRange(EnvConditionId))
				{
					OutTimeRange = (GfTimeRange)mm::Bit::Ctz(TimeRange);

					return true;
				}
			}
		}
	}

	return false;
}

bool GfQuestTaskUtil::GetTimeRange(GfTimeRange& OutTimeRange, const GfQuestTaskInfo& InTaskInfo)
{
	uint32 ConditionId = GfQuestListAcc::GetTaskConditionId(InTaskInfo.PurposeId, InTaskInfo.TaskIndex);

	if (GetConditionTimeRange(ConditionId, OutTimeRange))
	{
		return true;
	}

	if (InTaskInfo.TaskType == GfQuestTaskType_Condition)
	{
		if (GetConditionTimeRange(FLD_QuestCondition_ConditionID(InTaskInfo.TaskId), OutTimeRange))
		{
			return true;
		}
	}

	return false;
}

bool GfQuestTaskUtil::GetRequiredCharacters(mm::InlineVector<uint16, 3>& OutCharIds, const GfQuestTaskInfo& InTaskInfo)
{
	OutCharIds.Clear();

	uint32 ConditionId = GfDataQuest::GetTaskConditionId(InTaskInfo.QuestHandle, InTaskInfo.TaskIndex);

	if (not ConditionId)
	{
		return false;
	}

	for (uint32 i = 0; i < FLD_ConditionList_ConditionType_COUNT; ++i)
	{
		if (FLD_ConditionList_ConditionType(ConditionId, i) == GfCondType_Party)
		{
			if (uint32 PartyConditionId = FLD_ConditionList_Condition(ConditionId, i))
			{
				if (FLD_ConditionPT_Category(PartyConditionId) == 0)
				{
					for (uint32 j = 0; j < FLD_ConditionPT_PCID_COUNT; ++j)
					{
						if (uint32 CharId = FLD_ConditionPT_PCID(PartyConditionId, j))
						{
							OutCharIds.Add(CharId);
						}
					}
				}
			}
		}
	}

	return not OutCharIds.IsEmpty();
}

bool GfQuestTaskUtil::IsExistActivateEnemy(const GfQuestTaskInfo& InTaskInfo)
{
	for (GfObjHandle ObjHandle : *GfGameObjManager::GetObjList(GfObjType_Enemy))
	{
		GfObjSetup* ObjSetup = GfObjUtil::GetSetup(ObjHandle);

		if (ObjSetup and GfObjUseIsEvent(ObjSetup->Use))
		{
			continue;
		}

		GfDataObjAcc DataAcc(ObjHandle);
		uint32 EnemyId = DataAcc.GetId();

		if (not EnemyId)
		{
			continue;
		}

		if (uint32 TaskEnemyId = FLD_QuestBattle_EnemyID(InTaskInfo.TaskId))
		{
			if (TaskEnemyId != EnemyId)
			{
				continue;
			}
		}
		else if (not GfQuestUtil::IsEnemyGroup(FLD_QuestBattle_EnemyGroupID(InTaskInfo.TaskId), EnemyId))
		{
			continue;
		}

		if (DataAcc.GetHp() != 0)
		{
			return true;
		}
	}

	return false;
}
