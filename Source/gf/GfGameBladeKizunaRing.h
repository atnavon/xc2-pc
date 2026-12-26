#pragma once

#include "gf.h"

#include "GfQuestCommon.h"
#include "GfSingleton.h"

MM_NAMESPACE(gf)

enum GfBladeAchievementReleaseType : uint8
{
	GfBladeAchievementReleaseType_Invalid,
	GfBladeAchievementReleaseType_Locked,
	GfBladeAchievementReleaseType_Order,
	GfBladeAchievementReleaseType_Complete,
	GfBladeAchievementReleaseType_Clear,
	GfBladeAchievementReleaseType_Default,
};

class GfGameBladeKizunaRing : public GfSingleton<GfGameBladeKizunaRing>
{
public:
	static void ReleaseAchievement(uint32 InBladeId, uint32 InLine, uint32 InLevel);
	static void OrderAchievement(uint32 InBladeId);
	static void OrderAchievement(uint32 InBladeId, uint32 InLine, uint32 InLevel);
	static void RemoveAchievement(uint32 InBladeId);
	static void RefreshAchievementCount(uint32 InBladeId);
	static void RefreshOrderQuestList();
	static GfBladeAchievementReleaseType GetAchievementRelease(uint32 InBladeId, uint32 InLine, uint32 InLevel);
	static ui::Str GetAchievementResultMessage(uint32 InBladeId, uint32 InLine, uint32 InLevel);
	static uint32 GetAchievementIcon(uint32 InBladeId, uint32 InLine, uint32 InLevel);
	static uint32 GetAchievementCategory(uint32 InBladeId, uint32 InLine, uint32 InLevel);
	static uint32 GetAchievementVoiceCategory(uint32 InBladeId, uint32 InLine, uint32 InLevel);
	static uint32 GetAchievementDifficulty(uint32 InBladeId, uint32 InLine, uint32 InLevel);
	static uint32 GetAchievementQuest(uint32 InBladeId, uint32 InLine, uint32 InLevel);
	static uint32 GetAchievementSetCategory(uint32 InBladeId, uint32 InLine);
	static uint32 GetAchievementSetAbilityLevel(uint32 InBladeId, uint32 InLine);
	static uint32 GetSkillLevel(uint32 InBladeId, uint32 InLine, uint32 InLevel);
	static bool IsDispConditionOk(uint32 InBladeId, uint32 InLine, uint32 InLevel);
	static bool IsCompleteLevel(uint32 InBladeId, uint32 InLine, uint32 InLevel);
	static bool IsCompleteLevel(const GfBladeAchievementQuestData& InAchievementQuestData);
	static void CompleteQuest(GfQuestHandle InQuestHandle);
	static bool GetCompleteReward(GfQuestReward& OutReward, uint32 InBladeId);

	GfGameBladeKizunaRing();
	virtual ~GfGameBladeKizunaRing() override;

private:
};

MM_NAMESPACE_END()
