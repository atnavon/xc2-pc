#pragma once

#include "gf.h"

#include "GfQuestCommon.h"

MM_NAMESPACE(gf)

class GfQuestUtil : public mm::NoInstance
{
public:
	static GfQuestHandle MakeHandle(uint16 InQuestId, uint16 InAchievementIndex = 0);
	static bool IsParent(GfQuestHandle InQuestHandle);
	static bool IsNotOrder(GfQuestHandle InQuestHandle);
	static bool IsOrder(GfQuestHandle InQuestHandle);
	static bool IsComplete(GfQuestHandle InQuestHandle);
	static bool IsDispUI(GfQuestHandle InQuestHandle);
	static bool IsScenario(GfQuestHandle InQuestHandle);
	static bool IsAchievementQuest(GfQuestHandle InQuestHandle);
	static bool IsReduceHpObj(GfObjHandle InObjHandle);
	static uint32 GetFlag2Index(GfQuestHandle InQuestHandle);
	static GfQuestHandle GetParent(GfQuestHandle InQuestHandle);
	static GfQuestHandle GetChild(GfQuestHandle InQuestHandle);
	static GfQuestHandle GetProgressQuest(GfQuestHandle InQuestHandle);
	static uint32 GetTaskCount(GfQuestHandle InQuestHandle);
	static uint32 GetCompleteChildQuestCount(GfQuestHandle InQuestHandle);
	static void SetState(GfQuestHandle InQuestHandle, GfQuestState InState);
	static GfQuestState GetState(GfQuestHandle InQuestHandle);
	static GfQuestState GetState(const GfGameData& InGameData, GfQuestHandle InQuestHandle);
	static void IncreaseFieldSkillTask(uint32 InBladeId, uint32 InFieldSkillId);
	static void AddTaskGenericCount(uint32 InPurposeId, uint32 InTaskIndex, uint32 InCount);
	static bool GetDispCount(uint32& OutCount, uint32& OutMax, const GfBladeAchievementQuestData& InAchievementQuestData);
	static bool GetResultIdea(GfIdea& OutIdea, uint32& OutValue, uint32 InBladeId, uint32 InLine, uint32 InLevel);
	static bool GetReward(GfQuestReward& OutReward, uint32 InRewardId, bool bInNoPrecious);
	static void ExecReward(const GfQuestReward& InReward);
	static ui::Str GetTitleText(GfQuestHandle InQuestHandle);
	static ui::Str GetSummaryText(GfQuestHandle InQuestHandle);
	static ui::Str GetResultText(GfQuestHandle InQuestHandle);
	static GfQuestHandle GetLastOrderParentQuest();
	static GfQuestHandle GetLastOrderCategoryQuest(GfQuestCategory InCategory);
	static GfQuestHandle GetLastOrderInvalidCategoryQuest(GfQuestCategory InCategory);
	static void AddOrderParentQuest(GfQuestHandle InQuestHandle);
	static void RemoveOrderParentQuest(GfQuestHandle InQuestHandle);
	static void ClearOrderParentQuest();
	static void RewardCompleteItem(GfQuestHandle InQuestHandle);
	static uint32 GetTalkNpcTaskIndex(GfQuestHandle InQuestHandle, uint32 InMapId, uint32 InNpcId);
	static void FinishTalkNpc(uint32 InMapId, uint32 InNpcId, GfQuestHandle InExcludeQuestHandle);
	static bool GetDummyTalkGroup(uint32& OutDummyGroupId, uint32& OutIndex, uint32 InMapId, uint32 InNpcId, GfQuestHandle InQuestHandle);
	static void SetDummyTalkGroupFlag(uint32 InDummyGroupId, uint32 InIndex);
	static bool IsDummyTalkGroupFlag(uint32 InDummyGroupId, uint32 InIndex);
	static bool IsEnemyGroup(uint32 InGroupId, uint32 InEnemyId);
	static uint32 GetEnemyPopRemainCount(uint32 InArrangeId);
	static bool GetRequiredCharacters(mm::InlineVector<uint16, 3>& OutCharIds, GfQuestHandle InQuestHandle);
	static GfQuestHandle GetCurrentTreasureBoxWithEvent(GfObjHandle InObjHandle);
	static GfQuestHandle GetCurrentEnemyWithEvent(uint32 InArrangeId);
	static void ApplyNeedFollowQuestTask(GfQuestHandle InQuestHandle);
	static void ApplyNeedFollowQuestState();
	static void SetOrderTiming(GfQuestHandle InQuestHandle);
};

MM_NAMESPACE_END()
