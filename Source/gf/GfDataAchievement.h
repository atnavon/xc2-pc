#pragma once

#include "gf.h"

MM_NAMESPACE(gf)

enum GfBladeAchievementType : uint32
{
	GfBladeAchievementType_Art,
	GfBladeAchievementType_Skill,
	GfBladeAchievementType_FieldSkill,
	GfBladeAchievementType_Key,
};

struct GfBladeAchievementCounts
{
	uint32 All = 0;
	uint32 Male = 0;
	uint32 Female = 0;
	uint32 Animal = 0;
	uint32 Axe = 0;
	uint32 Lance = 0;
	uint32 EtherCannon = 0;
	uint32 Hammer = 0;
	uint32 Katana = 0;
	uint32 Ball = 0;
	uint32 KnuckleClaws = 0;
};

class GfDataAchievement : public mm::NoInstance
{
public:
	static bool GetType(uint32 InLine, GfBladeAchievementType& OutType, uint32& OutIndex);
	static void SetTaskComplete(GfBladeAchievementQuestData& InQuestData, bool bInParent, bool bInComplete);
	static void SetQuestCountComplete(GfBladeAchievementQuestData& InQuestData);
	static void ResetQuestCount(GfBladeAchievementQuestData& InQuestData);
	static bool SetQuestCount(GfBladeAchievementQuestData& InQuestData, uint32 InQuestCount);
	static bool IncreaseQuestCount(GfBladeAchievementQuestData& InQuestData, uint32 InAmount);
	static bool DecreaseQuestCount(GfBladeAchievementQuestData& InQuestData, uint32 InAmount);
	static uint32 GetQuestCount(const GfBladeAchievementQuestData& InQuestData);
	static uint32 GetQuestMax(const GfBladeAchievementQuestData& InQuestData);
	static bool IsQuestCountComplete(const GfBladeAchievementQuestData& InQuestData);
	static uint32 GetTotalFlag8Index(uint32 InStatsId);
	static uint32 GetTotalFlag32Index(uint32 InStatsId);
	static void SetupTotalCount(GfBladeAchievementQuestData& InQuestData);
	static void AddTotalCount(uint32 InStatsId, int32 InCount);
	static void ClearTotalCount(uint32 InStatsId);
	static uint32 GetTotalCount(uint32 InStatsId);
	static void GetAddCount(uint32& OutAddCount, uint32& OutSetCount, uint32 InStatsId, uint32 InCount, uint32 InCountPrev, uint32 InCountMax);
	static bool IsAddAchievementBonusCount(const GfBladeAchievementQuestData& InQuestData);
	static GfBladeAchievementCounts GetBladeCounts(uint32 InExcludeBladeId);
	static uint32 GetTotalCount(const GfBladeAchievementQuestData& InQuestData);
};

MM_NAMESPACE_END()
