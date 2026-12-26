#include "GfQuestUtil.h"

#include "GfBdat_FLD_ConditionFlag.h"
#include "GfBdat_FLD_ConditionIdea.h"
#include "GfBdat_FLD_ConditionList.h"
#include "GfBdat_FLD_EnemyGroup.h"
#include "GfBdat_FLD_QuestBattle.h"
#include "GfBdat_FLD_QuestCondition.h"
#include "GfBdat_FLD_QuestFieldSkillCount.h"
#include "GfBdat_FLD_QuestGimmick.h"
#include "GfBdat_FLD_QuestReward.h"
#include "GfBdat_FLD_QuestTalk.h"
#include "GfBdat_FLD_QuestTalkDummyGroup.h"
#include "GfBdat_FLD_QuestUse.h"
#include "GfBdat_RSC_En.h"
#include "GfDataAchievement.h"
#include "GfDataBlade.h"
#include "GfDataEnemy.h"
#include "GfDataFlags.h"
#include "GfDataItem.h"
#include "GfDataManager.h"
#include "GfDataMap.h"
#include "GfDataQuest.h"
#include "GfGameBladeKizunaRing.h"
#include "GfGameCondition.h"
#include "GfGameManager.h"
#include "GfItemUtil.h"
#include "GfQuestListAcc.h"
#include "GfQuestManager.h"
#include "GfQuestTaskUtil.h"
#include "GfSaveData.h"
#include "GfSmallComAddCoin.h"
#include "GfSmallComAddDevelop.h"
#include "GfSmallComAddExp.h"
#include "GfSmallComAddIdea.h"
#include "GfSmallComAddItem.h"
#include "GfSmallComAddMercenaryPoint.h"
#include "GfSmallComAddMoney.h"
#include "GfSmallComAddSp.h"
#include "GfSmallComAddTrust.h"

#include "bdat/Sheet.h"

#include "gmk/ObjTreasureBox.h"
#include "gmk/Util.h"

GfQuestHandle GfQuestUtil::MakeHandle(uint16 InQuestId, uint16 InAchievementIndex)
{
	GfQuestHandle QuestHandle;

	QuestHandle.Id = InQuestId;
	QuestHandle.AchievementIndex = InAchievementIndex;

	return QuestHandle;
}

bool GfQuestUtil::IsParent(GfQuestHandle InQuestHandle)
{
	return not GfDataQuest::GetParentQuest(InQuestHandle);
}

bool GfQuestUtil::IsNotOrder(GfQuestHandle InQuestHandle)
{
	return GetState(InQuestHandle) == GfQuestState_NotOrder;
}

bool GfQuestUtil::IsOrder(GfQuestHandle InQuestHandle)
{
	return GetState(InQuestHandle) == GfQuestState_Order;
}

bool GfQuestUtil::IsComplete(GfQuestHandle InQuestHandle)
{
	return GetState(InQuestHandle) >= GfQuestState_CompleteA;
}

bool GfQuestUtil::IsDispUI(GfQuestHandle InQuestHandle)
{
	return GfQuestListAcc::IsDispUI(InQuestHandle);
}

bool GfQuestUtil::IsScenario(GfQuestHandle InQuestHandle)
{
	return GfDataQuest::GetParentQuestCategory(InQuestHandle) == GfQuestCategory_Scenario;
}

bool GfQuestUtil::IsAchievementQuest(GfQuestHandle InQuestHandle)
{
	return InQuestHandle.AchievementIndex != 0;
}

bool GfQuestUtil::IsReduceHpObj(GfObjHandle InObjHandle)
{
	if (GfQuestHandle CurrentQuestHandle = GfQuestManager::GetProgressCurrentQuest())
	{
		return GfQuestTaskUtil::IsReduceHpObj(CurrentQuestHandle, InObjHandle);
	}

	return false;
}

uint32 GfQuestUtil::GetFlag2Index(GfQuestHandle InQuestHandle)
{
	if (IsAchievementQuest(InQuestHandle))
	{
		if (IsParent(InQuestHandle))
		{
			if (InQuestHandle.AchievementIndex > 15000)
			{
				return GfFlag2_AchievementQuestParentEx_Start + (InQuestHandle.AchievementIndex - 15000);
			}
			else
			{
				return GfFlag2_AchievementQuestParent_Start + InQuestHandle.AchievementIndex;
			}
		}
		else
		{
			if (InQuestHandle.AchievementIndex > 15000)
			{
				return GfFlag2_AchievementQuestChildEx_Start + (InQuestHandle.AchievementIndex - 15000);
			}
			else
			{
				return GfFlag2_AchievementQuestChild_Start + InQuestHandle.AchievementIndex;
			}
		}
	}
	else
	{
		if (IsParent(InQuestHandle))
		{
			return GfDataQuest::GetParentFlagIndex(InQuestHandle);
		}
		else
		{
			return GfDataQuest::GetChildFlagIndex(InQuestHandle);
		}
	}
}

GfQuestHandle GfQuestUtil::GetParent(GfQuestHandle InQuestHandle)
{
	if (GfQuestHandle ParentQuestHandle = GfDataQuest::GetParentQuest(InQuestHandle))
	{
		return ParentQuestHandle;
	}

	return InQuestHandle;
}

GfQuestHandle GfQuestUtil::GetChild(GfQuestHandle InQuestHandle)
{
	if (not IsParent(InQuestHandle) and GetState(InQuestHandle) == GfQuestState_CompleteB)
	{
		if (GfQuestHandle NextQuestHandle = GfDataQuest::GetNextQuestB(InQuestHandle))
		{
			return NextQuestHandle;
		}
	}

	return GfDataQuest::GetNextQuestA(InQuestHandle);
}

GfQuestHandle GfQuestUtil::GetProgressQuest(GfQuestHandle InQuestHandle)
{
	if (not InQuestHandle)
	{
		return InQuestHandle;
	}

	InQuestHandle = GetParent(InQuestHandle);

	if (IsOrder(InQuestHandle))
	{
		GfQuestHandle CurQuestHandle = GfDataQuest::GetNextQuestA(InQuestHandle);

		while (GfDataQuest::GetParentQuest(CurQuestHandle) == InQuestHandle)
		{
			if (IsOrder(CurQuestHandle))
			{
				return CurQuestHandle;
			}

			GfQuestHandle NextQuestHandle = GfDataQuest::GetNextQuestA(CurQuestHandle);

			if (not NextQuestHandle or IsNotOrder(NextQuestHandle))
			{
				NextQuestHandle = GfDataQuest::GetNextQuestB(CurQuestHandle);
			}

			CurQuestHandle = NextQuestHandle;
		}
	}

	return GfQuestHandle();
}

uint32 GfQuestUtil::GetTaskCount(GfQuestHandle InQuestHandle)
{
	if (IsParent(InQuestHandle))
	{
		InQuestHandle = GfQuestUtil::GetProgressQuest(InQuestHandle);
	}

	uint32 Count = 0;

	for (uint32 i = 0; i < GF_QUEST_TASK_MAX; ++i)
	{
		GfQuestTaskInfo TaskInfo = GfQuestTaskUtil::GetInfo(InQuestHandle, i);

		if (TaskInfo.TaskId)
		{
			Count++;
		}
	}

	return Count;
}

static void GetClearChildQuestRecursive(uint32& InOutCount, GfQuestHandle InQuestHandle)
{
	if (GfQuestUtil::GetState(InQuestHandle) >= GfQuestState_CompleteA)
	{
		InOutCount++;

		if (GfQuestHandle NextQuestHandle = GfDataQuest::GetNextQuestA(InQuestHandle))
		{
			GetClearChildQuestRecursive(InOutCount, NextQuestHandle);
		}

		if (GfQuestHandle NextQuestHandle = GfDataQuest::GetNextQuestB(InQuestHandle))
		{
			GetClearChildQuestRecursive(InOutCount, NextQuestHandle);
		}
	}
}

uint32 GfQuestUtil::GetCompleteChildQuestCount(GfQuestHandle InQuestHandle)
{
	if (not IsParent(InQuestHandle))
	{
		return 0;
	}

	uint32 Count = 0;

	GetClearChildQuestRecursive(Count, GfDataQuest::GetNextQuestA(InQuestHandle));

	return Count;
}

void GfQuestUtil::SetState(GfQuestHandle InQuestHandle, GfQuestState InState)
{
	GfQuestState PrevState = GetState(InQuestHandle);

	GfDataFlags::SetSize(2, GetFlag2Index(InQuestHandle), InState);

	if (InState >= GfQuestState_CompleteA)
	{
		if (IsParent(InQuestHandle))
		{
			GfQuestManager::AddCompleteQuest(InQuestHandle);
		}
	}

	GfQuestManager::EventChangeQuestState(InQuestHandle, PrevState, InState);
}

GfQuestState GfQuestUtil::GetState(GfQuestHandle InQuestHandle)
{
	if (not InQuestHandle)
	{
		return GfQuestState_NotOrder;
	}

	return (GfQuestState)GfDataFlags::GetSize(2, GetFlag2Index(InQuestHandle));
}

GfQuestState GfQuestUtil::GetState(const GfGameData& InGameData, GfQuestHandle InQuestHandle)
{
	if (not InQuestHandle)
	{
		return GfQuestState_NotOrder;
	}

	return (GfQuestState)GfDataFlags::GetSize(InGameData.Flags, 2, GetFlag2Index(InQuestHandle));
}

void GfQuestUtil::IncreaseFieldSkillTask(uint32 InBladeId, uint32 InFieldSkillId)
{
	for (uint32 i = 0; i < GF_BLADE_ACHIEV_LINE_MAX; ++i)
	{
		GfBladeAchievementData& Column = GfDataBlade::GetAchievementData(InBladeId, i);

		if (not Column.SetId)
		{
			continue;
		}

		for (GfBladeAchievementQuestData& Quest : Column.Quests)
		{
			if (Quest.TaskType != GfQuestTaskType_FieldSkill or not IsOrder(Quest.QuestHandle) or GfDataAchievement::IsQuestCountComplete(Quest))
			{
				continue;
			}

			GfQuestTaskInfo TaskInfo = GfQuestTaskUtil::GetInfo(GfDataQuest::GetNextQuestA(Quest.QuestHandle));

			if (FLD_QuestFieldSkillCount_FieldSkillID(TaskInfo.TaskId) == InFieldSkillId)
			{
				GfDataAchievement::IncreaseQuestCount(Quest, 1);
				GfQuestManager::UpdateQuestTask(Quest.QuestHandle);

				return;
			}
		}
	}
}

void GfQuestUtil::AddTaskGenericCount(uint32 InPurposeId, uint32 InTaskIndex, uint32 InCount)
{
	if (not InPurposeId)
	{
		return;
	}

	GfQuestTaskInfo TaskInfo = GfQuestTaskUtil::GetInfo(GfQuestHandle(), InTaskIndex, InPurposeId);

	uint32 FlagSize;
	uint32 FlagIndex;
	uint32 FlagMin;
	uint32 FlagMax;

	if (not GfQuestTaskUtil::GetGenericFlagInfo(TaskInfo, FlagSize, FlagIndex, FlagMin, FlagMax))
	{
		return;
	}

	uint32 Count = GfDataFlags::GetSize(FlagSize, FlagIndex);

	if (Count == FlagMax)
	{
		return;
	}

	uint32 NewCount = mm::Math::Min(Count + InCount, FlagMax);

	if (NewCount == Count)
	{
		return;
	}

	GfDataFlags::SetSize(FlagSize, FlagIndex, NewCount);

	TaskInfo.QuestHandle = GfQuestManager::GetOrderQuestByPurposeId(InPurposeId);

	GfQuestManager::EventChangeTaskState(TaskInfo);
}

bool GfQuestUtil::GetDispCount(uint32& OutCount, uint32& OutMax, const GfBladeAchievementQuestData& InAchievementQuestData)
{
	OutMax = GfDataAchievement::GetQuestMax(InAchievementQuestData);
	OutCount = mm::Math::Min(GfDataAchievement::GetQuestCount(InAchievementQuestData), OutMax);

	if (not InAchievementQuestData.QuestHandle and not InAchievementQuestData.StatsId)
	{
		return false;
	}

	bool bLevelComplete = GfGameBladeKizunaRing::IsCompleteLevel(InAchievementQuestData);

	if (mm::OneOf(InAchievementQuestData.TaskType, GfQuestTaskType_Reach, GfQuestTaskType_Talk))
	{
		return false;
	}

	if (InAchievementQuestData.TaskType == GfQuestTaskType_Condition)
	{
		uint32 TaskId = GfDataQuest::GetTaskId(GfDataQuest::GetNextQuestA(InAchievementQuestData.QuestHandle), 0);
		uint32 ConditionId = FLD_QuestCondition_ConditionID(TaskId);
		uint32 ConditionCount = 0;

		for (uint32 i = 0; i < FLD_ConditionList_ConditionType_COUNT; ++i)
		{
			if (FLD_ConditionList_ConditionType(ConditionId, i) != GfCondType_None)
			{
				ConditionCount++;
			}
		}

		bool bDisp = false;

		if (ConditionCount <= 1)
		{
			uint32 ConditionType = FLD_ConditionList_ConditionType(ConditionId, 0);
			uint32 ConditionTableId = FLD_ConditionList_Condition(ConditionId, 0);

			if (ConditionType == GfCondType_Flag)
			{
				uint32 FlagSize = FLD_ConditionFlag_FlagType(ConditionTableId);
				uint32 FlagIndex = FLD_ConditionFlag_FlagID(ConditionTableId);

				if ((FlagSize != 1 or (FlagIndex - (GfFlag1_Town_Start + 1)) >= 1000)
					and (FlagSize != 2 or (FlagIndex - (GfFlag2_Kizuna_Start + 2)) >= 100)
					and (FlagSize != 4 or (FlagIndex - (GfFlag4_MercenariesMissionState + 1)) >= 500))
				{
					OutCount = GfDataFlags::GetSize(FlagSize, FlagIndex);
					OutMax = FLD_ConditionFlag_FlagMin(ConditionTableId);

					bDisp = true;
				}
			}
			else if (ConditionType == GfCondType_Idea)
			{
				OutCount = GfDataBlade::GetTrustPoint(InAchievementQuestData.BladeId);
				OutMax = FLD_ConditionIdea_TrustPoint(ConditionTableId);

				bDisp = true;
			}
		}

		if (OutCount > OutMax or not bLevelComplete)
		{
			OutCount = bLevelComplete ? OutMax : 0;
		}

		return bDisp;
	}
	else if (InAchievementQuestData.TaskType == GfQuestTaskType_FieldSkill)
	{
		uint32 TaskId = GfDataQuest::GetTaskId(GfDataQuest::GetNextQuestA(InAchievementQuestData.QuestHandle), 0);
		uint32 FieldSkillCount = FLD_QuestFieldSkillCount_Count(TaskId);

		OutMax = FieldSkillCount;

		if (OutCount > OutMax or not bLevelComplete)
		{
			OutCount = bLevelComplete ? OutMax : 0;
		}
	}

	return true;
}

bool GfQuestUtil::GetResultIdea(GfIdea& OutIdea, uint32& OutValue, uint32 InBladeId, uint32 InLine, uint32 InLevel)
{
	const GfBladeAchievementData& AchievementData = GfDataBlade::GetAchievementData(InBladeId, InLine);

	if (not AchievementData.SetId)
	{
		return false;
	}

	GfQuestReward Reward;

	if (not GfQuestManager::GetReward(Reward, AchievementData.Quests[InLevel - 1].QuestHandle, true))
	{
		return false;
	}

	OutValue = Reward.IdeaValue;

	if (OutValue == 0)
	{
		return false;
	}

	OutIdea = Reward.Idea;

	return true;
}

bool GfQuestUtil::GetReward(GfQuestReward& OutReward, uint32 InRewardId, bool bInNoPrecious)
{
	OutReward = GfQuestReward();

	if (not InRewardId)
	{
		return false;
	}

	OutReward.Money = FLD_QuestReward_Gold(InRewardId);
	OutReward.Coin = FLD_QuestReward_Coin(InRewardId);
	OutReward.Sp = FLD_QuestReward_Sp(InRewardId);
	OutReward.Exp = FLD_QuestReward_EXP(InRewardId);
	OutReward.DevelopPoints = FLD_QuestReward_DevelopPoint(InRewardId);
	OutReward.DevelopZoneId = GfDataMap::GetDevelopZoneId(FLD_QuestReward_DevelopZone(InRewardId));
	OutReward.TrustPoints = FLD_QuestReward_TrustPoint(InRewardId);
	OutReward.MercenaryPoints = FLD_QuestReward_MercenariesPoint(InRewardId);
	OutReward.Idea = (GfIdea)FLD_QuestReward_IdeaCategory(InRewardId);
	OutReward.IdeaValue = FLD_QuestReward_IdeaValue(InRewardId);

	for (uint32 i = 0; i < GF_QUEST_REWARD_ITEM_MAX; ++i)
	{
		if (uint8 ItemAmount = FLD_QuestReward_ItemNumber(InRewardId, i))
		{
			uint16 ItemId = FLD_QuestReward_ItemID(InRewardId, i);

			if (not bInNoPrecious or not GfItemUtil::IsPrecious(ItemId))
			{
				OutReward.ItemIds[i] = ItemId;
				OutReward.ItemAmounts[i] = ItemAmount;
			}
		}
	}

	return true;
}

void GfQuestUtil::ExecReward(const GfQuestReward& InReward)
{
	GfSmallComAddMoney::Create(InReward.Money);
	GfSmallComAddCoin::Create(InReward.Coin);
	GfSmallComAddSp::Create(InReward.Sp);
	GfSmallComAddExp::CreateInnExp(InReward.Exp);
	GfSmallComAddDevelop::Create(InReward.DevelopZoneId, InReward.DevelopPoints);
	GfSmallComAddTrust::Create(InReward.BladeId, InReward.TrustPoints);
	GfSmallComAddMercenaryPoint::Create(InReward.MercenaryPoints);

	for (uint32 i = 0; i < GF_QUEST_REWARD_ITEM_MAX; ++i)
	{
		GfSmallComAddItem::Create(InReward.ItemIds[i], InReward.ItemAmounts[i]);
	}

	if (InReward.BladeId)
	{
		GfSmallComAddIdea::Create(GfDataBlade::GetCreatorDriverId(InReward.BladeId), InReward.Idea, InReward.IdeaValue);
	}
	else
	{
		GfSmallComAddIdea::Create(InReward.Idea, InReward.IdeaValue);
	}
}

ui::Str GfQuestUtil::GetTitleText(GfQuestHandle InQuestHandle)
{
	if (not InQuestHandle)
	{
		InQuestHandle = GfQuestManager::GetProgressCurrentQuest();
	}

	InQuestHandle = GetParent(InQuestHandle);

	return GfDataQuest::GetTitleText(InQuestHandle);
}

ui::Str GfQuestUtil::GetSummaryText(GfQuestHandle InQuestHandle)
{
	if (not InQuestHandle)
	{
		InQuestHandle = GfQuestManager::GetProgressCurrentQuest();
	}

	InQuestHandle = GetParent(InQuestHandle);

	return GfDataQuest::GetSummaryText(InQuestHandle);
}

ui::Str GfQuestUtil::GetResultText(GfQuestHandle InQuestHandle)
{
	if (not InQuestHandle)
	{
		InQuestHandle = GfQuestManager::GetLastCompleteQuest();
	}

	InQuestHandle = GetParent(InQuestHandle);

	if (not IsComplete(InQuestHandle))
	{
		return ui::Str();
	}

	GfQuestState QuestState = GetState(InQuestHandle);

	if (QuestState == GfQuestState_CompleteA)
	{
		return GfDataQuest::GetResultTextA(InQuestHandle);
	}
	else if (QuestState == GfQuestState_CompleteB)
	{
		return GfDataQuest::GetResultTextB(InQuestHandle);
	}
	else
	{
		return ui::Str();
	}
}

GfQuestHandle GfQuestUtil::GetLastOrderParentQuest()
{
	GfGameData& GameData = GfDataManager::GetGameData();

	if (GameData.OrderParentQuestCount > 0)
	{
		return GameData.OrderParentQuestHandles[GameData.OrderParentQuestCount - 1];
	}

	return GfQuestHandle();
}

GfQuestHandle GfQuestUtil::GetLastOrderCategoryQuest(GfQuestCategory InCategory)
{
	GfGameData& GameData = GfDataManager::GetGameData();

	for (int32 i = GameData.OrderParentQuestCount - 1; i >= 0; --i)
	{
		if (InCategory == GfDataQuest::GetQuestCategory(GameData.OrderParentQuestHandles[i]))
		{
			return GameData.OrderParentQuestHandles[i];
		}
	}

	return GfQuestHandle();
}

GfQuestHandle GfQuestUtil::GetLastOrderInvalidCategoryQuest(GfQuestCategory InCategory)
{
	GfGameData& GameData = GfDataManager::GetGameData();

	for (int32 i = GameData.OrderParentQuestCount - 1; i >= 0; --i)
	{
		if (InCategory != GfDataQuest::GetParentQuestCategory(GameData.OrderParentQuestHandles[i]))
		{
			return GameData.OrderParentQuestHandles[i];
		}
	}

	return GfQuestHandle();
}

void GfQuestUtil::AddOrderParentQuest(GfQuestHandle InQuestHandle)
{
	RemoveOrderParentQuest(InQuestHandle);

	GfGameData& GameData = GfDataManager::GetGameData();

	if (GameData.OrderParentQuestCount < mm::CountOf(GameData.OrderParentQuestHandles))
	{
		GameData.OrderParentQuestHandles[GameData.OrderParentQuestCount++] = InQuestHandle;
	}
}

void GfQuestUtil::RemoveOrderParentQuest(GfQuestHandle InQuestHandle)
{
	GfGameData& GameData = GfDataManager::GetGameData();

	for (uint32 i = 0; i < GameData.OrderParentQuestCount; ++i)
	{
		if (GameData.OrderParentQuestHandles[i] == InQuestHandle)
		{
			for (uint32 j = i + 1; j < GameData.OrderParentQuestCount; ++j)
			{
				GameData.OrderParentQuestHandles[j - 1] = GameData.OrderParentQuestHandles[j];
			}

			GameData.OrderParentQuestHandles[--GameData.OrderParentQuestCount] = GfQuestHandle();

			break;
		}
	}
}

void GfQuestUtil::ClearOrderParentQuest()
{
	GfDataManager::GetGameData().OrderParentQuestCount = 0;
}

void GfQuestUtil::RewardCompleteItem(GfQuestHandle InQuestHandle)
{
	uint32 UseId = GfQuestListAcc::GetItemLost(InQuestHandle);

	if (not UseId)
	{
		return;
	}

	uint32 ItemId = FLD_QuestUse_ItemID(UseId);
	GfItemType ItemType = (GfItemType)FLD_QuestUse_Category(UseId);
	uint32 ItemCount = FLD_QuestUse_ItemNumber(UseId);

	if (ItemId)
	{
		GfItemUtil::DecItemBox(ItemId, ItemCount);

		if (GfDataItem::IsNoMultiple(ItemId) and not GfItemUtil::GetBoxItemCount(ItemId))
		{
			GfDataItem::SetNoMultiple(ItemId, false);
		}
	}
	else if (ItemType != GfItemType_None)
	{
		uint32 FirstItemId;
		uint32 LastItemId;

		if (not GfDataItem::GetItemIdRange(FirstItemId, LastItemId, ItemType))
		{
			return;
		}

		for (uint32 i = 0; i < ItemCount; ++i)
		{
			uint32 SelectedItemId = FirstItemId;
			uint32 SelectedItemCount = GfItemUtil::GetBoxItemCount(FirstItemId);

			for (uint32 j = FirstItemId + 1; j <= LastItemId; ++j)
			{
				uint32 Count = GfItemUtil::GetBoxItemCount(j);

				if (Count >= SelectedItemCount)
				{
					SelectedItemId = j;
					SelectedItemCount = Count;
				}
			}

			if (SelectedItemCount == 0)
			{
				break;
			}

			GfItemUtil::DecItemBox(SelectedItemId, 1);
		}
	}
}

uint32 GfQuestUtil::GetTalkNpcTaskIndex(GfQuestHandle InQuestHandle, uint32 InMapId, uint32 InNpcId)
{
	for (uint32 i = 0; i < GF_QUEST_TASK_MAX; ++i)
	{
		GfQuestTaskInfo TaskInfo = GfQuestTaskUtil::GetInfo(InQuestHandle, i);

		if (TaskInfo.TaskType == GfQuestTaskType_Talk and FLD_QuestTalk_MapID(TaskInfo.TaskId) == InMapId and FLD_QuestTalk_NpcID(TaskInfo.TaskId) == InNpcId)
		{
			return i;
		}
	}

	return NO_INDEX;
}

void GfQuestUtil::FinishTalkNpc(uint32 InMapId, uint32 InNpcId, GfQuestHandle InExcludeQuestHandle)
{
	if (not InNpcId)
	{
		return;
	}

	uint32 QuestCount = GfQuestManager::GetOrderAllQuestCount();

	for (uint32 i = 0; i < QuestCount; ++i)
	{
		GfQuestHandle QuestHandle = GfQuestManager::GetOrderAllQuest(i);

		if (QuestHandle != InExcludeQuestHandle)
		{
			for (uint32 j = 0; j < GF_QUEST_TASK_MAX; ++j)
			{
				GfQuestTaskInfo TaskInfo = GfQuestTaskUtil::GetInfo(QuestHandle, j);

				if (TaskInfo.TaskType == GfQuestTaskType_Talk and FLD_QuestTalk_MapID(TaskInfo.TaskId) == InMapId and FLD_QuestTalk_NpcID(TaskInfo.TaskId) == InNpcId)
				{
					GfQuestTaskUtil::CompleteTalkTask(TaskInfo.TaskId, InExcludeQuestHandle);

					break;
				}
			}
		}
	}

	for (uint32 i = 0; i < QuestCount; ++i)
	{
		GfQuestHandle QuestHandle = GfQuestManager::GetOrderAllQuest(i);

		if (QuestHandle != InExcludeQuestHandle)
		{
			for (uint32 j = 0; j < GF_QUEST_TASK_MAX; ++j)
			{
				GfQuestTaskInfo TaskInfo = GfQuestTaskUtil::GetInfo(QuestHandle, j);

				if (TaskInfo.TaskType == GfQuestTaskType_Talk and FLD_QuestTalk_MapID(TaskInfo.TaskId) == InMapId)
				{
					if (uint32 DummyGroupId = FLD_QuestTalk_DummyGroup(TaskInfo.TaskId))
					{
						for (uint32 k = 0; k < FLD_QuestTalkDummyGroup_NpcID_COUNT; ++k)
						{
							if (FLD_QuestTalkDummyGroup_NpcID(DummyGroupId, k) == InNpcId)
							{
								if (not IsDummyTalkGroupFlag(DummyGroupId, k))
								{
									SetDummyTalkGroupFlag(DummyGroupId, k);

									GfQuestManager::EventChangeTaskState(TaskInfo);
								}

								return;
							}
						}
					}
				}
			}
		}
	}

	for (uint32 IterTalkId : FLD_QuestTalk)
	{
		if (FLD_QuestTalk_MapID(IterTalkId) == InMapId and FLD_QuestTalk_NpcID(IterTalkId) == InNpcId)
		{
			GfQuestTaskUtil::CompleteTalkTask(IterTalkId, InExcludeQuestHandle);

			break;
		}
	}
}

bool GfQuestUtil::GetDummyTalkGroup(uint32& OutDummyGroupId, uint32& OutIndex, uint32 InMapId, uint32 InNpcId, GfQuestHandle InQuestHandle)
{
	if (InMapId != GfGameManager::GetMapId())
	{
		return false;
	}

	if (not GfQuestUtil::IsOrder(InQuestHandle))
	{
		return false;
	}

	for (uint32 i = 0; i < GF_QUEST_TASK_MAX; ++i)
	{
		GfQuestTaskInfo TaskInfo = GfQuestTaskUtil::GetInfo(InQuestHandle, i);

		if (TaskInfo.TaskType == GfQuestTaskType_Talk and GfQuestTaskUtil::IsEnableCondition(TaskInfo))
		{
			if (uint32 DummyGroupId = FLD_QuestTalk_DummyGroup(TaskInfo.TaskId))
			{
				for (uint32 j = 0; j < FLD_QuestTalkDummyGroup_NpcID_COUNT; ++j)
				{
					if (FLD_QuestTalkDummyGroup_NpcID(DummyGroupId, j) == InNpcId)
					{
						OutDummyGroupId = DummyGroupId;
						OutIndex = j;

						return true;
					}
				}
			}
		}
	}

	return false;
}

void GfQuestUtil::SetDummyTalkGroupFlag(uint32 InDummyGroupId, uint32 InIndex)
{
	MM_ASSERT(InDummyGroupId);

	uint8 Value = GfDataFlags::Get(GfFlag8_DummyTalkGroup_Start, InDummyGroupId);

	mm::Bit::Set(Value, InIndex);

	GfDataFlags::Set(GfFlag8_DummyTalkGroup_Start, InDummyGroupId, Value);
}

bool GfQuestUtil::IsDummyTalkGroupFlag(uint32 InDummyGroupId, uint32 InIndex)
{
	MM_ASSERT(InDummyGroupId);

	return mm::Bit::Test(GfDataFlags::Get(GfFlag8_DummyTalkGroup_Start, InDummyGroupId), InIndex);
}

bool GfQuestUtil::IsEnemyGroup(uint32 InGroupId, uint32 InEnemyId)
{
	if (not InGroupId)
	{
		return false;
	}

	for (uint32 i = 0; i < FLD_EnemyGroup_EnemyID_COUNT; ++i)
	{
		if (FLD_EnemyGroup_EnemyID(InGroupId, i) == InEnemyId)
		{
			return true;
		}
	}

	return false;
}

static bool GetQuestEnemyPopRemainCount(uint32& OutCount, GfQuestHandle InQuestHandle, uint32 InArrangeId)
{
	if (GfQuestListAcc::IsAutoStart(GfQuestUtil::GetParent(InQuestHandle)))
	{
		return false;
	}

	uint32 GenusId = RSC_En_TypeGenus(GfDataEnemy::GetResourceIdByArrangeId(InArrangeId));

	for (uint32 i = 0; i < GF_QUEST_TASK_MAX; ++i)
	{
		GfQuestTaskInfo TaskInfo = GfQuestTaskUtil::GetInfo(InQuestHandle, i);

		if (TaskInfo.TaskType != GfQuestTaskType_Battle)
		{
			return false;
		}

		bool bMatch = false;

		if (uint32 EnemyId = FLD_QuestBattle_EnemyID(TaskInfo.TaskId))
		{
			bMatch = EnemyId == InArrangeId;
		}
		else if (uint32 EnemyGroupId = FLD_QuestBattle_EnemyGroupID(TaskInfo.TaskId))
		{
			bMatch = GfQuestUtil::IsEnemyGroup(EnemyGroupId, InArrangeId);
		}
		else if (uint32 SpeciesId = FLD_QuestBattle_EnemySpeciesID(TaskInfo.TaskId))
		{
			bMatch = SpeciesId == GenusId;
		}

		if (bMatch)
		{
			uint32 SuppressCount = GfQuestTaskUtil::GetSuppressCount(TaskInfo);
			uint32 SuppressLimit = GfQuestTaskUtil::GetSuppressLimit(TaskInfo);

			if (SuppressLimit > SuppressCount)
			{
				OutCount = SuppressLimit - SuppressCount;
			}
			else
			{
				OutCount = 0;
			}

			return true;
		}
	}

	return false;
}

uint32 GfQuestUtil::GetEnemyPopRemainCount(uint32 InArrangeId)
{
	bool bAny = false;

	if (GfQuestHandle CurrentQuestHandle = GfQuestManager::GetProgressCurrentQuest())
	{
		uint32 Count;

		if (GetQuestEnemyPopRemainCount(Count, CurrentQuestHandle, InArrangeId))
		{
			if (Count > 0)
			{
				return Count;
			}
			else
			{
				bAny = true;
			}
		}
	}

	for (uint32 i = 0; i < GfQuestManager::GetOrderQuestCount(); ++i)
	{
		uint32 Count;

		if (GetQuestEnemyPopRemainCount(Count, GfQuestManager::GetOrderQuest(i), InArrangeId))
		{
			if (Count > 0)
			{
				return Count;
			}
			else
			{
				bAny = true;
			}
		}
	}

	if (bAny)
	{
		return 0;
	}
	else
	{
		return NO_INDEX;
	}
}

bool GfQuestUtil::GetRequiredCharacters(mm::InlineVector<uint16, 3>& OutCharIds, GfQuestHandle InQuestHandle)
{
	if (IsParent(InQuestHandle))
	{
		InQuestHandle = GfQuestUtil::GetProgressQuest(InQuestHandle);
	}

	GfQuestTaskInfo TaskInfo = GfQuestTaskUtil::GetInfo(InQuestHandle, 0);

	return GfQuestTaskUtil::GetRequiredCharacters(OutCharIds, TaskInfo);
}

GfQuestHandle GfQuestUtil::GetCurrentTreasureBoxWithEvent(GfObjHandle InObjHandle)
{
	gmk::Obj* GmkObj = gmk::Util::GetBoundGameObj(InObjHandle);

	if (not GmkObj->TryAs<gmk::ObjTreasureBox>())
	{
		return GfQuestHandle();
	}

	uint32 GmkId = GmkObj->GetId();

	if (not GmkId)
	{
		return GfQuestHandle();
	}

	for (uint32 i = 0; i < GfQuestManager::GetOrderQuestCount(); ++i)
	{
		GfQuestHandle QuestHandle = GfQuestManager::GetOrderQuest(i);

		if (not QuestHandle or not GfDataQuest::GetCallEventA(QuestHandle))
		{
			continue;
		}

		uint32 PurposeId = GfDataQuest::GetPurposeId(QuestHandle);

		if (not PurposeId)
		{
			continue;
		}

		for (uint32 j = 0; j < GF_QUEST_TASK_MAX; ++j)
		{
			GfQuestTaskInfo TaskInfo = GfQuestTaskUtil::GetInfo(QuestHandle, j, PurposeId);

			if (TaskInfo.TaskType == GfQuestTaskType_Gimmick
				and not GfQuestTaskUtil::IsCompleteFlag(TaskInfo)
				and FLD_QuestGimmick_TboxPopID(TaskInfo.TaskId) == GmkId)
			{
				return QuestHandle;
			}
		}
	}

	return GfQuestHandle();
}

GfQuestHandle GfQuestUtil::GetCurrentEnemyWithEvent(uint32 InArrangeId)
{
	for (uint32 i = 0; i < GfQuestManager::GetOrderQuestCount(); ++i)
	{
		GfQuestHandle QuestHandle = GfQuestManager::GetOrderQuest(i);

		if (not QuestHandle)
		{
			continue;
		}

		if (not GfDataQuest::GetCallEventA(QuestHandle))
		{
			GfQuestHandle LinkedQuestHandle = MakeHandle(GfQuestListAcc::GetLinkedQuestId(QuestHandle));

			if (not LinkedQuestHandle or not GfDataQuest::GetCallEventA(LinkedQuestHandle))
			{
				continue;
			}
		}

		uint32 PurposeId = GfDataQuest::GetPurposeId(QuestHandle);

		if (not PurposeId)
		{
			continue;
		}

		uint32 GenusId = RSC_En_TypeGenus(GfDataEnemy::GetResourceIdByArrangeId(InArrangeId));

		for (uint32 j = 0; j < GF_QUEST_TASK_MAX; ++j)
		{
			GfQuestTaskInfo TaskInfo = GfQuestTaskUtil::GetInfo(QuestHandle, j, PurposeId);

			if (TaskInfo.TaskType != GfQuestTaskType_Battle or GfQuestTaskUtil::IsCompleteFlag(TaskInfo))
			{
				continue;
			}

			if (GfQuestTaskUtil::GetSuppressCount(TaskInfo) + 1 < GfQuestTaskUtil::GetSuppressLimit(TaskInfo)
				or (FLD_QuestBattle_DeadAll(TaskInfo.TaskId) and GfQuestTaskUtil::IsExistActivateEnemy(TaskInfo)))
			{
				continue;
			}

			if (uint32 SpeciesId = FLD_QuestBattle_EnemySpeciesID(TaskInfo.TaskId))
			{
				if (SpeciesId != GenusId)
				{
					continue;
				}
			}
			else if (uint32 GroupId = FLD_QuestBattle_EnemyGroupID(TaskInfo.TaskId))
			{
				if (not IsEnemyGroup(GroupId, InArrangeId))
				{
					continue;
				}
			}
			else
			{
				if (InArrangeId != FLD_QuestBattle_EnemyID(TaskInfo.TaskId))
				{
					continue;
				}
			}

			if (GfQuestListAcc::GetTaskPrecondition(TaskInfo.PurposeId) == 1)
			{
				return QuestHandle;
			}

			uint32 IncompleteTaskCount = 0;

			for (uint32 k = 0; k < GF_QUEST_TASK_MAX; ++k)
			{
				if (k != j
					and GfQuestListAcc::GetTaskType(TaskInfo.PurposeId, k) != GfQuestTaskType_None
					and not GfQuestTaskUtil::IsCompleteFlag(GfQuestTaskUtil::GetInfo(QuestHandle, k, PurposeId)))
				{
					IncompleteTaskCount++;
				}
			}

			if (not IncompleteTaskCount)
			{
				return QuestHandle;
			}

			break;
		}
	}

	return GfQuestHandle();
}

void GfQuestUtil::ApplyNeedFollowQuestTask(GfQuestHandle InQuestHandle)
{
	if (not InQuestHandle or IsParent(InQuestHandle))
	{
		return;
	}

	for (uint32 i = 0; i < GF_QUEST_TASK_MAX; ++i)
	{
		GfQuestTaskInfo TaskInfo = GfQuestTaskUtil::GetInfo(InQuestHandle, i);

		if (TaskInfo.TaskType != GfQuestTaskType_Collect)
		{
			continue;
		}

		uint32 ItemId = GfQuestTaskUtil::GetCollectUseItem(TaskInfo);

		if (not ItemId)
		{
			continue;
		}

		uint32 CollectUseLimit = GfQuestTaskUtil::GetCollectUseLimit(TaskInfo);

		if (CollectUseLimit == 0)
		{
			continue;
		}

		uint32 CollectUseCount = GfQuestTaskUtil::GetCollectUseCount(TaskInfo);

		if (CollectUseCount >= CollectUseLimit or GfItemUtil::GetBoxItemCount(ItemId) < CollectUseLimit)
		{
			continue;
		}

		for (uint32 j = CollectUseCount; j < CollectUseLimit; ++j)
		{
			GfQuestTaskUtil::IncreaseCollectUseCount(TaskInfo, ItemId);
		}
	}
}

void GfQuestUtil::ApplyNeedFollowQuestState()
{
	if (IsComplete(MakeHandle(5051)) and IsNotOrder(MakeHandle(5052)))
	{
		GfQuestManager::AcceptOrder(MakeHandle(5052));
	}

	if (IsComplete(MakeHandle(5346)) and IsNotOrder(MakeHandle(5329)))
	{
		GfQuestManager::ResetQuest(MakeHandle(5346));
		GfQuestManager::AcceptOrder(MakeHandle(5346));
	}

	if (not GfDataFlags::Get(GfFlag1_Town_Start, 700) and GfDataFlags::Get(GfFlag1_Town_Start, 253))
	{
		GfDataFlags::Set(GfFlag1_Town_Start, 700, true);
		GfDataFlags::Add(GfFlag8_Town_Start, 19, 1);
	}
}

void GfQuestUtil::SetOrderTiming(GfQuestHandle InQuestHandle)
{
	GfQuestCategory Category = GfDataQuest::GetQuestCategory(InQuestHandle);

	if (mm::OneOf(Category, GfQuestCategory_Mercenaries, GfQuestCategory_Achievement)
		or GfQuestListAcc::IsAutoStart(InQuestHandle))
	{
		return;
	}

	for (uint32 i = 0; i < 330; ++i)
	{
		uint32 QuestId = GfDataFlags::Get(GfFlag16_QuestOrderTiming, i);

		if (QuestId == InQuestHandle.Id)
		{
			break;
		}

		if (not QuestId)
		{
			GfDataFlags::Set(GfFlag16_QuestOrderTiming, i, InQuestHandle.Id);

			break;
		}
	}
}
