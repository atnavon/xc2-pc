#pragma once

#include "gf.h"

#include "GfMenuObj.h"
#include "GfMenuSequence.h"
#include "GfSaveData.h"

MM_NAMESPACE(gf)

enum GfMenuEventTheaterAddChar : uint32
{
	GfMenuEventTheaterAddChar_Vandamme,
	GfMenuEventTheaterAddChar_Melef,
	GfMenuEventTheaterAddChar_Sieg,
	GfMenuEventTheaterAddChar_COUNT,
};

struct GfMenuObjEventTheaterSetting
{
	uint32 Count;
	uint32 Value;
	mm::Delegate<bool(uint32)> UpdateCallback;
};

struct GfMenuEventTheaterWeatherInfo
{
	GfWeatherType Type;
	uint16 Time;
};

struct GfMenuEventTheaterSoundLevel
{
	uint8 Level = 0;
	uint8 MaxLevel = 0;
};

struct GfMenuEventTheaterEventSettingParams
{
	uint32 AddCharBitmap = 0;
	bool bHomuraHikari = false;
	bool bRexAwakened = false;
	uint32 TimeCount = 0;
	uint16 FixedTime = 0;
	GfWeatherType FixedWeather = GfWeatherType_None;
	mm::InlineVector<GfMenuEventTheaterWeatherInfo, GfWeatherType_COUNT> WeatherInfos;
};

UI_EVENT1(GfMenuObjEvent_EventTheaterPreviewOpen, 33, uint32, SubId);
UI_EVENT1(GfMenuObjEvent_EventTheaterSelect, 256, uint32, EventId);
UI_EVENT(GfMenuObjEvent_EventTheaterFadeOut, 257);
UI_EVENT(GfMenuObjEvent_EventTheaterFadeIn, 258);
UI_EVENT(GfMenuObjEvent_EventTheaterCloseDialog, 258);
UI_EVENT(GfMenuObjEvent_EventTheaterOpenHeaderSub, 259);
UI_EVENT(GfMenuObjEvent_EventTheaterCloseHeaderSub, 260);
UI_EVENT(GfMenuObjEvent_EventTheaterPreviewDispInput, 261);

class GfMenuObjEventTheater : public GfMenuObj
{
public:
	static bool Attach(GfMenuCallContext* InCallContext);
	static void FadeIn(GfMenuCallContext* InCallContext);
	static void FadeOut(GfMenuCallContext* InCallContext);

	explicit GfMenuObjEventTheater(ui::ObjHandle InRootHandle);
	virtual ~GfMenuObjEventTheater() override;
	virtual void Initialize() override;
	virtual void Finalize() override;
	virtual void Update() override;
	uint32 GetEventIdList(GfMenuIdList* InIdList, GfEventTheaterCategory InCategory, uint16 InSubId);
	GfMenuEventTheaterEventSettingParams GetEventSettingParams(uint32 InSelectId) const;
	void UpdateSubList(GfEventTheaterCategory InCategory);
	void ApplySoundOptions();
	void ConvertOptionsToSoundLevels();
	void ConvertSoundLevelsToOptions();
	void UpdateSoundInfo(uint32 InIndex);
	void SetupSoundLevels();
	void RefreshSoundLevels();
	void SetSoundItemBaseDisp(uint32 InIndex, bool bInEnable);
	void SetupSetting();
	void RefreshSubList();
	void RefreshSelectList();
	void RefreshSettings();
	void RefreshAddCharOperation();
	void UpdateSetting(uint32 InIndex, int32 InChange, bool bInPlaySound);
	bool UpdateCommonBladeElement(uint32 InIndex);
	bool UpdateCommonBladeFace(uint32 InIndex);
	bool UpdateCommonBladeVoice(uint32 InIndex);
	bool UpdateHomuraHikari(uint32 InIndex);
	bool UpdateTime(uint32 InIndex);
	bool UpdateWeather(uint32 InIndex);
	bool SeqWaitStreaming();
	bool SeqStartInput();
	bool IsScenarioCondition(uint32 InConditionId, uint32 InScenario) const;
	bool IsCommonBladeEvent(uint32 InSelectId) const;
	uint32 GetBladeSortId(uint32 InBladeId) const;

private:
	mm::Ref<GfMenuMsgList> SubItemList;
	mm::Ref<ui::SelectObjList> SubItemObjList;
	mm::Ref<GfMenuIdList> SelectItemList;
	mm::Ref<ui::SelectObjList> SelectItemObjList;
	mm::Ref<GfMenuIdList> AddCharList;
	mm::Ref<ui::SelectObjList> AddCharObjList;
	mm::Ref<ui::SelectObjList> SoundSettingsObjList;
	mm::Ref<ui::ControlCursorSelect> SoundSettingsCursor;
	mm::InlineVector<GfMenuEventTheaterSoundLevel, 32> SoundSettingsLevels;
	GfEventTheaterCategory ActiveCategory = GfEventTheaterCategory_ScenarioEvent;
	mm::InlineVector<GfEventTheaterCategory, 8> EnabledCategories;
	uint32 CommonBladeGender = 0;
	uint32 CommonBladeFirstIconId = 0;
	mm::Ref<GfMenuReferenceNumber> CommonBladeVoiceIndexRef;
	uint32 UnlockedAddCharBitmap = 0;
	uint32 SelectAddCharBitmap = 0;
	uint32 FixedTime = 0;
	bool bTimeFromWeather = false;
	bool bHomuraHikari = false;
	bool bRexAwakened = false;
	mm::InlineVector<GfMenuEventTheaterWeatherInfo, GfWeatherType_COUNT> WeatherInfos;
	mm::InlineVector<GfMenuObjEventTheaterSetting, 3> Settings;
	ui::ObjHandle SoundSettingsInfoTextHandle;
	ui::ObjHandle SoundSettingsLayoutHandle;
	mm::Ref<GfMenuCallContext> SoundSettingsRestoreDefaultCallContext;
	GfMenuSequence<GfMenuObjEventTheater, 4> Sequence;
	float PreviewStreamTime = 0.0f;
	GfOptionsData EventOptionsData;
	GfOptionsData SavedOptionsData;
	uint16 InitialEventCutsceneVolume = 0;
	uint16 EventCutsceneVolume = 0;
	GfGameData* GameData = nullptr;

	class MainListener : public GfMenuObjListener<GfMenuObjEventTheater>
	{
		virtual void ReceiveEvent(const ui::ObjEvent& InEvent, ui::ObjHandle InObjHandle) override;
	};

	class TopListener : public GfMenuObjListener<GfMenuObjEventTheater>
	{
		virtual void ReceiveEvent(const ui::ObjEvent& InEvent, ui::ObjHandle InObjHandle) override;
	};

	class SubListener : public GfMenuObjListener<GfMenuObjEventTheater>
	{
		virtual void ReceiveEvent(const ui::ObjEvent& InEvent, ui::ObjHandle InObjHandle) override;
	};

	class SelectListener : public GfMenuObjListener<GfMenuObjEventTheater>
	{
		virtual void ReceiveEvent(const ui::ObjEvent& InEvent, ui::ObjHandle InObjHandle) override;
	};

	class PreviewListener : public GfMenuObjListener<GfMenuObjEventTheater>
	{
		virtual void ReceiveEvent(const ui::ObjEvent& InEvent, ui::ObjHandle InObjHandle) override;

		bool bInputDisp = false;
	};

	class HeaderListener : public GfMenuObjListener<GfMenuObjEventTheater>
	{
		virtual void ReceiveEvent(const ui::ObjEvent& InEvent, ui::ObjHandle InObjHandle) override;

		bool bOpen = false;
	};

	class SoundListener : public GfMenuObjListener<GfMenuObjEventTheater>
	{
		virtual void ReceiveEvent(const ui::ObjEvent& InEvent, ui::ObjHandle InObjHandle) override;
	};

	class SoundSettingsListener : public GfMenuObjListener<GfMenuObjEventTheater>
	{
		virtual void ReceiveEvent(const ui::ObjEvent& InEvent, ui::ObjHandle InObjHandle) override;
	};
};

MM_NAMESPACE_END()
