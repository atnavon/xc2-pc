#pragma once

#include "gf.h"

#include "GfQuestCommon.h"

MM_NAMESPACE(gf)

class GfDataQuest : public mm::NoInstance
{
public:
	static GfBladeAchievementQuestData* GetAchievementQuestData(GfQuestHandle InQuestHandle);
	static void RegisterAchievementBladeId(uint32 InIndex, uint32 InBladeId);
	static uint32 GetAchievementBladeId(uint32 InIndex);
	static uint32 MakeQuestAchievementIndex(uint32 InBladeId, uint32 InLine, uint32 InLevel);
	static void SetSelectQuest(GfQuestHandle InQuestHandle);
	static void SetScenarioQuest(GfQuestHandle InQuestHandle);
	static GfQuestHandle GetSelectQuest();
	static GfQuestHandle GetScenarioQuest();
	static GfQuestHandle GetParentQuest(GfQuestHandle InQuestHandle);
	static GfQuestHandle GetNextQuestA(GfQuestHandle InQuestHandle);
	static GfQuestHandle GetNextQuestB(GfQuestHandle InQuestHandle);
	static uint32 GetCallEventA(GfQuestHandle InQuestHandle);
	static uint32 GetCallEventB(GfQuestHandle InQuestHandle);
	static GfQuestCategory GetQuestCategory(GfQuestHandle InQuestHandle);
	static GfQuestCategory GetParentQuestCategory(GfQuestHandle InQuestHandle);
	static bool IsDispUI(GfQuestHandle InQuestHandle);
	static uint16 GetPurposeId(GfQuestHandle InQuestHandle);
	static uint16 GetRewardSetA(GfQuestHandle InQuestHandle);
	static uint16 GetRewardSetB(GfQuestHandle InQuestHandle);
	static uint16 GetTaskId(GfQuestHandle InQuestHandle, uint32 InTaskIndex);
	static uint16 GetTaskConditionId(GfQuestHandle InQuestHandle, uint32 InTaskIndex);
	static uint32 GetParentFlagIndex(GfQuestHandle InQuestHandle);
	static uint32 GetChildFlagIndex(GfQuestHandle InQuestHandle);
	static ui::Str GetTitleText(GfQuestHandle InQuestHandle);
	static ui::Str GetSummaryText(GfQuestHandle InQuestHandle);
	static ui::Str GetResultTextA(GfQuestHandle InQuestHandle);
	static ui::Str GetResultTextB(GfQuestHandle InQuestHandle);
	static ui::Str GetTaskLogText(GfQuestHandle InQuestHandle, uint32 InTaskIndex);
	static const bdat::Sheet* GetTextSheet(GfQuestHandle InQuestHandle);
	static const bdat::Sheet* GetTaskTextSheet(uint16 InPurposeId);
};

MM_NAMESPACE_END()
