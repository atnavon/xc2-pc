#pragma once

#include "gf.h"

#include "GfQuestCommon.h"
#include "GfSingleton.h"

#include "mm/InlineVector.h"

MM_NAMESPACE(gf)

struct GfQuestListInfo
{
	mm::InlineVector<uint16, 8096> Ids;
	const bdat::Sheet* Sheets[2] = {};
	uint16 StartIndex = 0;
	uint16 EndIndex = 0;
	uint16 BdatSplitIndex = NO_INDEX;
};

struct GfQuestTaskListInfo
{
	mm::InlineVector<uint16, 4096> Ids;
	const bdat::Sheet* Sheets[2] = {};
	uint16 StartIndex = 0;
	uint16 EndIndex = 0;
	uint16 BdatSplitIndex = NO_INDEX;
};

struct GfQuestIndexInfo
{
	uint16 Index = 0;
	uint8 SheetIndex = 0;
	GfQuestCategory Category = GfQuestCategory_None;
};

struct GfQuestLookupInfo
{
	uint16 Index = NO_INDEX;
	uint16 StartIndex = NO_INDEX;
	GfQuestCategory Category = GfQuestCategory_None;
	const bdat::Sheet* Sheet = nullptr;
};

struct GfQuestListIter
{
	uint32 Index;
	GfQuestCategory Category;
};

class GfQuestListAcc : public GfSingleton<GfQuestListAcc>
{
public:
	static GfQuestCategory GetCategory(GfQuestHandle InQuestHandle);
	static uint32 GetIcon(GfQuestHandle InQuestHandle);
	static uint16 GetParentQuestId(GfQuestHandle InQuestHandle);
	static uint16 GetNextQuestIdA(GfQuestHandle InQuestHandle);
	static uint16 GetNextQuestIdB(GfQuestHandle InQuestHandle);
	static uint16 GetLinkedQuestId(GfQuestHandle InQuestHandle);
	static uint16 GetCallEventIdA(GfQuestHandle InQuestHandle);
	static uint16 GetCallEventIdB(GfQuestHandle InQuestHandle);
	static bool IsAutoStart(GfQuestHandle InQuestHandle);
	static bool IsDispUI(GfQuestHandle InQuestHandle);
	static uint16 GetPurposeId(GfQuestHandle InQuestHandle);
	static uint16 GetRewardSetA(GfQuestHandle InQuestHandle);
	static uint16 GetRewardSetB(GfQuestHandle InQuestHandle);
	static uint32 GetItemLost(GfQuestHandle InQuestHandle);
	static uint32 GetParentFlagIndex(GfQuestHandle InQuestHandle);
	static uint32 GetChildFlagIndex(GfQuestHandle InQuestHandle);
	static uint32 GetTitleTextId(GfQuestHandle InQuestHandle);
	static uint32 GetSummaryTextId(GfQuestHandle InQuestHandle);
	static uint32 GetHintsId(GfQuestHandle InQuestHandle);
	static uint32 GetResultTextIdA(GfQuestHandle InQuestHandle);
	static uint32 GetResultTextIdB(GfQuestHandle InQuestHandle);
	static uint32 GetCancelCondition(GfQuestHandle InQuestHandle);
	static uint32 GetCountCancel(GfQuestHandle InQuestHandle);
	static uint32 GetTaskPrecondition(uint16 InPurposeId);
	static GfQuestTaskType GetTaskType(uint16 InPurposeId, uint32 InTaskIndex);
	static uint32 GetTaskId(uint16 InPurposeId, uint32 InTaskIndex);
	static uint32 GetTaskConditionId(uint16 InPurposeId, uint32 InTaskIndex);
	static uint32 GetTaskBranch(uint16 InPurposeId, uint32 InTaskIndex);
	static uint32 GetTaskLogTextId(uint16 InPurposeId, uint32 InTaskIndex);
	static uint32 GetTaskFlagIndex(uint16 InPurposeId, uint32 InTaskIndex);
	static bool IsTaskHideUI(uint16 InPurposeId, uint32 InTaskIndex);
	static const GfQuestIndexInfo& GetQuestIndexInfo(GfQuestHandle InQuestHandle);
	static const GfQuestIndexInfo& GetTaskIndexInfo(uint16 InPurposeId);
	static uint32 GetQuestCount(GfQuestCategory InCategory);
	static GfQuestLookupInfo LookupQuestInfo(GfQuestHandle InQuestHandle);
	static GfQuestLookupInfo LookupTaskInfo(uint16 InPurposeId);
	static bool GetQuestByIndex(GfQuestHandle& OutQuestHandle, uint32 InIndex);
	static void IterQuestStart(GfQuestListIter& InOutIter, GfQuestCategory InCategory);
	static bool IterQuestNext(GfQuestListIter& InOutIter, GfQuestHandle& OutQuestHandle);
	static uint32 GetCollectUseFlagIndex(GfQuestHandle InQuestHandle, uint32 InTaskIndex);

	GfQuestListAcc();
	virtual ~GfQuestListAcc() override;
	void AddListCategory(GfQuestCategory InCategory, const bdat::Sheet* InSheet, uint32 InId);
	void AddTaskCategory(GfQuestCategory InCategory, const bdat::Sheet* InSheet, uint32 InId);
	void BuildCollectUseFlagTable();

private:
	GfQuestListInfo QuestInfos[GfQuestCategory_COUNT - 1];
	GfQuestIndexInfo QuestListIdToIndexCategory[GF_QUEST_ID_MAX];
	uint32 QuestCount = 0;
	GfQuestTaskListInfo TaskInfos[GfQuestCategory_COUNT - 1];
	GfQuestIndexInfo PurposeIdToIndexCategory[GF_QUEST_ID_MAX];
	uint32 TaskCount = 0;
	uint16 CollectUseFlagTable[GF_QUEST_ID_MAX][GF_QUEST_TASK_MAX] = {};
	mm::InlineVector<uint16, 1024> CollectUseFlagIndices;
};

MM_NAMESPACE_END()
