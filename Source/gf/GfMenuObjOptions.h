#pragma once

#include "gf.h"

#include "GfMenuObj.h"
#include "GfMenuSequence.h"
#include "GfSaveData.h"

MM_NAMESPACE(gf)

enum GfMenuOptionsCategory : uint8
{
	GfMenuOptionsCategory_Camera,
	GfMenuOptionsCategory_Sound,
	GfMenuOptionsCategory_Display,
	GfMenuOptionsCategory_Game,
	GfMenuOptionsCategory_GameDLC,
	GfMenuOptionsCategory_Difficulty,
	GfMenuOptionsCategory_Brightness,
	GfMenuOptionsCategory_HDR,
	GfMenuOptionsCategory_COUNT,
};

enum GfMenuOptionsSettingType : uint8
{
	GfMenuOptionsSettingType_Slider,
	GfMenuOptionsSettingType_Toggle,
	GfMenuOptionsSettingType_List,
};

struct GfMenuOptionsSettingInfo
{
	uint8 Level = 0;
	uint8 MinLevel = 0;
	uint8 MaxLevel = 0;
	GfMenuOptionsSettingType Type = GfMenuOptionsSettingType(0);
	bool bEnable = true;
};

class GfMenuObjOptions : public GfMenuObj
{
public:
	static bool Attach(GfMenuCallContext* InCallContext);
	static void InitOptionsData(GfOptionsData& InOutOptionsData);
	static void InitDisplayOptions(GfOptionsData& InOutOptionsData);
	static void ApplyWindowOptions(const GfOptionsData& InOptionsData);
	static void ApplyDisplayOptions(const GfOptionsData& InOptionsData);
	static void ApplyQualityOptions(const GfOptionsData& InOptionsData);
	static void GetDefaultSettings(GfMenuOptionsCategory InCategory, mm::InlineVector<GfMenuOptionsSettingInfo, 32>& OutSettings, bool bInIgnoreCondition);
	static void ConvertSettingsToSaveData(GfMenuOptionsCategory InCategory, const mm::InlineVector<GfMenuOptionsSettingInfo, 32>& InSettings, GfOptionsData& OutSaveData);
	static void ConvertSaveDataToSettings(GfMenuOptionsCategory InCategory, const GfOptionsData& InSaveData, mm::InlineVector<GfMenuOptionsSettingInfo, 32>& OutSettings);
	static grlib::FrameGenerationMethod GetFrameGenerationMethod(const GfOptionsData& InOptionsData);
	static fw::LanguageType GetTextLanguage(const GfOptionsData& InOptionsData);
	static GfGameDifficulty GetDifficultyFromIndex(uint32 InIndex);
	static uint32 GetDifficultyIndex(GfGameDifficulty InDifficulty);
	static uint32 GetDifficultyCount();

	explicit GfMenuObjOptions(ui::ObjHandle InRootHandle);
	virtual ~GfMenuObjOptions() override;
	virtual void Initialize() override;
	virtual void Update() override;
	bool IsRestartPending(GfMenuOptionsCategory InCategory) const;
	void ShowRestartNotice(GfMenuOptionsCategory InCategory);
	void UpdateInfo(GfMenuOptionsCategory InCategory, uint32 InIndex);
	void UpdateSettings(GfMenuOptionsCategory InCategory);
	void UpdateAdvancedDifficultySetting();
	void UpdateHDRDetail();
	void UpdateHDRItems();
	void SetItemBaseDisp(GfMenuOptionsCategory InCategory, uint32 InIndex, bool bInEnable);
	bool SeqRestartNotice();
	bool SeqSave();
	bool SeqSaveWait();

private:
	mm::Ref<ui::SelectObjList> SubMenuObjList;
	mm::Ref<ui::SelectObjList> SettingObjList;
	mm::Ref<ui::ControlCursorSelect> Cursor;
	mm::Ref<GfMenuCallContext> ResetDefaultCallContext;
	bool bTitle = false;
	bool bAdvancedGameOption = false;
	bool bAdvancedDifficulty = false;
	bool bRestartNotice = false;
	GfMenuOperationInfoGuideType GuideType;
	const bdat::Sheet* InfoSheet = nullptr;
	ui::ObjHandle InfoTxtHandle;
	ui::ObjHandle SettingsHandle;
	GfMenuOptionsCategory ActiveCategory = GfMenuOptionsCategory(-1);
	mm::InlineVector<GfMenuOptionsSettingInfo, 32> Settings;
	mm::InlineVector<uint8, 16> InvalidListSettingItems;
	GfOptionsData NewOptionsData;
	GfReqHandle SaveReqHandle;
	GfMenuSequence<GfMenuObjOptions, 8> Sequence;

	class MainListener : public GfMenuObjListener<GfMenuObjOptions>
	{
		virtual void ReceiveEvent(const ui::ObjEvent& InEvent, ui::ObjHandle InObjHandle) override;
	};

	class SubMenuListener : public GfMenuObjListener<GfMenuObjOptions>
	{
		virtual void ReceiveEvent(const ui::ObjEvent& InEvent, ui::ObjHandle InObjHandle) override;

		bool bOpen = false;
	};

	class ListListener : public GfMenuObjListener<GfMenuObjOptions>
	{
		virtual void ReceiveEvent(const ui::ObjEvent& InEvent, ui::ObjHandle InObjHandle) override;

		GfMenuOptionsCategory Category = GfMenuOptionsCategory(0);
	};

	class SettingsListener : public GfMenuObjListener<GfMenuObjOptions>
	{
		virtual void ReceiveEvent(const ui::ObjEvent& InEvent, ui::ObjHandle InObjHandle) override;
	};
};

MM_NAMESPACE_END()
