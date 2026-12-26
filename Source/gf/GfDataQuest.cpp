#include "GfDataQuest.h"

#include "GfBdat_MSG_fld_quest_achievement.h"
#include "GfBdat_MSG_fld_quest_blade.h"
#include "GfBdat_MSG_fld_quest_mercenaries.h"
#include "GfBdat_MSG_fld_quest_mini.h"
#include "GfBdat_MSG_fld_quest_normal.h"
#include "GfBdat_MSG_fld_quest.h"
#include "GfDataBlade.h"
#include "GfDataManager.h"
#include "GfQuestListAcc.h"
#include "GfSaveData.h"

static uint16 AchievementBladeIdTable[GF_BLADE_MAX * GF_BLADE_ACHIEV_MAX + 1];

GfBladeAchievementQuestData* GfDataQuest::GetAchievementQuestData(GfQuestHandle InQuestHandle)
{
	if (InQuestHandle.AchievementIndex == 0)
	{
		return nullptr;
	}

	uint32 BladeId = AchievementBladeIdTable[InQuestHandle.AchievementIndex];

	if (not BladeId)
	{
		return nullptr;
	}

	uint32 Index = (InQuestHandle.AchievementIndex - 1) % GF_BLADE_ACHIEV_MAX;
	uint32 Line = Index / GF_BLADE_ACHIEV_LEVEL_MAX;
	uint32 Level = (Index % GF_BLADE_ACHIEV_LEVEL_MAX) + 1;

	GfBladeAchievementData& AchievementData = GfDataBlade::GetAchievementData(BladeId, Line);

	return &AchievementData.Quests[Level - 1];
}

void GfDataQuest::RegisterAchievementBladeId(uint32 InIndex, uint32 InBladeId)
{
	AchievementBladeIdTable[InIndex] = InBladeId;
}

uint32 GfDataQuest::GetAchievementBladeId(uint32 InIndex)
{
	return AchievementBladeIdTable[InIndex];
}

uint32 GfDataQuest::MakeQuestAchievementIndex(uint32 InBladeId, uint32 InLine, uint32 InLevel)
{
	return (GfDataBlade::GetBladeIndex(InBladeId) * GF_BLADE_ACHIEV_MAX) + (InLine * GF_BLADE_ACHIEV_LEVEL_MAX) + InLevel;
}

void GfDataQuest::SetSelectQuest(GfQuestHandle InQuestHandle)
{
	GfDataManager::GetGameData().SelectQuestHandle = InQuestHandle;
}

void GfDataQuest::SetScenarioQuest(GfQuestHandle InQuestHandle)
{
	GfDataManager::GetGameData().ScenarioQuestHandle = InQuestHandle;
}

GfQuestHandle GfDataQuest::GetSelectQuest()
{
	return GfDataManager::GetGameData().SelectQuestHandle;
}

GfQuestHandle GfDataQuest::GetScenarioQuest()
{
	return GfDataManager::GetGameData().ScenarioQuestHandle;
}

GfQuestHandle GfDataQuest::GetParentQuest(GfQuestHandle InQuestHandle)
{
	if (not InQuestHandle)
	{
		return GfQuestHandle();
	}

	GfQuestHandle ParentQuestHandle;

	ParentQuestHandle.Id = GfQuestListAcc::GetParentQuestId(InQuestHandle);
	ParentQuestHandle.AchievementIndex = InQuestHandle.AchievementIndex;

	return ParentQuestHandle;
}

GfQuestHandle GfDataQuest::GetNextQuestA(GfQuestHandle InQuestHandle)
{
	if (not InQuestHandle)
	{
		return GfQuestHandle();
	}

	GfQuestHandle NextQuestHandle;

	NextQuestHandle.Id = GfQuestListAcc::GetNextQuestIdA(InQuestHandle);
	NextQuestHandle.AchievementIndex = InQuestHandle.AchievementIndex;

	if (not NextQuestHandle)
	{
		return GfQuestHandle();
	}

	return NextQuestHandle;
}

GfQuestHandle GfDataQuest::GetNextQuestB(GfQuestHandle InQuestHandle)
{
	if (not InQuestHandle)
	{
		return GfQuestHandle();
	}

	GfQuestHandle NextQuestHandle;

	NextQuestHandle.Id = GfQuestListAcc::GetNextQuestIdB(InQuestHandle);
	NextQuestHandle.AchievementIndex = InQuestHandle.AchievementIndex;

	if (not NextQuestHandle)
	{
		return GfQuestHandle();
	}

	return NextQuestHandle;
}

uint32 GfDataQuest::GetCallEventA(GfQuestHandle InQuestHandle)
{
	if (not InQuestHandle)
	{
		return 0;
	}

	return GfQuestListAcc::GetCallEventIdA(InQuestHandle);
}

uint32 GfDataQuest::GetCallEventB(GfQuestHandle InQuestHandle)
{
	if (not InQuestHandle)
	{
		return 0;
	}

	return GfQuestListAcc::GetCallEventIdB(InQuestHandle);
}

GfQuestCategory GfDataQuest::GetQuestCategory(GfQuestHandle InQuestHandle)
{
	if (not InQuestHandle)
	{
		return GfQuestCategory_None;
	}

	if (InQuestHandle.Id >= 7000)
	{
		return GfQuestCategory_Achievement;
	}

	if (InQuestHandle.Id >= 6000)
	{
		return GfQuestCategory_Mercenaries;
	}

	if (InQuestHandle.Id >= 5000)
	{
		return GfQuestCategory_Blade;
	}

	if (InQuestHandle.Id >= 1000)
	{
		return GfQuestCategory_Side;
	}

	return GfQuestCategory_Scenario;
}

GfQuestCategory GfDataQuest::GetParentQuestCategory(GfQuestHandle InQuestHandle)
{
	if (not InQuestHandle)
	{
		return GfQuestCategory_None;
	}

	if (GfQuestCategory Category = GfQuestListAcc::GetCategory(InQuestHandle))
	{
		return Category;
	}

	return GetQuestCategory(GetParentQuest(InQuestHandle));
}

bool GfDataQuest::IsDispUI(GfQuestHandle InQuestHandle)
{
	if (not InQuestHandle)
	{
		return false;
	}

	return GfQuestListAcc::IsDispUI(InQuestHandle);
}

uint16 GfDataQuest::GetPurposeId(GfQuestHandle InQuestHandle)
{
	if (not InQuestHandle)
	{
		return 0;
	}

	return GfQuestListAcc::GetPurposeId(InQuestHandle);
}

uint16 GfDataQuest::GetRewardSetA(GfQuestHandle InQuestHandle)
{
	if (not InQuestHandle)
	{
		return 0;
	}

	return GfQuestListAcc::GetRewardSetA(InQuestHandle);
}

uint16 GfDataQuest::GetRewardSetB(GfQuestHandle InQuestHandle)
{
	if (not InQuestHandle)
	{
		return 0;
	}

	return GfQuestListAcc::GetRewardSetB(InQuestHandle);
}

uint16 GfDataQuest::GetTaskId(GfQuestHandle InQuestHandle, uint32 InTaskIndex)
{
	uint16 PurposeId = GetPurposeId(InQuestHandle);

	if (not PurposeId)
	{
		return 0;
	}

	uint32 TaskType = GfQuestListAcc::GetTaskType(PurposeId, InTaskIndex);

	if (not TaskType)
	{
		return 0;
	}

	return GfQuestListAcc::GetTaskId(PurposeId, InTaskIndex);
}

uint16 GfDataQuest::GetTaskConditionId(GfQuestHandle InQuestHandle, uint32 InTaskIndex)
{
	uint16 PurposeId = GetPurposeId(InQuestHandle);

	if (not PurposeId)
	{
		return 0;
	}

	return GfQuestListAcc::GetTaskConditionId(PurposeId, InTaskIndex);
}

uint32 GfDataQuest::GetParentFlagIndex(GfQuestHandle InQuestHandle)
{
	if (not InQuestHandle)
	{
		return 0;
	}

	return GfQuestListAcc::GetParentFlagIndex(InQuestHandle);
}

uint32 GfDataQuest::GetChildFlagIndex(GfQuestHandle InQuestHandle)
{
	if (not InQuestHandle)
	{
		return 0;
	}

	return GfQuestListAcc::GetChildFlagIndex(InQuestHandle);
}

ui::Str GfDataQuest::GetTitleText(GfQuestHandle InQuestHandle)
{
	if (not InQuestHandle)
	{
		return ui::Str();
	}

	return ui::Str(GetTextSheet(InQuestHandle), GfQuestListAcc::GetTitleTextId(InQuestHandle));
}

ui::Str GfDataQuest::GetSummaryText(GfQuestHandle InQuestHandle)
{
	if (not InQuestHandle)
	{
		return ui::Str();
	}

	return ui::Str(GetTextSheet(InQuestHandle), GfQuestListAcc::GetSummaryTextId(InQuestHandle));
}

ui::Str GfDataQuest::GetResultTextA(GfQuestHandle InQuestHandle)
{
	if (not InQuestHandle)
	{
		return ui::Str();
	}

	return ui::Str(GetTextSheet(InQuestHandle), GfQuestListAcc::GetResultTextIdA(InQuestHandle));
}

ui::Str GfDataQuest::GetResultTextB(GfQuestHandle InQuestHandle)
{
	if (not InQuestHandle)
	{
		return ui::Str();
	}

	return ui::Str(GetTextSheet(InQuestHandle), GfQuestListAcc::GetResultTextIdB(InQuestHandle));
}

ui::Str GfDataQuest::GetTaskLogText(GfQuestHandle InQuestHandle, uint32 InTaskIndex)
{
	uint16 PurposeId = GetPurposeId(InQuestHandle);

	if (not PurposeId)
	{
		return ui::Str();
	}

	return ui::Str(GetTaskTextSheet(PurposeId), GfQuestListAcc::GetTaskLogTextId(PurposeId, InTaskIndex));
}

const bdat::Sheet* GfDataQuest::GetTextSheet(GfQuestHandle InQuestHandle)
{
	const GfQuestIndexInfo& IndexInfo = GfQuestListAcc::GetQuestIndexInfo(InQuestHandle);

	switch (IndexInfo.Category)
	{
		case GfQuestCategory_Scenario:
			return fld_quest;
		case GfQuestCategory_Blade:
			return fld_quest_blade;
		case GfQuestCategory_Side:
			return IndexInfo.SheetIndex ? fld_quest_normal : fld_quest_mini;
		case GfQuestCategory_Mercenaries:
			return fld_quest_mercenaries;
		case GfQuestCategory_Achievement:
			return fld_quest_achievement;
	}

	return nullptr;
}

const bdat::Sheet* GfDataQuest::GetTaskTextSheet(uint16 InPurposeId)
{
	const GfQuestIndexInfo& IndexInfo = GfQuestListAcc::GetTaskIndexInfo(InPurposeId);

	switch (IndexInfo.Category)
	{
		case GfQuestCategory_Scenario:
			return fld_quest;
		case GfQuestCategory_Blade:
			return fld_quest_blade;
		case GfQuestCategory_Side:
			return IndexInfo.SheetIndex ? fld_quest_normal : fld_quest_mini;
		case GfQuestCategory_Mercenaries:
			return fld_quest_mercenaries;
		case GfQuestCategory_Achievement:
			return fld_quest_achievement;
	}

	return nullptr;
}
