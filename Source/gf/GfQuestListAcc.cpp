#include "GfQuestListAcc.h"

#include "GfBdat_FLD_QuestList_All.h"
#include "GfBdat_FLD_QuestList.h"
#include "GfBdat_FLD_QuestListAchievement.h"
#include "GfBdat_FLD_QuestListBlade.h"
#include "GfBdat_FLD_QuestListMercenaries.h"
#include "GfBdat_FLD_QuestListMini.h"
#include "GfBdat_FLD_QuestListNormal.h"
#include "GfBdat_FLD_QuestTask_All.h"
#include "GfBdat_FLD_QuestTask.h"
#include "GfBdat_FLD_QuestTaskAchievement.h"
#include "GfBdat_FLD_QuestTaskBlade.h"
#include "GfBdat_FLD_QuestTaskMercenaries.h"
#include "GfBdat_FLD_QuestTaskMini.h"
#include "GfBdat_FLD_QuestTaskNormal.h"
#include "GfDataQuest.h"
#include "GfFlags.h"

#include "bdat/Sheet.h"

GfQuestCategory GfQuestListAcc::GetCategory(GfQuestHandle InQuestHandle)
{
	if (not InQuestHandle)
	{
		return GfQuestCategory_None;
	}

	GfQuestLookupInfo LookupInfo = LookupQuestInfo(InQuestHandle);

	return (GfQuestCategory)FLD_QuestList_All_QuestCategory(InQuestHandle.Id, LookupInfo.Sheet);
}

uint32 GfQuestListAcc::GetIcon(GfQuestHandle InQuestHandle)
{
	if (not InQuestHandle)
	{
		return 0;
	}

	GfQuestLookupInfo LookupInfo = LookupQuestInfo(InQuestHandle);

	return FLD_QuestList_All_QuestIcon(InQuestHandle.Id, LookupInfo.Sheet);
}

uint16 GfQuestListAcc::GetParentQuestId(GfQuestHandle InQuestHandle)
{
	if (not InQuestHandle)
	{
		return 0;
	}

	GfQuestLookupInfo LookupInfo = LookupQuestInfo(InQuestHandle);

	return FLD_QuestList_All_PRTQuestID(InQuestHandle.Id, LookupInfo.Sheet);
}

uint16 GfQuestListAcc::GetNextQuestIdA(GfQuestHandle InQuestHandle)
{
	if (not InQuestHandle)
	{
		return 0;
	}

	GfQuestLookupInfo LookupInfo = LookupQuestInfo(InQuestHandle);

	return FLD_QuestList_All_NextQuestA(InQuestHandle.Id, LookupInfo.Sheet);
}

uint16 GfQuestListAcc::GetNextQuestIdB(GfQuestHandle InQuestHandle)
{
	if (not InQuestHandle)
	{
		return 0;
	}

	GfQuestLookupInfo LookupInfo = LookupQuestInfo(InQuestHandle);

	return FLD_QuestList_All_NextQuestB(InQuestHandle.Id, LookupInfo.Sheet);
}

uint16 GfQuestListAcc::GetLinkedQuestId(GfQuestHandle InQuestHandle)
{
	if (not InQuestHandle)
	{
		return 0;
	}

	GfQuestLookupInfo LookupInfo = LookupQuestInfo(InQuestHandle);

	return FLD_QuestList_All_LinkedQuestID(InQuestHandle.Id, LookupInfo.Sheet);
}

uint16 GfQuestListAcc::GetCallEventIdA(GfQuestHandle InQuestHandle)
{
	if (not InQuestHandle)
	{
		return 0;
	}

	GfQuestLookupInfo LookupInfo = LookupQuestInfo(InQuestHandle);

	return FLD_QuestList_All_CallEventA(InQuestHandle.Id, LookupInfo.Sheet);
}

uint16 GfQuestListAcc::GetCallEventIdB(GfQuestHandle InQuestHandle)
{
	if (not InQuestHandle)
	{
		return 0;
	}

	GfQuestLookupInfo LookupInfo = LookupQuestInfo(InQuestHandle);

	return FLD_QuestList_All_CallEventB(InQuestHandle.Id, LookupInfo.Sheet);
}

bool GfQuestListAcc::IsAutoStart(GfQuestHandle InQuestHandle)
{
	if (not InQuestHandle)
	{
		return false;
	}

	GfQuestLookupInfo LookupInfo = LookupQuestInfo(InQuestHandle);

	return FLD_QuestList_All_AutoStart(InQuestHandle.Id, LookupInfo.Sheet);
}

bool GfQuestListAcc::IsDispUI(GfQuestHandle InQuestHandle)
{
	if (not InQuestHandle)
	{
		return false;
	}

	GfQuestLookupInfo LookupInfo = LookupQuestInfo(InQuestHandle);

	return FLD_QuestList_All_Visible(InQuestHandle.Id, LookupInfo.Sheet);
}

uint16 GfQuestListAcc::GetPurposeId(GfQuestHandle InQuestHandle)
{
	if (not InQuestHandle)
	{
		return 0;
	}

	GfQuestLookupInfo LookupInfo = LookupQuestInfo(InQuestHandle);

	return FLD_QuestList_All_PurposeID(InQuestHandle.Id, LookupInfo.Sheet);
}

uint16 GfQuestListAcc::GetRewardSetA(GfQuestHandle InQuestHandle)
{
	if (not InQuestHandle)
	{
		return 0;
	}

	GfQuestLookupInfo LookupInfo = LookupQuestInfo(InQuestHandle);

	return FLD_QuestList_All_RewardSetA(InQuestHandle.Id, LookupInfo.Sheet);
}

uint16 GfQuestListAcc::GetRewardSetB(GfQuestHandle InQuestHandle)
{
	if (not InQuestHandle)
	{
		return 0;
	}

	GfQuestLookupInfo LookupInfo = LookupQuestInfo(InQuestHandle);

	return FLD_QuestList_All_RewardSetB(InQuestHandle.Id, LookupInfo.Sheet);
}

uint32 GfQuestListAcc::GetItemLost(GfQuestHandle InQuestHandle)
{
	if (not InQuestHandle)
	{
		return 0;
	}

	GfQuestLookupInfo LookupInfo = LookupQuestInfo(InQuestHandle);

	return FLD_QuestList_All_ItemLost(InQuestHandle.Id, LookupInfo.Sheet);
}

uint32 GfQuestListAcc::GetParentFlagIndex(GfQuestHandle InQuestHandle)
{
	if (not InQuestHandle)
	{
		return 0;
	}

	GfQuestLookupInfo LookupInfo = LookupQuestInfo(InQuestHandle);

	return FLD_QuestList_All_FlagPRT(InQuestHandle.Id, LookupInfo.Sheet);
}

uint32 GfQuestListAcc::GetChildFlagIndex(GfQuestHandle InQuestHandle)
{
	if (not InQuestHandle)
	{
		return 0;
	}

	GfQuestLookupInfo LookupInfo = LookupQuestInfo(InQuestHandle);

	return FLD_QuestList_All_FlagCLD(InQuestHandle.Id, LookupInfo.Sheet);
}

uint32 GfQuestListAcc::GetTitleTextId(GfQuestHandle InQuestHandle)
{
	if (not InQuestHandle)
	{
		return 0;
	}

	GfQuestLookupInfo LookupInfo = LookupQuestInfo(InQuestHandle);

	return FLD_QuestList_All_QuestTitle(InQuestHandle.Id, LookupInfo.Sheet);
}

uint32 GfQuestListAcc::GetSummaryTextId(GfQuestHandle InQuestHandle)
{
	if (not InQuestHandle)
	{
		return 0;
	}

	GfQuestLookupInfo LookupInfo = LookupQuestInfo(InQuestHandle);

	return FLD_QuestList_All_Summary(InQuestHandle.Id, LookupInfo.Sheet);
}

uint32 GfQuestListAcc::GetHintsId(GfQuestHandle InQuestHandle)
{
	if (not InQuestHandle)
	{
		return 0;
	}

	GfQuestLookupInfo LookupInfo = LookupQuestInfo(InQuestHandle);

	return FLD_QuestList_All_HintsID(InQuestHandle.Id, LookupInfo.Sheet);
}

uint32 GfQuestListAcc::GetResultTextIdA(GfQuestHandle InQuestHandle)
{
	if (not InQuestHandle)
	{
		return 0;
	}

	GfQuestLookupInfo LookupInfo = LookupQuestInfo(InQuestHandle);

	return FLD_QuestList_All_ResultA(InQuestHandle.Id, LookupInfo.Sheet);
}

uint32 GfQuestListAcc::GetResultTextIdB(GfQuestHandle InQuestHandle)
{
	if (not InQuestHandle)
	{
		return 0;
	}

	GfQuestLookupInfo LookupInfo = LookupQuestInfo(InQuestHandle);

	return FLD_QuestList_All_ResultB(InQuestHandle.Id, LookupInfo.Sheet);
}

uint32 GfQuestListAcc::GetCancelCondition(GfQuestHandle InQuestHandle)
{
	if (not InQuestHandle)
	{
		return 0;
	}

	GfQuestLookupInfo LookupInfo = LookupQuestInfo(InQuestHandle);

	return FLD_QuestList_All_CancelCondition(InQuestHandle.Id, LookupInfo.Sheet);
}

uint32 GfQuestListAcc::GetCountCancel(GfQuestHandle InQuestHandle)
{
	if (not InQuestHandle)
	{
		return 0;
	}

	GfQuestLookupInfo LookupInfo = LookupQuestInfo(InQuestHandle);

	return FLD_QuestList_All_CountCancel(InQuestHandle.Id, LookupInfo.Sheet);
}

uint32 GfQuestListAcc::GetTaskPrecondition(uint16 InPurposeId)
{
	if (not InPurposeId)
	{
		return GfQuestTaskType_None;
	}

	GfQuestLookupInfo LookupInfo = LookupTaskInfo(InPurposeId);

	return FLD_QuestTask_All_PreCondition(InPurposeId, LookupInfo.Sheet);
}

GfQuestTaskType GfQuestListAcc::GetTaskType(uint16 InPurposeId, uint32 InTaskIndex)
{
	if (not InPurposeId)
	{
		return GfQuestTaskType_None;
	}

	GfQuestLookupInfo LookupInfo = LookupTaskInfo(InPurposeId);

	return (GfQuestTaskType)FLD_QuestTask_All_TaskType(InPurposeId, InTaskIndex, LookupInfo.Sheet);
}

uint32 GfQuestListAcc::GetTaskId(uint16 InPurposeId, uint32 InTaskIndex)
{
	if (not InPurposeId)
	{
		return 0;
	}

	GfQuestLookupInfo LookupInfo = LookupTaskInfo(InPurposeId);

	return FLD_QuestTask_All_TaskID(InPurposeId, InTaskIndex, LookupInfo.Sheet);
}

uint32 GfQuestListAcc::GetTaskConditionId(uint16 InPurposeId, uint32 InTaskIndex)
{
	if (not InPurposeId)
	{
		return 0;
	}

	GfQuestLookupInfo LookupInfo = LookupTaskInfo(InPurposeId);

	return FLD_QuestTask_All_TaskCondition(InPurposeId, InTaskIndex, LookupInfo.Sheet);
}

uint32 GfQuestListAcc::GetTaskBranch(uint16 InPurposeId, uint32 InTaskIndex)
{
	if (not InPurposeId)
	{
		return 0;
	}

	GfQuestLookupInfo LookupInfo = LookupTaskInfo(InPurposeId);

	return FLD_QuestTask_All_Branch(InPurposeId, InTaskIndex, LookupInfo.Sheet);
}

uint32 GfQuestListAcc::GetTaskLogTextId(uint16 InPurposeId, uint32 InTaskIndex)
{
	if (not InPurposeId)
	{
		return 0;
	}

	GfQuestLookupInfo LookupInfo = LookupTaskInfo(InPurposeId);

	return FLD_QuestTask_All_TaskLog(InPurposeId, InTaskIndex, LookupInfo.Sheet);
}

uint32 GfQuestListAcc::GetTaskFlagIndex(uint16 InPurposeId, uint32 InTaskIndex)
{
	if (not InPurposeId)
	{
		return 0;
	}

	GfQuestLookupInfo LookupInfo = LookupTaskInfo(InPurposeId);

	uint32 FlagStartIndex = 0;

	switch (LookupInfo.Category)
	{
		case GfQuestCategory_Scenario:
			FlagStartIndex = GfFlag1_StoryTaskComplete_Start;
			break;
		case GfQuestCategory_Blade:
			FlagStartIndex = GfFlag1_BladeTaskComplete_Start;
			break;
		case GfQuestCategory_Side:
			FlagStartIndex = GfFlag1_SideTaskComplete_Start;
			break;
		case GfQuestCategory_Mercenaries:
			FlagStartIndex = GfFlag1_MercenariesTaskComplete_Start;
			break;
		case GfQuestCategory_Achievement:
			FlagStartIndex = GfFlag1_AchievementTaskComplete_Start;
			break;
		default:
			return 0;
	}

	return FlagStartIndex + (LookupInfo.Index - LookupInfo.StartIndex) * GF_QUEST_TASK_MAX + InTaskIndex;
}

bool GfQuestListAcc::IsTaskHideUI(uint16 InPurposeId, uint32 InTaskIndex)
{
	if (not InPurposeId)
	{
		return false;
	}

	GfQuestLookupInfo LookupInfo = LookupTaskInfo(InPurposeId);

	return FLD_QuestTask_All_TaskUI(InPurposeId, InTaskIndex, LookupInfo.Sheet);
}

const GfQuestIndexInfo& GfQuestListAcc::GetQuestIndexInfo(GfQuestHandle InQuestHandle)
{
	return This->QuestListIdToIndexCategory[InQuestHandle.Id];
}

const GfQuestIndexInfo& GfQuestListAcc::GetTaskIndexInfo(uint16 InPurposeId)
{
	return This->PurposeIdToIndexCategory[InPurposeId];
}

uint32 GfQuestListAcc::GetQuestCount(GfQuestCategory InCategory)
{
	if (InCategory == GfQuestCategory_None)
	{
		return This->QuestCount;
	}
	else
	{
		return This->QuestInfos[InCategory - 1].Ids.GetSize();
	}
}

GfQuestLookupInfo GfQuestListAcc::LookupQuestInfo(GfQuestHandle InQuestHandle)
{
	if (not InQuestHandle)
	{
		return GfQuestLookupInfo();
	}

	const GfQuestIndexInfo& IndexInfo = This->QuestListIdToIndexCategory[InQuestHandle.Id];
	GfQuestListInfo& ListInfo = This->QuestInfos[IndexInfo.Category - 1];
	GfQuestLookupInfo LookupInfo;

	LookupInfo.Index = IndexInfo.Index;
	LookupInfo.Category = IndexInfo.Category;
	LookupInfo.Sheet = ListInfo.Sheets[IndexInfo.SheetIndex];

	return LookupInfo;
}

GfQuestLookupInfo GfQuestListAcc::LookupTaskInfo(uint16 InPurposeId)
{
	const GfQuestIndexInfo& IndexInfo = This->PurposeIdToIndexCategory[InPurposeId];
	GfQuestTaskListInfo& TaskInfo = This->TaskInfos[IndexInfo.Category - 1];
	GfQuestLookupInfo LookupInfo;

	LookupInfo.Index = IndexInfo.Index;
	LookupInfo.Category = IndexInfo.Category;
	LookupInfo.Sheet = TaskInfo.Sheets[IndexInfo.SheetIndex];
	LookupInfo.StartIndex = TaskInfo.StartIndex;

	return LookupInfo;
}

bool GfQuestListAcc::GetQuestByIndex(GfQuestHandle& OutQuestHandle, uint32 InIndex)
{
	for (uint32 i = 0; i < mm::CountOf(This->QuestInfos); ++i)
	{
		uint32 StartIndex = This->QuestInfos[i].StartIndex;
		uint32 EndIndex = This->QuestInfos[i].EndIndex;

		if (mm::Math::IsWithinExc(InIndex, StartIndex, EndIndex))
		{
			OutQuestHandle.Id = This->QuestInfos[i].Ids[InIndex - StartIndex];
			OutQuestHandle.AchievementIndex = 0;

			return true;
		}
	}

	return false;
}

void GfQuestListAcc::IterQuestStart(GfQuestListIter& InOutIter, GfQuestCategory InCategory)
{
	InOutIter.Index = 0;
	InOutIter.Category = InCategory;
}

bool GfQuestListAcc::IterQuestNext(GfQuestListIter& InOutIter, GfQuestHandle& OutQuestHandle)
{
	if (InOutIter.Index == NO_INDEX)
	{
		return false;
	}

	if (InOutIter.Category == GfQuestCategory_None)
	{
		if (GetQuestByIndex(OutQuestHandle, InOutIter.Index))
		{
			InOutIter.Index++;

			return true;
		}
	}
	else
	{
		if (InOutIter.Index < This->QuestInfos[InOutIter.Category - 1].Ids.GetSize())
		{
			OutQuestHandle.Id = This->QuestInfos[InOutIter.Category - 1].Ids[InOutIter.Index];
			OutQuestHandle.AchievementIndex = 0;

			InOutIter.Index++;

			return true;
		}
	}

	InOutIter.Index = NO_INDEX;

	return false;
}

uint32 GfQuestListAcc::GetCollectUseFlagIndex(GfQuestHandle InQuestHandle, uint32 InTaskIndex)
{
	if (uint32 ListIndex = This->CollectUseFlagTable[InQuestHandle.Id][InTaskIndex])
	{
		return This->CollectUseFlagIndices[ListIndex - 1];
	}

	return 0;
}

GfQuestListAcc::GfQuestListAcc()
{
	for (uint32 IterQuestId : FLD_QuestList)
	{
		AddListCategory(GfQuestCategory_Scenario, FLD_QuestList, IterQuestId);
	}

	for (uint32 IterQuestId : FLD_QuestListMini)
	{
		AddListCategory(GfQuestCategory_Side, FLD_QuestListMini, IterQuestId);
	}

	for (uint32 IterQuestId : FLD_QuestListNormal)
	{
		AddListCategory(GfQuestCategory_Side, FLD_QuestListNormal, IterQuestId);
	}

	for (uint32 IterQuestId : FLD_QuestListMercenaries)
	{
		AddListCategory(GfQuestCategory_Mercenaries, FLD_QuestListMercenaries, IterQuestId);
	}

	for (uint32 IterQuestId : FLD_QuestListBlade)
	{
		AddListCategory(GfQuestCategory_Blade, FLD_QuestListBlade, IterQuestId);
	}

	for (uint32 IterQuestId : FLD_QuestListAchievement)
	{
		AddListCategory(GfQuestCategory_Achievement, FLD_QuestListAchievement, IterQuestId);
	}

	for (uint32 IterQuestId : FLD_QuestList)
	{
		if (uint16 PurposeId = FLD_QuestList_PurposeID(IterQuestId))
		{
			AddTaskCategory(GfQuestCategory_Scenario, FLD_QuestTask, PurposeId);
		}
	}

	for (uint32 IterQuestId : FLD_QuestListMini)
	{
		if (uint16 PurposeId = FLD_QuestListMini_PurposeID(IterQuestId))
		{
			AddTaskCategory(GfQuestCategory_Side, FLD_QuestTaskMini, PurposeId);
		}
	}

	for (uint32 IterQuestId : FLD_QuestListNormal)
	{
		if (uint16 PurposeId = FLD_QuestListNormal_PurposeID(IterQuestId))
		{
			AddTaskCategory(GfQuestCategory_Side, FLD_QuestTaskNormal, PurposeId);
		}
	}

	for (uint32 IterQuestId : FLD_QuestListMercenaries)
	{
		if (uint16 PurposeId = FLD_QuestListMercenaries_PurposeID(IterQuestId))
		{
			AddTaskCategory(GfQuestCategory_Mercenaries, FLD_QuestTaskMercenaries, PurposeId);
		}
	}

	for (uint32 IterQuestId : FLD_QuestListBlade)
	{
		if (uint16 PurposeId = FLD_QuestListBlade_PurposeID(IterQuestId))
		{
			AddTaskCategory(GfQuestCategory_Blade, FLD_QuestTaskBlade, PurposeId);
		}
	}

	for (uint32 IterQuestId : FLD_QuestListAchievement)
	{
		if (uint16 PurposeId = FLD_QuestListAchievement_PurposeID(IterQuestId))
		{
			AddTaskCategory(GfQuestCategory_Achievement, FLD_QuestTaskAchievement, PurposeId);
		}
	}

	BuildCollectUseFlagTable();
}

GfQuestListAcc::~GfQuestListAcc()
{
}

void GfQuestListAcc::AddListCategory(GfQuestCategory InCategory, const bdat::Sheet* InSheet, uint32 InId)
{
	GfQuestListInfo& ListInfo = QuestInfos[InCategory - 1];

	ListInfo.Ids.Add(InId);

	QuestListIdToIndexCategory[InId].Index = QuestCount;
	QuestListIdToIndexCategory[InId].Category = InCategory;

	if (not ListInfo.Sheets[0])
	{
		ListInfo.Sheets[0] = InSheet;
		ListInfo.StartIndex = QuestCount;
		ListInfo.EndIndex = QuestCount + 1;

		QuestListIdToIndexCategory[InId].SheetIndex = 0;
	}
	else if (ListInfo.Sheets[0] != InSheet)
	{
		if (not ListInfo.Sheets[1])
		{
			ListInfo.Sheets[1] = InSheet;
			ListInfo.BdatSplitIndex = QuestCount;
		}

		QuestListIdToIndexCategory[InId].SheetIndex = 1;

		ListInfo.EndIndex++;
	}
	else
	{
		QuestListIdToIndexCategory[InId].SheetIndex = 0;

		ListInfo.EndIndex++;
	}

	QuestCount++;
}

void GfQuestListAcc::AddTaskCategory(GfQuestCategory InCategory, const bdat::Sheet* InSheet, uint32 InId)
{
	GfQuestTaskListInfo& TaskInfo = TaskInfos[InCategory - 1];

	TaskInfo.Ids.Add(InId);

	PurposeIdToIndexCategory[InId].Index = TaskCount;
	PurposeIdToIndexCategory[InId].Category = InCategory;

	if (not TaskInfo.Sheets[0])
	{
		TaskInfo.Sheets[0] = InSheet;
		TaskInfo.StartIndex = TaskCount;
		TaskInfo.EndIndex = TaskCount + 1;

		PurposeIdToIndexCategory[InId].SheetIndex = 0;
	}
	else if (TaskInfo.Sheets[0] != InSheet)
	{
		if (not TaskInfo.Sheets[1])
		{
			TaskInfo.Sheets[1] = InSheet;
			TaskInfo.BdatSplitIndex = TaskCount;
		}

		PurposeIdToIndexCategory[InId].SheetIndex = 1;

		TaskInfo.EndIndex++;
	}
	else
	{
		PurposeIdToIndexCategory[InId].SheetIndex = 0;

		TaskInfo.EndIndex++;
	}

	TaskCount++;
}

void GfQuestListAcc::BuildCollectUseFlagTable()
{
	uint32 Index = 0;
	GfQuestHandle QuestHandle;
	uint32 ScenarioFlagIndex = 400;
	uint32 SideFlagIndex = 470;
	uint32 BladeFlagIndex = 420;
	uint32 MercenariesFlagIndex = 0;

	while (GetQuestByIndex(QuestHandle, Index++))
	{
		if (uint32 PurposeId = GetPurposeId(QuestHandle))
		{
			for (uint32 i = 0; i < GF_QUEST_TASK_MAX; ++i)
			{
				GfQuestTaskType TaskType = GetTaskType(PurposeId, i);

				if (mm::OneOf(TaskType, GfQuestTaskType_Collect, GfQuestTaskType_UseItem))
				{
					uint32 FlagIndex = 0;

					switch (GfDataQuest::GetQuestCategory(QuestHandle))
					{
						case GfQuestCategory_Scenario:
							FlagIndex = ++ScenarioFlagIndex;
							break;
						case GfQuestCategory_Side:
							FlagIndex = ++SideFlagIndex;
							break;
						case GfQuestCategory_Blade:
							FlagIndex = ++BladeFlagIndex;
							break;
						default:
							FlagIndex = ++MercenariesFlagIndex;
							break;
					}

					CollectUseFlagIndices.Add(FlagIndex);
					CollectUseFlagTable[QuestHandle.Id][i] = CollectUseFlagIndices.GetSize();
				}
			}
		}
	}
}
