#pragma once

#include "gf.h"

#include "GfMenuAdapter.h"

#include "mm/Function.h"
#include "mm/RTTI.h"

MM_NAMESPACE(gf)

enum GfMenuAchievementAdapterMode : uint32
{
	GfMenuAchievementAdapterMode_Img_AchievementReleaseFlagIcon,
	GfMenuAchievementAdapterMode_Num_AchievementCategory,
	GfMenuAchievementAdapterMode_Text_AchievementTitle,
	GfMenuAchievementAdapterMode_Text_AchievementResult,
	GfMenuAchievementAdapterMode_Img_AchievementIcon,
	GfMenuAchievementAdapterMode_Num_AchievementVoiceCategory,
	GfMenuAchievementAdapterMode_Num_AchievementVoiceAfter,
	GfMenuAchievementAdapterMode_Num_AchievementDifficulty,
	GfMenuAchievementAdapterMode_Num_AchievementQuest,
	GfMenuAchievementAdapterMode_Num_AchievementSetCategory,
	GfMenuAchievementAdapterMode_Num_AchievementSetAbilityLevel,
	GfMenuAchievementAdapterMode_Img_AchievementTypeIcon,
	GfMenuAchievementAdapterMode_Img_AchievementCategoryIcon,
	GfMenuAchievementAdapterMode_Col_AchievementReleaseFlagColor,
	GfMenuAchievementAdapterMode_Num_LearnNum,
	GfMenuAchievementAdapterMode_Num_LearnMax,
	GfMenuAchievementAdapterMode_Num_QuestNum,
	GfMenuAchievementAdapterMode_Num_QuestMax,
	GfMenuAchievementAdapterMode_Text_IdeaText,
	GfMenuAchievementAdapterMode_Img_IdeaIcon,
	GfMenuAchievementAdapterMode_Text_QuestCaption,
	GfMenuAchievementAdapterMode_Text_QuestResult,
	GfMenuAchievementAdapterMode_Img_KeyIcon,
	GfMenuAchievementAdapterMode_Disp_NetabareOk,
};

class IGfMenuAchievementConverter
{
public:
	MM_RTTI(IGfMenuAchievementConverter);

	virtual ~IGfMenuAchievementConverter() = default;
	virtual uint32 GetBladeId() = 0;
	virtual uint32 GetLine() = 0;
	virtual uint32 GetLevel() = 0;
};

class GfMenuAchievementAdapter : public GfMenuAdapter
{
public:
	static GfMenuAchievementAdapter* Create(ui::ObjHandle InObjHandle, GfMenuAchievementAdapterMode InMode, uint32 InBladeId, uint32 InLine, uint32 InLevel, bool bInAutoUpdate);
	static GfMenuAchievementAdapter* CreateFromConverter(ui::ObjHandle InObjHandle, GfMenuAchievementAdapterMode InMode, IGfMenuAchievementConverter* InConverter, bool bInAutoUpdate);
	static GfMenuAchievementAdapter* CreateFromReferenceBlade(ui::ObjHandle InObjHandle, GfMenuAchievementAdapterMode InMode, uint32 InBladeRefIndex, uint32 InLine, uint32 InLevel, bool bInAutoUpdate);
	static GfMenuAchievementAdapter* CreateFromReferenceBladeLineLevel(ui::ObjHandle InObjHandle, GfMenuAchievementAdapterMode InMode, uint32 InBladeRefIndex, uint32 InLineRefIndex, uint32 InLevelRefIndex, bool bInAutoUpdate);

	explicit GfMenuAchievementAdapter(ui::ObjPlugin* InPlugin, bool bInAutoUpdate);
	virtual ~GfMenuAchievementAdapter() override;
	virtual void Update(const fw::UpdateInfo& InUpdateInfo) override;
	bool Update_Img_AchievementReleaseFlagIcon();
	bool Update_Num_AchievementCategory();
	bool Update_Text_AchievementTitle();
	bool Update_Text_AchievementResult();
	bool Update_Img_AchievementIcon();
	bool Update_Num_AchievementVoiceCategory();
	bool Update_Num_AchievementVoiceAfter();
	bool Update_Num_AchievementDifficulty();
	bool Update_Num_AchievementQuest();
	bool Update_Num_AchievementSetCategory();
	bool Update_Num_AchievementSetAbilityLevel();
	bool Update_Img_AchievementTypeIcon();
	bool Update_Img_AchievementCategoryIcon();
	bool Update_Col_AchievementReleaseFlagColor();
	bool Update_Num_LearnNum();
	bool Update_Num_LearnMax();
	bool Update_Num_QuestNum();
	bool Update_Num_QuestMax();
	bool Update_Text_IdeaText();
	bool Update_Img_IdeaIcon();
	bool Update_Text_QuestCaption();
	bool Update_Text_QuestResult();
	bool Update_Img_KeyIcon();
	bool Update_Disp_NetabareOk();

private:
	uint32 BladeId = 0;
	uint32 Line = 0;
	uint32 Level = 0;
	IGfMenuAchievementConverter* Converter = nullptr;
	mm::Delegate<bool()> Callback;
};

MM_NAMESPACE_END()
