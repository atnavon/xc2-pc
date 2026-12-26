#include "GfMenuObjEventTheater.h"

#include "GfBdat_FLD_ConditionList.h"
#include "GfBdat_FLD_ConditionScenario.h"
#include "GfBdat_MNU_EventTheater.h"
#include "GfBdat_MNU_MsgEvthCast.h"
#include "GfBdat_MNU_MsgEvthChapter.h"
#include "GfBdat_MNU_MsgEvthEx.h"
#include "GfBdat_MNU_OptionSound.h"
#include "GfBdat_MSG_menu_ev_theater_ms.h"
#include "GfBdat_MSG_menu_ilust_name.h"
#include "GfBdat_MSG_menu_option_cap_ms.h"
#include "GfBdat_MSG_menu_option_name_ms.h"
#include "GfDataAoc.h"
#include "GfDataBlade.h"
#include "GfDataEvent.h"
#include "GfDataManager.h"
#include "GfDataMap.h"
#include "GfDataMenu.h"
#include "GfDataUtil.h"
#include "GfFieldWeather.h"
#include "GfGameCondition.h"
#include "GfMenuAdapterManager.h"
#include "GfMenuCallManager.h"
#include "GfMenuEventTheaterAdapter.h"
#include "GfMenuIdList.h"
#include "GfMenuManager.h"
#include "GfMenuMsgList.h"
#include "GfMenuObjCommonText.h"
#include "GfMenuObjOperationInfo.h"
#include "GfMenuObjUtil.h"
#include "GfMenuReferenceAdapter.h"
#include "GfMenuReferenceNumber.h"
#include "GfSaveData.h"
#include "GfSaveDataUtil.h"
#include "UIO_mnu079_event_theater.h"

#include "bdat/Sheet.h"

#include "tl/TitleMain.h"
#include "tl/TitleTheaterUtil.h"

#include "ui/InputManager.h"
#include "ui/ObjAcc.h"
#include "ui/SelectObjList.h"

static constexpr uint32 FS_INPUT_TOP = 0;
static constexpr uint32 FS_INPUT_SUB = 1;
static constexpr uint32 FS_INPUT_SELECT = 2;
static constexpr uint32 FS_INPUT_SOUND = 3;

static uint32 SoundOptionIds[] =
{
	1, 2, 9,
};

static uint8 VolumeValueToLevel(uint8 InValue, uint8 InMaxLevel)
{
	if (InValue == UINT8_MAX)
	{
		return InMaxLevel;
	}

	return mm::Math::Round(InValue / (255.0f / InMaxLevel));
}

static uint8 VolumeLevelToValue(uint8 InLevel, uint8 InMaxLevel)
{
	return mm::Math::Trunc(mm::Math::Min(mm::Math::FDiv(InLevel, InMaxLevel), 1.0f) * UINT8_MAX);
}

bool GfMenuObjEventTheater::Attach(GfMenuCallContext* InCallContext)
{
	ui::ObjAcc MainLayAcc(GetAttachedObj(GfMenuCallContextType_EventTheater));

	if (MainLayAcc.IsTerm())
	{
		return false;
	}

	StartCallContext(InCallContext, GfMenuCallContextType_EventTheater, MainLayAcc);

	return true;
}

void GfMenuObjEventTheater::FadeIn(GfMenuCallContext* InCallContext)
{
	if (CheckCallContextNext(InCallContext, GfMenuCallContextType_EventTheater))
	{
		SendEvent(InCallContext->GetObjHandle(), GfMenuObjEvent_EventTheaterFadeIn());
	}
}

void GfMenuObjEventTheater::FadeOut(GfMenuCallContext* InCallContext)
{
	if (CheckCallContextNext(InCallContext, GfMenuCallContextType_EventTheater))
	{
		SendEvent(InCallContext->GetObjHandle(), GfMenuObjEvent_EventTheaterFadeOut());
	}
}

GfMenuObjEventTheater::GfMenuObjEventTheater(ui::ObjHandle InRootHandle)
	: GfMenuObj(InRootHandle)
	, Sequence(this)
{
	GameData = &tl::TitleMain::Get().GetSaveBuffer()->Game;

	SubItemList <<= GfMenuMsgList::Create(MM_TAG_CALL());
	SelectItemList <<= GfMenuIdList::Create(MM_TAG_CALL());
	AddCharList <<= GfMenuIdList::Create(MM_TAG_CALL());

	ui::ListInfoParams AddCharListParams;

	AddCharListParams.PageColumnSize = 3;

	AddCharList->Initialize(GfMem_Program, AddCharListParams);

	CommonBladeVoiceIndexRef <<= GfMenuReferenceNumber::Create(MM_TAG_CALL());
	SoundSettingsRestoreDefaultCallContext <<= GfMenuCallContext::Create(MM_TAG_CALL());
}

GfMenuObjEventTheater::~GfMenuObjEventTheater()
{
}

void GfMenuObjEventTheater::Initialize()
{
	ui::ObjAcc MainLayAcc = RootAcc[LAY_main];

	CreateListener<MainListener>(this, MainLayAcc);
	AttachExternalCall(GfMenuCallContextType_EventTheater, MainLayAcc);

	ui::ObjAcc TopLayAcc = MainLayAcc[LAY_top];

	CreateListener<TopListener>(this, TopLayAcc);
	SetFSInputObj(FS_INPUT_TOP, TopLayAcc);
	SendEvent(TopLayAcc, GfMenuObjEvent_Open());

	ui::ObjAcc SubLayAcc = MainLayAcc[LAY_sub];

	SubItemObjList <<= ui::SelectObjList::Create(MM_TAG_CALL(), GfMem_Program);
	SubItemObjList->PickupObj(SubLayAcc, LAY_sub_item$);

	CreateListener<SubListener>(this, SubLayAcc);
	SetFSInputObj(FS_INPUT_SUB, SubLayAcc);

	GfMenuAdapterManager::BeginAddAfterUpdate();

	ui::ObjAcc SelectLayAcc = MainLayAcc[LAY_select];

	SelectItemObjList <<= ui::SelectObjList::Create(MM_TAG_CALL(), GfMem_Program);
	SelectItemObjList->PickupObj(SelectLayAcc, LAY_select_item$);

	AddCharObjList <<= ui::SelectObjList::Create(MM_TAG_CALL(), GfMem_Program);

	ui::ListInfoParams SelectListParams;

	SelectListParams.PageRowSize = SelectItemObjList->GetSize();

	SelectItemList->Initialize(GfMem_Program, SelectListParams);

	GfMenuEventTheaterAdapter::Create(SelectLayAcc[IMG_select_cur], GfMenuEventTheaterAdapterMode_Img_Thumbnail, SelectItemList, NO_INDEX, false);
	GfMenuEventTheaterAdapter::Create(SelectLayAcc[TXT_select_cur_title], GfMenuEventTheaterAdapterMode_Text_Title, SelectItemList, NO_INDEX, false);

	for (uint32 i = 0; i < SelectItemObjList->GetSize(); ++i)
	{
		if (GfMenuEventTheaterAdapter* Adapter = GfMenuEventTheaterAdapter::Create(SelectLayAcc[IMG_select_item$(i)], GfMenuEventTheaterAdapterMode_Img_Thumbnail, SelectItemList, i, false))
		{
			Adapter->SetLinkDispObjHandle(SelectLayAcc[LAY_select_item$(i)]);
		}
	}

	if (GfMenuReferenceAdapter* Adapter = GfMenuReferenceAdapter::Create(SelectLayAcc[TXT_select_set_bl_voice], CommonBladeVoiceIndexRef, true))
	{
		Adapter->SetNumberOffset(1);
	}

	CreateListener<SelectListener>(this, SelectLayAcc);
	SetFSInputObj(FS_INPUT_SELECT, SelectLayAcc);

	GfMenuAdapterManager::EndAddAfterUpdate();

	CreateListener<PreviewListener>(this, MainLayAcc[LAY_preview]);
	CreateListener<HeaderListener>(this, MainLayAcc[LAY_header]);

	ui::ObjAcc SoundLayAcc = MainLayAcc[LAY_snd];
	uint32 SoundSettingsCount = SoundLayAcc.CountChildren(LAY_snd_item$);

	for (uint32 i = 0; i < SoundSettingsCount; ++i)
	{
		if (uint32 TextId = MNU_OptionSound_name_id(SoundOptionIds[i]))
		{
			SoundLayAcc[TXT_snd_item_name$(i)].SetText(ui::Str(menu_option_name_ms, TextId));
		}
	}

	CreateListener<SoundListener>(this, SoundLayAcc);
	CreateListener<SoundSettingsListener>(this, SoundLayAcc.SearchSibling(LAY_snd_setting));
	SetFSInputObj(FS_INPUT_SOUND, SoundLayAcc);

	const GfOptionsData& ActiveOptionsData = GfSaveDataUtil::GetValidOptionsData();

	EventOptionsData = ActiveOptionsData;
	SavedOptionsData = ActiveOptionsData;

	uint32 VolumeSum = EventOptionsData.VolumeEventCutscene
		+ EventOptionsData.VolumeEventBgm
		+ EventOptionsData.VolumeGameSe
		+ EventOptionsData.VolumePlayerVoice
		+ EventOptionsData.VolumeNarratorVoice
		+ EventOptionsData.VolumeGameEnv
		+ EventOptionsData.VolumeSystem;

	EventOptionsData.VolumeEventCutscene = VolumeSum / 7;
	InitialEventCutsceneVolume = EventOptionsData.VolumeEventCutscene;
	EventCutsceneVolume = EventOptionsData.VolumeEventCutscene;

	ApplySoundOptions();

	SoundSettingsObjList <<= ui::SelectObjList::Create(MM_TAG_CALL(), GfMem_Program);

	DisableFSInput();

	EnabledCategories.Add(GfEventTheaterCategory_ScenarioEvent);

	UpdateSubList(GfEventTheaterCategory_BladeQuest);

	if (SubItemList->GetSize())
	{
		EnabledCategories.Add(GfEventTheaterCategory_BladeQuest);
	}
	else
	{
		TopLayAcc[LAY_top_item$02].SetDisp(false);
	}

	if (GetEventIdList(nullptr, GfEventTheaterCategory_BladeCreate, 0))
	{
		EnabledCategories.Add(GfEventTheaterCategory_BladeCreate);
	}
	else
	{
		TopLayAcc[LAY_top_item$03].SetDisp(false);
	}

	bool bSpecialArtwork = GameData->GameClearCount != 0;

	if (bSpecialArtwork)
	{
		EnabledCategories.Add(GfEventTheaterCategory_SpecialArtwork);
	}

	TopLayAcc[LAY_top_item$04].SetDisp(bSpecialArtwork);

	if (GameData->GameClearCount != 0)
	{
		mm::Bit::Set(UnlockedAddCharBitmap, GfMenuEventTheaterAddChar_Vandamme);
		mm::Bit::Set(UnlockedAddCharBitmap, GfMenuEventTheaterAddChar_Melef);
		mm::Bit::Set(UnlockedAddCharBitmap, GfMenuEventTheaterAddChar_Sieg);
	}
	else
	{
		uint32 Scenario = GfDataUtil::GetScenario(*GameData);

		if (Scenario >= GF_SCENARIO(3, 13))
		{
			mm::Bit::Set(UnlockedAddCharBitmap, GfMenuEventTheaterAddChar_Vandamme);
		}

		if (Scenario >= GF_SCENARIO(4, 58))
		{
			mm::Bit::Set(UnlockedAddCharBitmap, GfMenuEventTheaterAddChar_Melef);
		}
		if (Scenario >= GF_SCENARIO(5, 42))
		{
			mm::Bit::Set(UnlockedAddCharBitmap, GfMenuEventTheaterAddChar_Sieg);
		}
	}

	GfMenuObj::Initialize();
}

void GfMenuObjEventTheater::Finalize()
{
	GfMenuManager::SetTheaterNoTelop(false);

	GfMenuObj::Finalize();
}

void GfMenuObjEventTheater::Update()
{
	Sequence.Update();
}

uint32 GfMenuObjEventTheater::GetEventIdList(GfMenuIdList* InIdList, GfEventTheaterCategory InCategory, uint16 InSubId)
{
	uint32 ItemCount = 0;

	if (InIdList)
	{
		InIdList->Clear();
	}

	for (uint32 IterTheaterId : MNU_EventTheater)
	{
		if (MNU_EventTheater_category(IterTheaterId) != InCategory)
		{
			continue;
		}

		uint32 SortKey = 0;
		uint16 EventId = MNU_EventTheater_event_id(IterTheaterId);

		if (InCategory == GfEventTheaterCategory_ScenarioEvent)
		{
			if (tl::TitleTheaterUtil::IsNeedCheckSavedEvent(EventId))
			{
				if (not tl::TitleTheaterUtil::IsOpenSavedEvent(EventId))
				{
					continue;
				}
			}
			else
			{
				uint32 Scenario = GfDataUtil::GetScenario(*GameData);

				if (GameData->GameClearCount == 0 and MNU_EventTheater_condition(IterTheaterId) > Scenario)
				{
					continue;
				}
			}

			if (MNU_EventTheater_chapter(IterTheaterId) != InSubId)
			{
				continue;
			}
		}
		else if (InCategory == GfEventTheaterCategory_BladeQuest)
		{
			if (not GfDataEvent::IsWatchedEvent(*GameData, EventId))
			{
				continue;
			}

			if (MNU_EventTheater_maincast(IterTheaterId) != InSubId)
			{
				continue;
			}
		}
		else if (InCategory == GfEventTheaterCategory_BladeCreate)
		{
			if (not GfDataEvent::IsWatchedEvent(*GameData, EventId))
			{
				continue;
			}

			SortKey = NO_INDEX;

			if (not IsCommonBladeEvent(IterTheaterId))
			{
				SortKey = GetBladeSortId(MNU_EventTheater_blade_id(IterTheaterId));
			}
		}

		if (uint32 DlcIndex = MNU_EventTheater_in_dlc(IterTheaterId))
		{
			bool bInstalled = false;

			switch (DlcIndex)
			{
				case 1:
					bInstalled = GfDataAoc::IsInstalled(GfDataAocType_RareBladePack);
					break;
				case 3:
					bInstalled = GfDataAoc::IsInstalled(GfDataAocType_ChallengeModePack);
					break;
				case 4:
					bInstalled = GfDataAoc::IsInstalled(GfDataAocType_QuestsPack);
					break;
			}

			if (not bInstalled)
			{
				continue;
			}
		}

		ItemCount++;

		if (InIdList)
		{
			InIdList->AddId(IterTheaterId, SortKey);
		}
	}

	if (InCategory == GfEventTheaterCategory_BladeCreate)
	{
		if (InIdList)
		{
			InIdList->SortByUserData(false);
		}
	}

	return ItemCount;
}

GfMenuEventTheaterEventSettingParams GfMenuObjEventTheater::GetEventSettingParams(uint32 InSelectId) const
{
	GfMenuEventTheaterEventSettingParams SettingParams;

	GfEventTheaterCategory Category = (GfEventTheaterCategory)MNU_EventTheater_category(InSelectId);

	if (not mm::OneOf(Category, GfEventTheaterCategory_ScenarioEvent, GfEventTheaterCategory_BladeQuest))
	{
		return SettingParams;
	}

	uint32 EventId = MNU_EventTheater_event_id(InSelectId);
	uint32 MapId = MNU_EventTheater_map_id(InSelectId);

	SettingParams.FixedTime = MNU_EventTheater_fixed_time(InSelectId);

	if (SettingParams.FixedTime)
	{
		SettingParams.TimeCount = 1;
	}
	else
	{
		SettingParams.TimeCount = 3;
	}

	SettingParams.FixedWeather = tl::TitleMain::Get().GetEventTheaterWeather(EventId);

	if (MapId)
	{
		uint32 EventScenario = MNU_EventTheater_condition(InSelectId);
		bool bCloud2 = false;

		if (Category == GfEventTheaterCategory_ScenarioEvent)
		{
			bCloud2 = GfFieldWeather::IsCloud2Condition(MapId, EventScenario);
		}

		GfMenuEventTheaterWeatherInfo& DefaultWeatherInfo = SettingParams.WeatherInfos.Add();

		DefaultWeatherInfo.Type = bCloud2 ? GfWeatherType_Overcast2 : GfWeatherType_None;
		DefaultWeatherInfo.Time = 0;

		bool bNoDefaultWeather = false;

		for (GfWeatherPreset i = GfWeatherPreset_A; i <= GfWeatherPreset_D; ++i)
		{
			GfWeatherType WeatherType = GfDataMap::GetWeatherType(MapId, i);

			if (WeatherType == GfWeatherType_None)
			{
				continue;
			}

			uint32 PopRate = GfDataMap::GetWeatherPopRate(MapId, i);
			GfTimeRangeFlags TimeBonus = GfDataMap::GetWeatherTimeBonus(MapId, i);
			uint32 ForceOffConditionId = GfDataMap::GetWeatherForceOffCondition(MapId, i);

			if (PopRate == 100)
			{
				bNoDefaultWeather = true;
			}
			else
			{
				if (bCloud2 and WeatherType == GfWeatherType_Overcast)
				{
					continue;
				}

				if (not PopRate and TimeBonus == GfTimeRangeFlag_Any)
				{
					continue;
				}

				if (ForceOffConditionId and Category == GfEventTheaterCategory_ScenarioEvent and IsScenarioCondition(ForceOffConditionId, EventScenario))
				{
					continue;
				}
			}

			GfMenuEventTheaterWeatherInfo& WeatherInfo = SettingParams.WeatherInfos.Add();

			WeatherInfo.Type = WeatherType;

			if (TimeBonus == GfTimeRangeFlag_Night)
			{
				WeatherInfo.Time = 2;
			}
			else
			{
				WeatherInfo.Time = 0;
			}
		}

		if (bNoDefaultWeather)
		{
			SettingParams.WeatherInfos.RemoveAt(0);
		}
	}
	else
	{
		SettingParams.FixedWeather = GfWeatherType(MNU_EventTheater_fixed_weather(InSelectId));
	}

	if (MNU_EventTheater_blade_id(InSelectId))
	{
		SettingParams.bHomuraHikari = true;
	}

	if (MNU_EventTheater_vandamme_in(InSelectId))
	{
		mm::Bit::Set(SettingParams.AddCharBitmap, GfMenuEventTheaterAddChar_Vandamme);
	}

	if (MNU_EventTheater_melef_in(InSelectId))
	{
		mm::Bit::Set(SettingParams.AddCharBitmap, GfMenuEventTheaterAddChar_Melef);
	}

	if (MNU_EventTheater_seeg_in(InSelectId))
	{
		mm::Bit::Set(SettingParams.AddCharBitmap, GfMenuEventTheaterAddChar_Sieg);
	}

	if (MNU_EventTheater_rex_awaking(InSelectId) == 1)
	{
		SettingParams.bRexAwakened = true;
	}

	return SettingParams;
}

void GfMenuObjEventTheater::UpdateSubList(GfEventTheaterCategory InCategory)
{
	if (not SubItemList)
	{
		return;
	}

	switch (InCategory)
	{
		case GfEventTheaterCategory_ScenarioEvent:
		{
			SubItemList->SetSheets(MNU_MsgEvthChapter, menu_ev_theater_ms);

			ui::ListInfoParams ListParams;

			ListParams.PageRowSize = SubItemObjList->GetSize();

			SubItemList->Initialize(GfMem_Program, ListParams);

			const bdat::Sheet* ListSheet = SubItemList->GetListSheet();

			for (uint32 IterListId : ListSheet)
			{
				if (GetEventIdList(nullptr, GfEventTheaterCategory_ScenarioEvent, IterListId))
				{
					SubItemList->AddMsgId(IterListId);
				}
			}

			break;
		}
		case GfEventTheaterCategory_BladeQuest:
		{
			SubItemList->SetSheets(MNU_MsgEvthCast, menu_ev_theater_ms);

			ui::ListInfoParams ListParams;

			ListParams.PageRowSize = SubItemObjList->GetSize();

			SubItemList->Initialize(GfMem_Program, ListParams);

			const bdat::Sheet* ListSheet = SubItemList->GetListSheet();

			for (uint32 IterListId : ListSheet)
			{
				if (GetEventIdList(nullptr, GfEventTheaterCategory_BladeQuest, IterListId))
				{
					static uint32 BladeIds[] =
					{
						GfBladeId_HanaJS,
						GfBladeId_Guren,
						GfBladeId_Djikarao,
						GfBladeId_Vasara,
						GfBladeId_Yuuou,
						GfBladeId_Kubira,
						GfBladeId_Idaten,
						GfBladeId_Hotaru,
						GfBladeId_Kasane,
						GfBladeId_Mikumari,
						GfBladeId_Mikumari,
						GfBladeId_Mikumari,
						GfBladeId_Tokiha,
						GfBladeId_Zakuro,
						GfBladeId_Azami,
						GfBladeId_Nanakoori,
						GfBladeId_Nyuutsu,
						GfBladeId_Uka,
						GfBladeId_Rinne,
						GfBladeId_Musubi,
						GfBladeId_Shiki,
						GfBladeId_Raiko,
						GfBladeId_Yaegiri,
						GfBladeId_Ibuki,
						GfBladeId_KOS_MOS,
						GfBladeId_Teni,
						GfBladeId_Mei,
						GfBladeId_Menou,
						GfBladeId_Tsuki,
						GfBladeId_T_Elos,
						GfBladeId_Hanabuster,
						GfBladeId_Shulk,
						GfBladeId_Fiorung,
						GfBladeId_Kamuya,
						GfBladeId_Hibana,
						GfBladeId_Elma,
					};

					SubItemList->AddMsgId(IterListId, GetBladeSortId(BladeIds[IterListId - 1]));
				}
			}

			SubItemList->SortByUserData(false);

			break;
		}
		case GfEventTheaterCategory_SpecialArtwork:
		{
			SubItemList->SetSheets(MNU_MsgEvthEx, menu_ev_theater_ms);

			ui::ListInfoParams ListParams;

			ListParams.PageRowSize = SubItemObjList->GetSize();

			SubItemList->Initialize(GfMem_Program, ListParams);

			const bdat::Sheet* ListSheet = SubItemList->GetListSheet();

			for (uint32 IterListId : ListSheet)
			{
				SubItemList->AddMsgId(IterListId);
			}

			break;
		}
	}

	SubItemList->SetIndex(0);
}

void GfMenuObjEventTheater::ApplySoundOptions()
{
	if (EventCutsceneVolume > InitialEventCutsceneVolume)
	{
		float Ratio = mm::Math::FDiv(EventCutsceneVolume - InitialEventCutsceneVolume, 255 - InitialEventCutsceneVolume);

		EventOptionsData.VolumeEventCutscene = SavedOptionsData.VolumeEventCutscene + int32((255 - SavedOptionsData.VolumeEventCutscene) * Ratio);
		EventOptionsData.VolumeEventBgm = SavedOptionsData.VolumeEventBgm + int32((255 - SavedOptionsData.VolumeEventBgm) * Ratio);
		EventOptionsData.VolumePlayerVoice = SavedOptionsData.VolumePlayerVoice + int32((255 - SavedOptionsData.VolumePlayerVoice) * Ratio);
		EventOptionsData.VolumeGameEnv = SavedOptionsData.VolumeGameEnv + int32((255 - SavedOptionsData.VolumeGameEnv) * Ratio);
		EventOptionsData.VolumeSystem = SavedOptionsData.VolumeSystem + int32((255 - SavedOptionsData.VolumeSystem) * Ratio);
		EventOptionsData.VolumeGameSe = SavedOptionsData.VolumeGameSe + int32((255 - SavedOptionsData.VolumeGameSe) * Ratio);
		EventOptionsData.VolumeNarratorVoice = SavedOptionsData.VolumeNarratorVoice + int32((255 - SavedOptionsData.VolumeNarratorVoice) * Ratio);
	}
	else if (EventCutsceneVolume < InitialEventCutsceneVolume)
	{
		float Ratio = 1.0f - mm::Math::FDiv(EventCutsceneVolume, InitialEventCutsceneVolume);

		EventOptionsData.VolumeEventCutscene = SavedOptionsData.VolumeEventCutscene - int32(SavedOptionsData.VolumeEventCutscene * Ratio);
		EventOptionsData.VolumeEventBgm = SavedOptionsData.VolumeEventBgm - int32(SavedOptionsData.VolumeEventBgm * Ratio);
		EventOptionsData.VolumePlayerVoice = SavedOptionsData.VolumePlayerVoice - int32(SavedOptionsData.VolumePlayerVoice * Ratio);
		EventOptionsData.VolumeGameEnv = SavedOptionsData.VolumeGameEnv - int32(SavedOptionsData.VolumeGameEnv * Ratio);
		EventOptionsData.VolumeSystem = SavedOptionsData.VolumeSystem - int32(SavedOptionsData.VolumeSystem * Ratio);
		EventOptionsData.VolumeGameSe = SavedOptionsData.VolumeGameSe - int32(SavedOptionsData.VolumeGameSe * Ratio);
		EventOptionsData.VolumeNarratorVoice = SavedOptionsData.VolumeNarratorVoice - int32(SavedOptionsData.VolumeNarratorVoice * Ratio);
	}
	else
	{
		EventOptionsData.VolumeEventCutscene = SavedOptionsData.VolumeEventCutscene;
		EventOptionsData.VolumeEventBgm = SavedOptionsData.VolumeEventBgm;
		EventOptionsData.VolumePlayerVoice = SavedOptionsData.VolumePlayerVoice;
		EventOptionsData.VolumeGameEnv = SavedOptionsData.VolumeGameEnv;
		EventOptionsData.VolumeSystem = SavedOptionsData.VolumeSystem;
		EventOptionsData.VolumeGameSe = SavedOptionsData.VolumeGameSe;
		EventOptionsData.VolumeNarratorVoice = SavedOptionsData.VolumeNarratorVoice;
	}

	EventOptionsData.VolumeEventVoice = mm::Math::Trunc(EventOptionsData.VolumeEventCutscene * 0.875f);
	EventOptionsData.VolumeEventSe = EventOptionsData.VolumeEventVoice;
	EventOptionsData.VolumeGameBgm = EventOptionsData.VolumeEventBgm;
	EventOptionsData.VolumeEnemyVoice = EventOptionsData.VolumePlayerVoice;
	EventOptionsData.VolumeGameWeather = EventOptionsData.VolumeGameEnv;
	EventOptionsData.VolumeMenuBgm = EventOptionsData.VolumeSystem;
}

void GfMenuObjEventTheater::ConvertOptionsToSoundLevels()
{
	SetupSoundLevels();

	SoundSettingsLevels[0].Level = EventOptionsData.Subtitles ? 1 : 2;
	SoundSettingsLevels[1].Level = VolumeValueToLevel(EventOptionsData.VolumeEventCutscene, SoundSettingsLevels[1].MaxLevel);

	if (GfMenuManager::IsEnableVoiceChange())
	{
		SoundSettingsLevels[2].Level = EventOptionsData.VoiceLanguage ? 2 : 1;
	}
	else if (SoundSettingsLevels.GetSize() > 2)
	{
		SoundSettingsLevels[2].Level = 0;
	}
}

void GfMenuObjEventTheater::ConvertSoundLevelsToOptions()
{
	EventOptionsData.Subtitles = SoundSettingsLevels[0].Level == 1;
	EventOptionsData.VolumeEventCutscene = VolumeLevelToValue(SoundSettingsLevels[1].Level, SoundSettingsLevels[1].MaxLevel);

	if (GfMenuManager::IsEnableVoiceChange())
	{
		EventOptionsData.VoiceLanguage = SoundSettingsLevels[2].Level == 2;
	}
}

void GfMenuObjEventTheater::UpdateSoundInfo(uint32 InIndex)
{
	ui::ObjAcc(SoundSettingsInfoTextHandle).SetText(ui::Str(menu_option_cap_ms, MNU_OptionSound_cap_id(SoundOptionIds[InIndex])));
}

void GfMenuObjEventTheater::SetupSoundLevels()
{
	SoundSettingsLevels.Clear();

	for (uint32 i = 0; i < mm::CountOf(SoundOptionIds); ++i)
	{
		if (i == 2 and not GfMenuManager::IsEnableVoiceChange())
		{
			break;
		}

		GfMenuEventTheaterSoundLevel& Level = SoundSettingsLevels.Add();

		Level.Level = MNU_OptionSound_default_level(SoundOptionIds[i]);
		Level.MaxLevel = MNU_OptionSound_max_level(SoundOptionIds[i]);
	}
}

void GfMenuObjEventTheater::RefreshSoundLevels()
{
	for (uint32 i = 0; i < SoundSettingsLevels.GetSize(); ++i)
	{
		const GfMenuEventTheaterSoundLevel& Level = SoundSettingsLevels[i];

		if (Level.MaxLevel == 2)
		{
			RootAcc[TXT_snd_item_param_on$(i)].SetDisp(Level.Level == 1);
			RootAcc[TXT_snd_item_param_off$(i)].SetDisp(Level.Level == 2);
		}
		else
		{
			float Ratio = mm::Math::Sat(mm::Math::FDiv(Level.Level, Level.MaxLevel));

			GfMenuObjUtil::PlaceObjectsHorzRatio(RootAcc[IMG_snd_item_param_base$(i)], RootAcc[IMG_snd_item_param_point$(i)], Ratio, -4);
		}
	}
}

void GfMenuObjEventTheater::SetSoundItemBaseDisp(uint32 InIndex, bool bInEnable)
{
	RootAcc[IMG_snd_item_base$(InIndex)].SetAlpha(bInEnable ? 1.0f : 0.0f);
}

void GfMenuObjEventTheater::SetupSetting()
{
	uint32 SelectId = SelectItemList->GetSelectId();

	GfMenuEventTheaterEventSettingParams SettingParams = GetEventSettingParams(SelectId);

	Settings.Clear();
	WeatherInfos.Clear();
	bTimeFromWeather = false;
	bHomuraHikari = false;
	bRexAwakened = false;
	SelectAddCharBitmap = 0;
	AddCharList->Clear();
	AddCharObjList->Clear();

	if (ActiveCategory == GfEventTheaterCategory_BladeCreate)
	{
		if (IsCommonBladeEvent(SelectId))
		{
			if (SelectId > 365)
			{
				CommonBladeGender = 3;
				CommonBladeFirstIconId = GfIconId_CommonBladeAnimal1;
			}
			else if (SelectId > 358)
			{
				CommonBladeGender = 2;
				CommonBladeFirstIconId = GfIconId_CommonBladeBrute1;
			}
			else if (SelectId > 351)
			{
				CommonBladeGender = 1;
				CommonBladeFirstIconId = GfIconId_CommonBladeFemale1;
			}
			else
			{
				CommonBladeGender = 0;
				CommonBladeFirstIconId = GfIconId_CommonBladeMale1;
			}

			GfMenuObjEventTheaterSetting& ElementSetting = Settings.Add();

			ElementSetting.Count = 7;
			ElementSetting.UpdateCallback.Bind(this, &GfMenuObjEventTheater::UpdateCommonBladeElement);

			GfMenuObjEventTheaterSetting& FaceSetting = Settings.Add();

			FaceSetting.Count = (CommonBladeGender == 3) ? 2 : 4;
			FaceSetting.UpdateCallback.Bind(this, &GfMenuObjEventTheater::UpdateCommonBladeFace);

			GfMenuObjEventTheaterSetting& VoiceSetting = Settings.Add();

			VoiceSetting.Count = (CommonBladeGender >= 2) ? 4 : 12;
			VoiceSetting.UpdateCallback.Bind(this, &GfMenuObjEventTheater::UpdateCommonBladeVoice);
		}
	}
	else
	{
		GfMenuObjEventTheaterSetting& TimeSetting = Settings.Add();

		TimeSetting.Count = SettingParams.TimeCount;
		TimeSetting.UpdateCallback.Bind(this, &GfMenuObjEventTheater::UpdateTime);

		WeatherInfos = SettingParams.WeatherInfos;

		if (not WeatherInfos.IsEmpty())
		{
			if (SettingParams.TimeCount == 1)
			{
				for (auto Iter = WeatherInfos.Iter(); Iter; ++Iter)
				{
					const GfMenuEventTheaterWeatherInfo& WeatherInfo = *Iter;

					if (WeatherInfo.Time and WeatherInfo.Time != SettingParams.FixedTime)
					{
						Iter.RemoveCurrent();
					}
				}
			}
		}
		else
		{
			GfMenuEventTheaterWeatherInfo& WeatherInfo = WeatherInfos.Add();

			WeatherInfo.Type = SettingParams.FixedWeather;
			WeatherInfo.Time = 0;
		}

		GfMenuObjEventTheaterSetting& WeatherSetting = Settings.Add();

		WeatherSetting.Count = WeatherInfos.GetSize();
		WeatherSetting.UpdateCallback.Bind(this, &GfMenuObjEventTheater::UpdateWeather);

		if (ActiveCategory == GfEventTheaterCategory_ScenarioEvent and SettingParams.bHomuraHikari)
		{
			GfMenuObjEventTheaterSetting& HomuraHikariSetting = Settings.Add();

			HomuraHikariSetting.Count = 2;
			HomuraHikariSetting.UpdateCallback.Bind(this, &GfMenuObjEventTheater::UpdateHomuraHikari);
		}

		FixedTime = SettingParams.FixedTime;
		bRexAwakened = SettingParams.bRexAwakened;
	}

	for (uint32 i = 0; i < Settings.GetSize(); ++i)
	{
		UpdateSetting(i, 0, false);
	}
}

void GfMenuObjEventTheater::RefreshSubList()
{
	uint32 SelectIndex = SubItemList->GetIndex(true);

	for (uint32 i = 0; i < SubItemObjList->GetSize(); ++i)
	{
		ui::ObjAcc SubObjAcc(SubItemObjList->GetObj(i));

		if (i >= SubItemList->GetSize())
		{
			SubObjAcc.SetDisp(false);
		}
		else
		{
			SubObjAcc.SetDisp(true);

			ui::Str Text;

			SubItemList->GetText(Text, i, true);

			ui::ObjAcc DefTxtAcc = SubObjAcc[TXT_sub_item_def$(i)];

			DefTxtAcc.SetText(Text);
			DefTxtAcc.SetDisp(i != SelectIndex);

			ui::ObjAcc SelTxtAcc = SubObjAcc[TXT_sub_item_sel$(i)];

			SelTxtAcc.SetText(Text);
			SelTxtAcc.SetDisp(i == SelectIndex);

			ui::ObjAcc BaseImgAcc = SubObjAcc[IMG_sub_item_base$(i)];

			if (i == SelectIndex)
			{
				BaseImgAcc.StartAnimation("select");
			}
			else
			{
				BaseImgAcc.StartAnimation("non");
			}
		}
	}

	ui::ObjAcc SubExLayAcc = RootAcc[LAY_sub_ex];
	bool bSubExDisp = false;

	if (ActiveCategory == GfEventTheaterCategory_SpecialArtwork)
	{
		if (const bdat::Sheet* ListSheet = SubItemList->GetListSheet())
		{
			ui::ObjAcc Name1LayAcc = SubExLayAcc[LAY_sub_ex_name$01];
			ui::ObjAcc Name2LayAcc = SubExLayAcc[LAY_sub_ex_name$02];

			uint32 Name1Id = ListSheet->GetUInt16("Name1", ListSheet->GetFirstRowId() + SelectIndex);

			Name1LayAcc.SetDisp(Name1Id != 0);

			if (Name1LayAcc.IsDisp())
			{
				SubExLayAcc[TXT_sub_ex_name$01].SetText(ui::Str(menu_ilust_name, Name1Id));

				bSubExDisp = true;
			}

			uint32 Name2Id = ListSheet->GetUInt16("Name2", ListSheet->GetFirstRowId() + SelectIndex);

			Name2LayAcc.SetDisp(Name2Id != 0);

			if (Name2LayAcc.IsDisp())
			{
				SubExLayAcc[TXT_sub_ex_name$02].SetText(ui::Str(menu_ilust_name, Name2Id));
			}
		}
	}

	SubExLayAcc.SetDisp(bSubExDisp);
}

void GfMenuObjEventTheater::RefreshSelectList()
{
	int32 SelectIndex = SelectItemList->GetIndex(true);

	for (uint32 i = 0; i < SelectItemObjList->GetSize(); ++i)
	{
		ui::ObjAcc FrameImgAcc(SelectItemObjList->GetObj(i), IMG_select_frame$(i));

		if (i == SelectIndex)
		{
			FrameImgAcc.StartAnimation("select");
		}
		else
		{
			FrameImgAcc.StartAnimation("non");
		}
	}
}

void GfMenuObjEventTheater::RefreshSettings()
{
	ui::ObjAcc SelectLayAcc = RootAcc[LAY_select];
	uint32 SelectId = SelectItemList->GetSelectId();

	if (ActiveCategory == GfEventTheaterCategory_BladeCreate)
	{
		SelectLayAcc[LAY_select_set_ev].SetDisp(false);
		SelectLayAcc[LAY_select_set_bl].SetDisp(IsCommonBladeEvent(SelectId));
	}
	else
	{
		GfMenuEventTheaterEventSettingParams SettingParams = GetEventSettingParams(SelectId);

		SelectLayAcc[LAY_select_set_ev].SetDisp(true);
		SelectLayAcc[LAY_select_set_bl].SetDisp(false);
		SelectLayAcc[LAY_select_set_ev_input$01].SetDisp(not SettingParams.FixedTime);
		SelectLayAcc[LAY_select_set_ev_input$02].SetDisp(SettingParams.WeatherInfos.GetSize() > 0);

		if (ActiveCategory == GfEventTheaterCategory_ScenarioEvent)
		{
			SelectLayAcc[LAY_select_set_ev$03].SetDisp(SettingParams.bHomuraHikari);
			SelectLayAcc[LAY_select_set_ev$04].SetDisp(false);
		}
		else
		{
			SelectLayAcc[LAY_select_set_ev$03].SetDisp(false);

			if (SettingParams.AddCharBitmap)
			{
				if (AddCharObjList->IsEmpty())
				{
					for (uint32 i = 0; i < 3; ++i)
					{
						GfMenuEventTheaterAddChar AddChar = GfMenuEventTheaterAddChar(i);

						if (mm::Bit::Test(UnlockedAddCharBitmap, AddChar) and mm::Bit::Test(SettingParams.AddCharBitmap, AddChar))
						{
							SelectLayAcc[LAY_select_set_ev_dr$(i)].SetDisp(true);

							if (ui::ObjHandle AddCharHandle = SelectLayAcc[LAY_select_set_ev_dr$(i)])
							{
								AddCharObjList->AddObj(AddCharHandle);

								SelectLayAcc[IMG_select_set_ev_dr_select$(i)].SetDisp(false);
								SelectLayAcc[IMG_select_set_ev_dr_check$(i)].SetDisp(true);

								AddCharList->AddId(i);
							}
						}
						else
						{
							SelectLayAcc[LAY_select_set_ev_dr$(i)].SetDisp(false);
						}
					}

					mm::Recti16 PlaceRect1 = SelectLayAcc.GetLayoutRect("selectdriver_2");
					mm::Recti16 PlaceRect2 = SelectLayAcc.GetLayoutRect("selectdriver_3");

					GfMenuObjUtil::PlaceObjectsHorz(AddCharObjList, mm::Recti16::GetCenter(PlaceRect1), PlaceRect2.Pos.X - PlaceRect1.Pos.X);

					AddCharList->SetIndex(0);

					if (mm::Bit::Test(SelectAddCharBitmap, GfMenuEventTheaterAddChar_Vandamme))
					{
						mm::Bit::Clear(SelectAddCharBitmap, GfMenuEventTheaterAddChar_Melef);
						mm::Bit::Clear(SelectAddCharBitmap, GfMenuEventTheaterAddChar_Sieg);
					}
				}

				if (not AddCharObjList->IsEmpty())
				{
					for (uint32 i = 0; i < AddCharList->GetSize(); ++i)
					{
						GfMenuEventTheaterAddChar AddChar = GfMenuEventTheaterAddChar(AddCharList->GetId(i));
						ui::ObjAcc FaceImgAcc = SelectLayAcc[IMG_select_set_ev_dr_face$(AddChar)];

						bool bSelectVandamme = mm::Bit::Test(SelectAddCharBitmap, GfMenuEventTheaterAddChar_Vandamme);
						bool bSelectMelef = mm::Bit::Test(SelectAddCharBitmap, GfMenuEventTheaterAddChar_Melef);
						bool bSelectSieg = mm::Bit::Test(SelectAddCharBitmap, GfMenuEventTheaterAddChar_Sieg);

						if (bSelectVandamme)
						{
							if (AddChar != GfMenuEventTheaterAddChar_Vandamme)
							{
								FaceImgAcc.SetColorMul("gray");
							}
							else
							{
								FaceImgAcc.SetColorMul("white");
							}
						}
						else
						{
							if (AddChar != GfMenuEventTheaterAddChar_Vandamme or (not bSelectMelef and not bSelectSieg))
							{
								FaceImgAcc.SetColorMul("white");
							}
							else
							{
								FaceImgAcc.SetColorMul("gray");
							}
						}

						SelectLayAcc[IMG_select_set_ev_dr_select$(AddChar)].SetDisp(i == AddCharList->GetIndex());
						SelectLayAcc[IMG_select_set_ev_dr_check$(AddChar)].SetDisp(mm::Bit::Test(SelectAddCharBitmap, AddChar));
					}
				}

				SelectLayAcc[IMG_select_set_ev_input_l$04].SetDisp(AddCharObjList->GetSize() > 1);
			}

			SelectLayAcc[LAY_select_set_ev$04].SetDisp(not AddCharObjList->IsEmpty());
		}
	}
}

void GfMenuObjEventTheater::RefreshAddCharOperation()
{
	uint32 TextIndex = 0;

	if (ActiveCategory == GfEventTheaterCategory_BladeQuest and not AddCharObjList->IsEmpty())
	{
		TextIndex = 1;
	}

	GfMenuObjOperationInfo::SetActionText(GetFSInputObj(FS_INPUT_SELECT), ui::InputActionType_Action6, TextIndex);
}

void GfMenuObjEventTheater::UpdateSetting(uint32 InIndex, int32 InChange, bool bInPlaySound)
{
	if (InIndex >= Settings.GetSize())
	{
		return;
	}

	GfMenuObjEventTheaterSetting& Setting = Settings[InIndex];

	if (not Setting.Count)
	{
		return;
	}

	uint32 NewValue = mm::Math::WrapExc(Setting.Value + InChange, 0, Setting.Count);

	if (Setting.UpdateCallback(NewValue))
	{
		if (bInPlaySound and NewValue != Setting.Value)
		{
			GfMenuObjUtil::PlaySeTab();
		}

		Setting.Value = NewValue;
	}
}

bool GfMenuObjEventTheater::UpdateCommonBladeElement(uint32 InIndex)
{
	static uint32 IconIds[] =
	{
		GfIconId_AttributeFire,
		GfIconId_AttributeWater,
		GfIconId_AttributeWind,
		GfIconId_AttributeEarth,
		GfIconId_AttributeVolt,
		GfIconId_AttributeIce,
		GfIconId_AttributeDark,
	};

	RootAcc[IMG_select_set_bl_elem].SetImageIndex(GfDataMenu::GetIconImageIndex(IconIds[InIndex]));

	return true;
}

bool GfMenuObjEventTheater::UpdateCommonBladeFace(uint32 InIndex)
{
	if (CommonBladeFirstIconId == GfIconId_CommonBladeFemale1)
	{
		InIndex = mm::Math::WrapExc(InIndex + 1, 0, GF_BLADE_EXTRA_PART_MAX);
	}

	RootAcc[IMG_select_set_bl_face].SetImageIndex(GfDataMenu::GetIconImageIndex(CommonBladeFirstIconId + InIndex));

	return true;
}

bool GfMenuObjEventTheater::UpdateCommonBladeVoice(uint32 InIndex)
{
	CommonBladeVoiceIndexRef->SetValue(InIndex);

	return true;
}

bool GfMenuObjEventTheater::UpdateHomuraHikari(uint32 InIndex)
{
	static uint32 IconIds[] =
	{
		GfIconId_Homura,
		GfIconId_Hikari,
	};

	RootAcc[IMG_select_set_ev_face].SetImageIndex(GfDataMenu::GetIconImageIndex(IconIds[InIndex]));

	return true;
}

bool GfMenuObjEventTheater::UpdateTime(uint32 InIndex)
{
	if (bTimeFromWeather)
	{
		return false;
	}

	if (FixedTime)
	{
		InIndex = FixedTime - 1;
	}

	static uint32 ImageIndices[] =
	{
		0,
		2,
		3,
	};

	RootAcc[IMG_select_set_ev_timezone].SetImageIndex(ImageIndices[InIndex]);

	return true;
}

bool GfMenuObjEventTheater::UpdateWeather(uint32 InIndex)
{
	if (InIndex < WeatherInfos.GetSize())
	{
		GfWeatherType WeatherType = WeatherInfos[InIndex].Type;
		uint32 WeatherIconId = GfDataMenu::GetWeatherIconId(WeatherType);

		RootAcc[IMG_select_set_ev_weather].SetImageIndex(GfDataMenu::GetIconImageIndex(WeatherIconId));

		uint32 Time = WeatherInfos[InIndex].Time;

		if (Time)
		{
			UpdateTime(Time);

			Settings[0].Value = Time;

			bTimeFromWeather = true;
		}
		else
		{
			bTimeFromWeather = false;
		}

		ui::ObjAcc InputLayAcc = RootAcc[LAY_select_set_ev_input$01];

		if (bTimeFromWeather)
		{
			InputLayAcc.SetColorMul("gray");
			InputLayAcc.SetAlpha(0.5f);
		}
		else
		{
			InputLayAcc.SetColorMul("white");
			InputLayAcc.SetAlpha(1.0f);
		}
	}

	return true;
}

bool GfMenuObjEventTheater::SeqWaitStreaming()
{
	PreviewStreamTime += GfMenuManager::GetUpdateDeltaTime();

	if (PreviewStreamTime < 5.0f and RootAcc[IMG_preview].IsStreaming())
	{
		return false;
	}

	SetCommonFadeIn(RootAcc[LAY_preview], GfMenuCommonFadeType_Left, 1);

	PreviewStreamTime = 0.0f;

	return true;
}

bool GfMenuObjEventTheater::SeqStartInput()
{
	SendEvent(RootAcc[LAY_preview], GfMenuObjEvent_EventTheaterPreviewDispInput());

	return true;
}

static bool IsScenarioConditionInner(uint32 InId, uint32 InScenario)
{
	uint32 ScenarioMin = FLD_ConditionScenario_ScenarioMin(InId);
	uint32 ScenarioMax = FLD_ConditionScenario_ScenarioMax(InId);

	if (ScenarioMax and not mm::Math::IsWithin(InScenario, ScenarioMin, ScenarioMax))
	{
		return false;
	}

	uint32 NotScenarioMin = FLD_ConditionScenario_NotScenarioMin(InId);
	uint32 NotScenarioMax = FLD_ConditionScenario_NotScenarioMax(InId);

	if (NotScenarioMax and mm::Math::IsWithin(InScenario, NotScenarioMin, NotScenarioMax))
	{
		return false;
	}

	if (ScenarioMin == 0 and ScenarioMax == 0 and NotScenarioMin == 0 and NotScenarioMax == 0)
	{
		return false;
	}

	return true;
}

bool GfMenuObjEventTheater::IsScenarioCondition(uint32 InConditionId, uint32 InScenario) const
{
	if (not InConditionId)
	{
		return false;
	}

	if (not FLD_ConditionList_Condition(InConditionId, 0))
	{
		return true;
	}

	uint32 Op = FLD_ConditionList_Premise(InConditionId);

	for (uint32 i = 0; i < FLD_ConditionList_ConditionType_COUNT; ++i)
	{
		uint32 ConditionType = FLD_ConditionList_ConditionType(InConditionId, i);
		uint32 ConditionTableId = FLD_ConditionList_Condition(InConditionId, i);

		if (not ConditionTableId)
		{
			return Op == GfCondOp_And and ConditionType != GfCondType_Never;
		}

		bool bPass;

		if (ConditionType == GfCondType_Scenario)
		{
			bPass = IsScenarioConditionInner(ConditionTableId, InScenario);
		}
		else
		{
			bPass = true;
		}

		if (bPass and Op == GfCondOp_Or)
		{
			return true;
		}
		else if (not bPass and Op == GfCondOp_And)
		{
			return false;
		}
	}

	return true;
}

bool GfMenuObjEventTheater::IsCommonBladeEvent(uint32 InSelectId) const
{
	return (InSelectId - 345) < 22;
}

uint32 GfMenuObjEventTheater::GetBladeSortId(uint32 InBladeId) const
{
	uint32 ListId;
	const bdat::Sheet* Sheet = GfDataMenu::GetBladeDataSheet(InBladeId, ListId);

	return Sheet->GetUInt32(GfDataMenu::GetSortKeyName(), ListId);
}

void GfMenuObjEventTheater::MainListener::ReceiveEvent(const ui::ObjEvent& InEvent, ui::ObjHandle InObjHandle)
{
	ui::ObjAcc MainLayAcc(InObjHandle);

	switch (InEvent.Type)
	{
		case ui::ObjEvent_Initialize::EventType:
		{
			ui::ObjAcc BackgroundImgAcc = MainLayAcc[IMG_bg];

			BackgroundImgAcc.StartAnimation("start");

			HookAnimationEvent(MainLayAcc, BackgroundImgAcc, 0);

			GfMenuObjOperationInfo::Open();
			GfMenuObjOperationInfo::SetGuideDisp(false);

			break;
		}
		case ui::ObjEvent_Terminate::EventType:
		{
			GfMenuObjOperationInfo::Close();

			TermCallContext(MainLayAcc);
			MainLayAcc.SetTerm();

			break;
		}
		case ui::ObjEvent_ControlEnd::EventType:
		{
			const ui::ObjEvent_ControlEnd& Event = InEvent.As<ui::ObjEvent_ControlEnd>();

			if (Event.Param == 1)
			{
				ui::InputManager::Get().SetPriorityMin(ui::Util::GetGroupPriority(ui::GroupType_Menu));

				EnableFSInput(FS_INPUT_SELECT);

				GfMenuObjOperationInfo::Open(GetFSInputObj(FS_INPUT_SELECT));
				GfMenuObjOperationInfo::SetGuideDisp(false);
				GfMenuObjOperationInfo::SetActionEnable(GetFSInputObj(FS_INPUT_SELECT), ui::InputActionType_Select, false);

				This->RefreshAddCharOperation();
			}
			else if (Event.Param == 3)
			{
				ui::InputManager::Get().SetPriorityMin(0);
			}

			break;
		}
		case ui::ObjEvent_AnimationEnd::EventType:
		{
			MainLayAcc[IMG_bg].StartAnimation("loop");

			break;
		}
		case GfMenuObjEvent_EventTheaterSelect::EventType:
		{
			const GfMenuObjEvent_EventTheaterSelect& Event = InEvent.As<GfMenuObjEvent_EventTheaterSelect>();

			uint32 SelectId = This->SelectItemList->GetSelectId();

			GfMenuManager::SetTheaterNoTelop(mm::OneOf(SelectId, 2, 215));

			AddResultCallContext(MainLayAcc, Event.EventId);

			GfEventTheaterParams EventParams;

			if (mm::OneOf(This->ActiveCategory, GfEventTheaterCategory_ScenarioEvent, GfEventTheaterCategory_BladeQuest))
			{
				if (This->Settings[0].Count != 1)
				{
					static uint32 TimeHours[] =
					{
						12,
						18,
						22,
					};

					EventParams.TimeHour = TimeHours[This->Settings[0].Value];
				}
				else if (mm::OneOf(SelectId, 256, 274, 275))
				{
					EventParams.TimeHour = 12;
				}
				else if (SelectId == 230)
				{
					EventParams.TimeHour = 5;
				}

				EventParams.WeatherType = This->WeatherInfos[This->Settings[1].Value].Type;

				if (This->Settings.GetSize() >= 3)
				{
					EventParams.bPneumaNameHikari = This->Settings[2].Value != 0;
				}

				EventParams.bVandamme = mm::Bit::Test(This->SelectAddCharBitmap, GfMenuEventTheaterAddChar_Vandamme);
				EventParams.bMelef = mm::Bit::Test(This->SelectAddCharBitmap, GfMenuEventTheaterAddChar_Melef);
				EventParams.bSieg = mm::Bit::Test(This->SelectAddCharBitmap, GfMenuEventTheaterAddChar_Sieg);
				EventParams.bRexAwakened = This->bRexAwakened;
			}
			else if (This->ActiveCategory == GfEventTheaterCategory_BladeCreate)
			{
				if (This->IsCommonBladeEvent(SelectId))
				{
					static constexpr GfAttribute Attributes[] =
					{
						GfAttribute_Fire,
						GfAttribute_Water,
						GfAttribute_Wind,
						GfAttribute_Earth,
						GfAttribute_Volt,
						GfAttribute_Ice,
						GfAttribute_Dark,
					};

					EventParams.BladeAttribute = Attributes[This->Settings[0].Value];
					EventParams.BladeExtraPartIndex = This->Settings[1].Value;
					EventParams.BladeVoiceIndex = This->Settings[2].Value;
				}
			}

			tl::TitleMain::Get().SetPendingPlayEventParams(EventParams);

			GfMenuObjOperationInfo::Close();

			tl::TitleMain::Get().StopTitleBgm(2.0f);

			GfOptionsData& ActiveOptionsData = GfSaveDataUtil::GetValidOptionsData();

			ActiveOptionsData = This->EventOptionsData;

			break;
		}
		case GfMenuObjEvent_EventTheaterFadeOut::EventType:
		{
			StartPresetControl(MainLayAcc, GfMenuPresetControlBuilder()
				.Alpha()
				.Out()
				.EventParam(3));

			break;
		}
		case GfMenuObjEvent_EventTheaterFadeIn::EventType:
		{
			StartPresetControl(MainLayAcc, GfMenuPresetControlBuilder()
				.Alpha()
				.In()
				.EventParam(1));

			GfMenuManager::SetTheaterNoTelop(false);

			GfOptionsData& ActiveOptionsData = GfSaveDataUtil::GetValidOptionsData();

			ActiveOptionsData = This->SavedOptionsData;

			GfDataManager::SetupOptions(ActiveOptionsData);
			GfSaveDataUtil::ApplyOptionsData();

			tl::TitleMain::Get().PlayTitleBgm();

			break;
		}
		default:
		{
			GfMenuObjListener::ReceiveEvent(InEvent, InObjHandle);

			break;
		}
	}
}

void GfMenuObjEventTheater::TopListener::ReceiveEvent(const ui::ObjEvent& InEvent, ui::ObjHandle InObjHandle)
{
	ui::ObjAcc TopLayAcc(InObjHandle);

	switch (InEvent.Type)
	{
		case ui::ObjEvent_ControlEnd::EventType:
		{
			const ui::ObjEvent_ControlEnd& Event = InEvent.As<ui::ObjEvent_ControlEnd>();

			if (Event.Param == 1)
			{
				EnableFSInput(FS_INPUT_TOP);

				GfMenuObjOperationInfo::Add(TopLayAcc);
			}

			break;
		}
		case ui::ObjEvent_InputSelect::EventType:
		{
			const ui::ObjEvent_InputSelect& Event = InEvent.As<ui::ObjEvent_InputSelect>();

			if (Event.Index != NO_INDEX)
			{
				if (Event.PrevIndex != NO_INDEX)
				{
					GfEventTheaterCategory PrevCategory = This->EnabledCategories[Event.PrevIndex];
					ui::ObjAcc PrevItemImgAcc = TopLayAcc[IMG_top_item_base$(PrevCategory - 1)];

					PrevItemImgAcc.StartAnimation("non");

					TopLayAcc[TXT_top_item_sel$(PrevCategory - 1)].SetDisp(false);
					TopLayAcc[TXT_top_item_def$(PrevCategory - 1)].SetDisp(true);
				}

				GfEventTheaterCategory Category = This->EnabledCategories[Event.Index];
				ui::ObjAcc ItemImgAcc = TopLayAcc[IMG_top_item_base$(Category - 1)];

				ItemImgAcc.StartAnimation("select");

				TopLayAcc[TXT_top_item_sel$(Category - 1)].SetDisp(true);
				TopLayAcc[TXT_top_item_def$(Category - 1)].SetDisp(false);

				This->ActiveCategory = Category;
			}

			if (Event.PrevIndex != NO_INDEX and Event.Index != Event.PrevIndex)
			{
				GfMenuObjUtil::PlaySeCursor();
			}

			break;
		}
		case ui::ObjEvent_InputAction::EventType:
		{
			const ui::ObjEvent_InputAction& Event = InEvent.As<ui::ObjEvent_InputAction>();

			if (Event.Action == ui::InputActionType_Cancel)
			{
				DisableFSInput();

				GfMenuObjOperationInfo::Remove(TopLayAcc);

				CloseFSLayer(TopLayAcc, true, true);

				GfMenuObjUtil::PlaySeCancel();
			}
			else if (Event.Action == ui::InputActionType_Confirm)
			{
				switch (This->ActiveCategory)
				{
					case GfEventTheaterCategory_ScenarioEvent:
					case GfEventTheaterCategory_BladeQuest:
					case GfEventTheaterCategory_SpecialArtwork:
					{
						This->UpdateSubList(This->ActiveCategory);

						SendEvent(TopLayAcc.SearchSibling(LAY_sub), GfMenuObjEvent_Open());

						break;
					};
					case GfEventTheaterCategory_BladeCreate:
					{
						This->GetEventIdList(This->SelectItemList, This->ActiveCategory, 0);

						SendEvent(TopLayAcc.SearchSibling(LAY_select), GfMenuObjEvent_Open());

						break;
					};
				}

				SendEvent(TopLayAcc, GfMenuObjEvent_Close());
				DisableFSInput();

				GfMenuObjOperationInfo::Remove(TopLayAcc);

				GfMenuObjUtil::PlaySeConfirm();
			}

			break;
		}
		case GfMenuObjEvent_Open::EventType:
		{
			StartControl(TopLayAcc, GfMenuControlBuilder()
				.Motion("cmn_fade_motion_lr", "fade_in_l")
				.StartDefault()
				.EventParam(1));

			int32 SelectIndex = 0;

			for (uint32 i = 0; i < This->EnabledCategories.GetSize(); ++i)
			{
				if (This->EnabledCategories[i] == This->ActiveCategory)
				{
					SelectIndex = i;

					break;
				}
			}

			ResetInputSelect(TopLayAcc);
			SetupInputSelect(TopLayAcc, SelectIndex, This->EnabledCategories.GetSize());

			break;
		}
		case GfMenuObjEvent_Close::EventType:
		{
			StartControl(TopLayAcc, GfMenuControlBuilder()
				.Motion("cmn_fade_motion_lr", "fade_out_l")
				.EndDefault()
				.EndHide()
				.EventParam(2));

			break;
		}
		default:
		{
			GfMenuObjListener::ReceiveEvent(InEvent, InObjHandle);

			break;
		}
	}
}

void GfMenuObjEventTheater::SubListener::ReceiveEvent(const ui::ObjEvent& InEvent, ui::ObjHandle InObjHandle)
{
	ui::ObjAcc SubLayAcc(InObjHandle);

	switch (InEvent.Type)
	{
		case ui::ObjEvent_Initialize::EventType:
		{
			SubLayAcc.SetDisp(false);

			break;
		}
		case ui::ObjEvent_ControlEnd::EventType:
		{
			const ui::ObjEvent_ControlEnd& Event = InEvent.As<ui::ObjEvent_ControlEnd>();

			if (Event.Param == 1)
			{
				ResetInputSelect(SubLayAcc);
				SetupInputSelect(SubLayAcc, This->SubItemList);
				EnableFSInput(FS_INPUT_SUB);

				GfMenuObjOperationInfo::Add(SubLayAcc);
			}

			break;
		}
		case ui::ObjEvent_InputSelect::EventType:
		{
			const ui::ObjEvent_InputSelect& Event = InEvent.As<ui::ObjEvent_InputSelect>();

			if (Event.Index != NO_INDEX)
			{
				This->SubItemList->SetIndex(Event.Index);
				This->RefreshSubList();
			}

			if (Event.PrevIndex != NO_INDEX and Event.Index != Event.PrevIndex)
			{
				GfMenuObjUtil::PlaySeCursor();
			}

			break;
		}
		case ui::ObjEvent_InputAction::EventType:
		{
			const ui::ObjEvent_InputAction& Event = InEvent.As<ui::ObjEvent_InputAction>();

			if (Event.Action == ui::InputActionType_Cancel)
			{
				SendEvent(SubLayAcc.SearchSibling(LAY_header), GfMenuObjEvent_Close());
				SendEvent(SubLayAcc.SearchSibling(LAY_top), GfMenuObjEvent_Open());

				GfMenuObjUtil::PlaySeCancel();

				SendEvent(SubLayAcc, GfMenuObjEvent_Close());
				DisableFSInput();

				GfMenuObjOperationInfo::Remove(SubLayAcc);
			}
			else if (Event.Action == ui::InputActionType_Confirm)
			{
				if (This->ActiveCategory == GfEventTheaterCategory_SpecialArtwork)
				{
					SendEvent(SubLayAcc.SearchSibling(LAY_preview), GfMenuObjEvent_EventTheaterPreviewOpen(This->SubItemList->GetSelectId()));
				}
				else
				{
					SendEvent(SubLayAcc.SearchSibling(LAY_select), GfMenuObjEvent_Open());
				}

				GfMenuObjUtil::PlaySeConfirm();

				SendEvent(SubLayAcc, GfMenuObjEvent_Close());
				DisableFSInput();

				GfMenuObjOperationInfo::Remove(SubLayAcc);
			}

			break;
		}
		case GfMenuObjEvent_Open::EventType:
		{
			StartControl(SubLayAcc, GfMenuControlBuilder()
				.Motion("cmn_fade_motion_lr", "fade_in_l")
				.StartDefault()
				.EventParam(1));

			This->RefreshSubList();

			SubLayAcc[LAY_sub_arrow].SetDisp(This->SubItemList->GetSize() > This->SubItemObjList->GetSize());

			SendEvent(SubLayAcc.SearchSibling(LAY_header), GfMenuObjEvent_Open());

			break;
		}
		case GfMenuObjEvent_Close::EventType:
		{
			StartControl(SubLayAcc, GfMenuControlBuilder()
				.Motion("cmn_fade_motion_lr", "fade_out_l")
				.EndDefault()
				.EndHide()
				.EventParam(2));
			DisableFSInput();

			break;
		}
		default:
		{
			GfMenuObjListener::ReceiveEvent(InEvent, InObjHandle);

			break;
		}
	}
}

void GfMenuObjEventTheater::SelectListener::ReceiveEvent(const ui::ObjEvent& InEvent, ui::ObjHandle InObjHandle)
{
	ui::ObjAcc SelectLayAcc(InObjHandle);

	switch (InEvent.Type)
	{
		case ui::ObjEvent_Initialize::EventType:
		{
			SelectLayAcc.SetDisp(false);

			break;
		}
		case ui::ObjEvent_ControlEnd::EventType:
		{
			const ui::ObjEvent_ControlEnd& Event = InEvent.As<ui::ObjEvent_ControlEnd>();

			if (Event.Param == 1)
			{
				EnableFSInput(FS_INPUT_SELECT);

				GfMenuObjOperationInfo::Add(SelectLayAcc);
				GfMenuObjOperationInfo::SetActionEnable(GetFSInputObj(FS_INPUT_SELECT), ui::InputActionType_Select, false);

				This->RefreshAddCharOperation();
			}

			break;
		}
		case ui::ObjEvent_InputSelect::EventType:
		{
			const ui::ObjEvent_InputSelect& Event = InEvent.As<ui::ObjEvent_InputSelect>();

			if (Event.Index != NO_INDEX)
			{
				This->SelectItemList->SetIndex(Event.Index);
				This->RefreshSelectList();

				StartControl(SelectLayAcc[IMG_select_cur], GfMenuControlBuilder()
					.Duration(0.2f)
					.FadeIn());

				This->SetupSetting();
				This->RefreshSettings();
				This->RefreshAddCharOperation();
			}

			if (Event.PrevIndex != NO_INDEX and Event.Index != Event.PrevIndex)
			{
				GfMenuObjUtil::PlaySeCursor();
			}

			break;
		}
		case ui::ObjEvent_InputAction::EventType:
		{
			const ui::ObjEvent_InputAction& Event = InEvent.As<ui::ObjEvent_InputAction>();

			if (Event.Action == ui::InputActionType_Confirm)
			{
				uint32 EventId = MNU_EventTheater_event_id(This->SelectItemList->GetSelectId());

				if (not EventId)
				{
					break;
				}

				SendEvent(SelectLayAcc.GetParentHandle(), GfMenuObjEvent_EventTheaterSelect(EventId));
				DisableFSInput();

				GfMenuObjOperationInfo::Remove(SelectLayAcc);

				GfMenuObjUtil::PlaySeConfirm();
			}
			else if (Event.Action == ui::InputActionType_Cancel)
			{
				switch (This->ActiveCategory)
				{
					case GfEventTheaterCategory_ScenarioEvent:
					case GfEventTheaterCategory_BladeQuest:
					{
						SendEvent(SelectLayAcc.SearchSibling(LAY_sub), GfMenuObjEvent_Open());

						break;
					};
					case GfEventTheaterCategory_BladeCreate:
					case GfEventTheaterCategory_SpecialArtwork:
					{
						SendEvent(SelectLayAcc.SearchSibling(LAY_header), GfMenuObjEvent_Close());
						SendEvent(SelectLayAcc.SearchSibling(LAY_top), GfMenuObjEvent_Open());

						break;
					};
				}

				GfMenuObjUtil::PlaySeCancel();

				SendEvent(SelectLayAcc, GfMenuObjEvent_Close());
				DisableFSInput();

				GfMenuObjOperationInfo::Remove(SelectLayAcc);
			}
			else if (Event.Action == ui::InputActionType_Action1)
			{
				This->UpdateSetting(0, 1, true);
			}
			else if (Event.Action == ui::InputActionType_Action2)
			{
				This->UpdateSetting(0, -1, true);
			}
			else if (Event.Action == ui::InputActionType_Action3)
			{
				This->UpdateSetting(1, 1, true);
			}
			else if (Event.Action == ui::InputActionType_Action4)
			{
				This->UpdateSetting(1, -1, true);
			}
			else if (Event.Action == ui::InputActionType_Action5)
			{
				if (This->ActiveCategory == GfEventTheaterCategory_BladeQuest)
				{
					if (not This->AddCharList)
					{
						break;
					}

					if (This->AddCharList->IsEmpty())
					{
						break;
					}

					uint32 NewIndex = mm::Math::WrapExc(This->AddCharList->GetIndex() + 1, 0, This->AddCharList->GetSize());

					This->AddCharList->SetIndex(NewIndex);
					This->RefreshSettings();
				}
				else
				{
					This->UpdateSetting(2, 1, true);
				}
			}
			else if (Event.Action == ui::InputActionType_Action6)
			{
				if (This->ActiveCategory == GfEventTheaterCategory_BladeQuest)
				{
					if (not This->AddCharList)
					{
						break;
					}

					if (This->AddCharList->IsEmpty())
					{
						break;
					}

					bool bSelectVandamme = mm::Bit::Test(This->SelectAddCharBitmap, GfMenuEventTheaterAddChar_Vandamme);
					bool bSelectMelef = mm::Bit::Test(This->SelectAddCharBitmap, GfMenuEventTheaterAddChar_Melef);
					bool bSelectSieg = mm::Bit::Test(This->SelectAddCharBitmap, GfMenuEventTheaterAddChar_Sieg);
					GfMenuEventTheaterAddChar AddChar = GfMenuEventTheaterAddChar(This->AddCharList->GetSelectId());

					if (AddChar == GfMenuEventTheaterAddChar_Vandamme)
					{
						if (bSelectMelef or bSelectSieg)
						{
							GfMenuObjUtil::PlaySeError();

							break;
						}
					}
					else
					{
						if (bSelectVandamme)
						{
							GfMenuObjUtil::PlaySeError();

							break;
						}
					}

					if (mm::Bit::Toggle(This->SelectAddCharBitmap, AddChar))
					{
						GfMenuObjUtil::PlaySe(GfMenuSeId_SubMenuOpen);
					}
					else
					{
						GfMenuObjUtil::PlaySe(GfMenuSeId_SubMenuClose);
					}

					This->RefreshSettings();
				}
				else if (This->Settings.GetSize() > 2)
				{
					This->UpdateSetting(2, -1, true);
				}
			}
			else if (Event.Action == ui::InputActionType_Start)
			{
				GfMenuObjUtil::PlaySeConfirm();

				SendEvent(SelectLayAcc.SearchSibling(LAY_snd), GfMenuObjEvent_Open());
			}

			break;
		}
		case GfMenuObjEvent_Open::EventType:
		{
			StartPresetControl(SelectLayAcc, GfMenuPresetControlBuilder()
				.Alpha()
				.In()
				.EventParam(1));

			This->GetEventIdList(This->SelectItemList, This->ActiveCategory, This->SubItemList->GetSelectId());

			ResetInputSelect(SelectLayAcc);
			SetupInputSelect(SelectLayAcc, This->SelectItemList);

			SelectLayAcc[LAY_select_arrow].SetDisp(This->SelectItemList->GetSize() > This->SelectItemObjList->GetSize());

			switch (This->ActiveCategory)
			{
				case GfEventTheaterCategory_ScenarioEvent:
				case GfEventTheaterCategory_BladeQuest:
				{
					SendEvent(SelectLayAcc.SearchSibling(LAY_header), GfMenuObjEvent_EventTheaterOpenHeaderSub());

					break;
				};
				case GfEventTheaterCategory_BladeCreate:
				case GfEventTheaterCategory_SpecialArtwork:
				{
					SendEvent(SelectLayAcc.SearchSibling(LAY_header), GfMenuObjEvent_Open());

					break;
				};
			}

			This->SetupSetting();
			This->RefreshSettings();

			break;
		}
		case GfMenuObjEvent_Close::EventType:
		{
			StartPresetControl(SelectLayAcc, GfMenuPresetControlBuilder()
				.Alpha()
				.Out()
				.EventParam(2));

			switch (This->ActiveCategory)
			{
				case GfEventTheaterCategory_ScenarioEvent:
				case GfEventTheaterCategory_BladeQuest:
				{
					SendEvent(SelectLayAcc.SearchSibling(LAY_header), GfMenuObjEvent_EventTheaterCloseHeaderSub());

					break;
				};
			}

			break;
		}
		case GfMenuObjEvent_EventTheaterCloseDialog::EventType:
		{
			EnableFSInput(FS_INPUT_SELECT);

			GfMenuObjOperationInfo::Add(SelectLayAcc);
			GfMenuObjOperationInfo::SetActionEnable(GetFSInputObj(2), ui::InputActionType_Select, false);

			This->RefreshAddCharOperation();

			break;
		}
		default:
		{
			GfMenuObjListener::ReceiveEvent(InEvent, InObjHandle);

			break;
		}
	}
}

void GfMenuObjEventTheater::PreviewListener::ReceiveEvent(const ui::ObjEvent& InEvent, ui::ObjHandle InObjHandle)
{
	ui::ObjAcc PreviewLayAcc(InObjHandle);

	switch (InEvent.Type)
	{
		case ui::ObjEvent_Initialize::EventType:
		{
			PreviewLayAcc.SetDisp(false);

			DisableInput(PreviewLayAcc);

			bInputDisp = false;

			break;
		}
		case ui::ObjEvent_ControlEnd::EventType:
		{
			const ui::ObjEvent_ControlEnd& Event = InEvent.As<ui::ObjEvent_ControlEnd>();

			if (Event.Param == 1)
			{
				EnableInput(PreviewLayAcc);

				This->Sequence.Clear();
				This->Sequence.Wait(60);
				This->Sequence.Call(&GfMenuObjEventTheater::SeqStartInput);
			}

			break;
		}
		case ui::ObjEvent_InputAction::EventType:
		{
			const ui::ObjEvent_InputAction& Event = InEvent.As<ui::ObjEvent_InputAction>();

			if (Event.Action == ui::InputActionType_Cancel)
			{
				SendEvent(PreviewLayAcc.SearchSibling(LAY_sub), GfMenuObjEvent_Open());

				GfMenuObjUtil::PlaySeCancel();

				DisableInput(PreviewLayAcc);
				SendEvent(PreviewLayAcc, GfMenuObjEvent_Close());

				This->Sequence.Clear();

				if (bInputDisp)
				{
					GfMenuObjOperationInfo::Remove(PreviewLayAcc);
				}
				else
				{
					GfMenuObjOperationInfo::Open();
					GfMenuObjOperationInfo::SetGuideDisp(false);
				}
			}

			break;
		}
		case GfMenuObjEvent_EventTheaterPreviewOpen::EventType:
		{
			const GfMenuObjEvent_EventTheaterPreviewOpen& Event = InEvent.As<GfMenuObjEvent_EventTheaterPreviewOpen>();

			uint32 ImageId = This->SubItemList->GetListSheet()->GetUInt16("image_id", Event.SubId);

			PreviewLayAcc[IMG_preview].SetImageIndex(ImageId);

			This->Sequence.Clear();
			This->Sequence.Call(&GfMenuObjEventTheater::SeqWaitStreaming);

			GfMenuObjOperationInfo::Close();

			bInputDisp = false;

			break;
		}
		case GfMenuObjEvent_Close::EventType:
		{
			SetCommonFadeOut(PreviewLayAcc, GfMenuCommonFadeType_Right);

			break;
		}
		case GfMenuObjEvent_EventTheaterPreviewDispInput::EventType:
		{
			GfMenuObjOperationInfo::Open(PreviewLayAcc);
			GfMenuObjOperationInfo::SetGuideDisp(false);

			bInputDisp = true;

			break;
		}
		default:
		{
			GfMenuObjListener::ReceiveEvent(InEvent, InObjHandle);

			break;
		}
	}
}

void GfMenuObjEventTheater::HeaderListener::ReceiveEvent(const ui::ObjEvent& InEvent, ui::ObjHandle InObjHandle)
{
	ui::ObjAcc HeaderLayAcc(InObjHandle);

	switch (InEvent.Type)
	{
		case ui::ObjEvent_Initialize::EventType:
		{
			bOpen = false;

			break;
		}
		case GfMenuObjEvent_Open::EventType:
		{
			if (bOpen)
			{
				break;
			}

			StartControl(HeaderLayAcc[LAY_header_body], GfMenuControlBuilder()
				.Motion("cmn_fade_motion_lr", "fade_in_r")
				.StartDefault());

			ui::ObjAcc BaseImgAcc = HeaderLayAcc[IMG_header_base];

			BaseImgAcc.StartAnimation("fade_in");
			BaseImgAcc.SetDisp(true);

			uint32 ChildCount = HeaderLayAcc.CountChildren(TXT_header_title$);

			for (uint32 i = 0; i < ChildCount; ++i)
			{
				HeaderLayAcc[TXT_header_title$(i)].SetDisp((i + 1) == This->ActiveCategory);
			}

			HeaderLayAcc[LAY_header_item].SetDisp(false);
			HeaderLayAcc[LAY_header_input].SetDisp(false);

			bOpen = true;

			break;
		}
		case GfMenuObjEvent_Close::EventType:
		{
			if (not bOpen)
			{
				break;
			}

			StartControl(HeaderLayAcc[LAY_header_body], GfMenuControlBuilder()
				.Motion("cmn_fade_motion_lr", "fade_out_r")
				.EndDefault()
				.EndHide()
				.EventParam(2));

			HeaderLayAcc[IMG_header_base].StartAnimation("fade_out");

			bOpen = false;

			break;
		}
		case GfMenuObjEvent_EventTheaterOpenHeaderSub::EventType:
		{
			ui::Str Text;

			This->SubItemList->GetSelectText(Text);

			HeaderLayAcc[TXT_header_item].SetText(Text);
			HeaderLayAcc[LAY_header_item].SetDisp(true);
			HeaderLayAcc[LAY_header_input].SetDisp(false);

			uint32 ChildCount = HeaderLayAcc.CountChildren(TXT_header_input$);

			for (uint32 i = 0; i < ChildCount; ++i)
			{
				HeaderLayAcc[TXT_header_input$(i)].SetDisp((i + 1) == This->ActiveCategory);
			}

			break;
		}
		case GfMenuObjEvent_EventTheaterCloseHeaderSub::EventType:
		{
			HeaderLayAcc[LAY_header_item].SetDisp(false);
			HeaderLayAcc[LAY_header_input].SetDisp(false);

			break;
		}
		default:
		{
			GfMenuObjListener::ReceiveEvent(InEvent, InObjHandle);

			break;
		}
	}
}

void GfMenuObjEventTheater::SoundListener::ReceiveEvent(const ui::ObjEvent& InEvent, ui::ObjHandle InObjHandle)
{
	ui::ObjAcc SoundLayAcc(InObjHandle);

	switch (InEvent.Type)
	{
		case ui::ObjEvent_Initialize::EventType:
		{
			SoundLayAcc.SetDisp(false);

			break;
		}
		case ui::ObjEvent_ControlEnd::EventType:
		{
			const ui::ObjEvent_ControlEnd& Event = InEvent.As<ui::ObjEvent_ControlEnd>();

			if (Event.Param == 1)
			{
				if (This->SoundSettingsCursor)
				{
					ResetInputSelect(SoundLayAcc);
					SetupInputSelect(SoundLayAcc, This->SoundSettingsObjList);

					This->SoundSettingsCursor->SetDisp(true);
				}

				EnableFSInput(FS_INPUT_SOUND);
			}
			else if (Event.Param == 2)
			{
				SoundLayAcc.SetDisp(false);
			}

			break;
		}
		case ui::ObjEvent_InputSelect::EventType:
		{
			const ui::ObjEvent_InputSelect& Event = InEvent.As<ui::ObjEvent_InputSelect>();

			if (Event.Index != NO_INDEX and This->SoundSettingsObjList->GetSize())
			{
				This->SoundSettingsObjList->SetIndex(Event.Index);

				if (Event.PrevIndex != NO_INDEX)
				{
					This->SetSoundItemBaseDisp(Event.PrevIndex, true);
				}

				This->SetSoundItemBaseDisp(Event.Index, false);
				This->UpdateSoundInfo(Event.Index);
			}

			if (Event.PrevIndex != NO_INDEX and Event.Index != Event.PrevIndex)
			{
				GfMenuObjUtil::PlaySeCursor();
			}

			break;
		}
		case ui::ObjEvent_InputAction::EventType:
		{
			const ui::ObjEvent_InputAction& Event = InEvent.As<ui::ObjEvent_InputAction>();

			if (Event.Action == ui::InputActionType_Cancel)
			{
				This->ConvertSoundLevelsToOptions();

				This->EventCutsceneVolume = This->EventOptionsData.VolumeEventCutscene;

				SendEvent(SoundLayAcc, GfMenuObjEvent_Close());
				SendEvent(SoundLayAcc.SearchSibling(LAY_select), GfMenuObjEvent_EventTheaterCloseDialog());
				DisableFSInput();

				GfMenuObjOperationInfo::Remove(SoundLayAcc);

				SendEvent(This->SoundSettingsLayoutHandle, GfMenuObjEvent_Close());

				GfMenuObjUtil::PlaySeCancel();

				This->ApplySoundOptions();
			}
			else if (Event.Action == ui::InputActionType_Action1)
			{
				if (Event.SelectIndex != NO_INDEX and Event.SelectIndex < (int32)This->SoundSettingsLevels.GetSize())
				{
					GfMenuEventTheaterSoundLevel& LevelInfo = This->SoundSettingsLevels[Event.SelectIndex];
					uint32 NewLevel = LevelInfo.Level + 1;

					if (NewLevel <= LevelInfo.MaxLevel)
					{
						LevelInfo.Level = NewLevel;

						This->RefreshSoundLevels();

						GfMenuObjUtil::PlaySe(GfMenuSeId_ChangeAmount);
					}
					else if (LevelInfo.MaxLevel == 2)
					{
						LevelInfo.Level = 1;

						This->RefreshSoundLevels();

						GfMenuObjUtil::PlaySe(GfMenuSeId_ChangeAmount);
					}
					else
					{
						LevelInfo.Level = LevelInfo.MaxLevel;

						This->RefreshSoundLevels();

						GfMenuObjUtil::PlaySeError();
					}
				}
			}
			else if (Event.Action == ui::InputActionType_Action2)
			{
				if (Event.SelectIndex != NO_INDEX and Event.SelectIndex < (int32)This->SoundSettingsLevels.GetSize())
				{
					GfMenuEventTheaterSoundLevel& Level = This->SoundSettingsLevels[Event.SelectIndex];

					if (Level.Level > (Level.MaxLevel == 2 ? 1 : 0))
					{
						Level.Level -= 1;

						This->RefreshSoundLevels();

						GfMenuObjUtil::PlaySe(GfMenuSeId_ChangeAmount);
					}
					else if (Level.MaxLevel == 2)
					{
						Level.Level = 2;

						This->RefreshSoundLevels();

						GfMenuObjUtil::PlaySe(GfMenuSeId_ChangeAmount);
					}
					else
					{
						Level.Level = 0;

						This->RefreshSoundLevels();

						GfMenuObjUtil::PlaySeError();
					}
				}
			}
			else if (Event.Action == ui::InputActionType_Action3)
			{
				This->SoundSettingsRestoreDefaultCallContext->Reset();

				GfMenuObjCommonText::Open(This->SoundSettingsRestoreDefaultCallContext, GfMenuCommonWindowId_RestoreToDefault, false);

				SetCallContextEventHandler(This->SoundSettingsRestoreDefaultCallContext, SoundLayAcc);
			}

			break;
		}
		case GfMenuObjEvent_Open::EventType:
		{
			SetCommonFadeIn(SoundLayAcc, GfMenuCommonFadeType_Right, 1);

			This->SoundSettingsCursor = nullptr;
			This->EventOptionsData.VolumeEventCutscene = This->EventCutsceneVolume;

			This->ConvertOptionsToSoundLevels();

			ui::ObjHandle CursorHandle = SoundLayAcc[LAY_snd_item_cursor];

			This->SoundSettingsObjList->Clear();
			This->SoundSettingsObjList->PickupObj(SoundLayAcc, LAY_snd_item$);

			if (not GfMenuManager::IsEnableVoiceChange())
			{
				uint32 VoiceSettingIndex = This->SoundSettingsObjList->GetSize() - 1;
				ui::ObjAcc ItemLayAcc(This->SoundSettingsObjList->GetObj(VoiceSettingIndex));

				ItemLayAcc.SetDisp(false);

				This->SoundSettingsObjList->RemoveContents(VoiceSettingIndex);
			}

			This->SoundSettingsInfoTextHandle = SoundLayAcc[TXT_snd_info];
			This->SoundSettingsLayoutHandle = SoundLayAcc.SearchSibling(LAY_snd_setting);

			if (CursorHandle)
			{
				ui::ControlCursorSelectParams CursorParams;

				CursorParams.Type = ui::ControlCursorSelectType_Center;
				CursorParams.bDockAbsolute = true;

				This->SoundSettingsCursor <<= ui::ControlCursorSelect::Create(MM_TAG_CALL(), CursorHandle, CursorParams, This->SoundSettingsObjList);
			}
			else
			{
				SetupInputSelect(SoundLayAcc, 0, 1);
			}

			if (This->SoundSettingsInfoTextHandle)
			{
				This->UpdateSoundInfo(0);
			}

			This->RefreshSoundLevels();

			GfMenuObjOperationInfo::Add(SoundLayAcc);

			SendEvent(This->SoundSettingsLayoutHandle, GfMenuObjEvent_Open());

			break;
		}
		case GfMenuObjEvent_Close::EventType:
		{
			if (This->SoundSettingsCursor)
			{
				This->SetSoundItemBaseDisp(This->SoundSettingsObjList->GetIndex(), true);
				This->SoundSettingsCursor->SetDisp(false);

				mm::SafeRelease(This->SoundSettingsCursor);
			}

			SetCommonFadeOut(SoundLayAcc, GfMenuCommonFadeType_Right, 2);
			DisableInput(SoundLayAcc);

			break;
		}
		case GfMenuObjEvent_CallContextResult::EventType:
		{
			const GfMenuObjEvent_CallContextResult& Event = InEvent.As<GfMenuObjEvent_CallContextResult>();

			if (Event.Result.Value1 == 0 and Event.Result.Value2 == 0)
			{
				if (Event.Id == This->SoundSettingsRestoreDefaultCallContext->GetId())
				{
					This->SetupSoundLevels();
					This->RefreshSoundLevels();
				}
			}

			break;
		}
		default:
		{
			GfMenuObjListener::ReceiveEvent(InEvent, InObjHandle);

			break;
		}
	}
}

void GfMenuObjEventTheater::SoundSettingsListener::ReceiveEvent(const ui::ObjEvent& InEvent, ui::ObjHandle InObjHandle)
{
	ui::ObjAcc SoundSettingLayAcc(InObjHandle);

	switch (InEvent.Type)
	{
		case ui::ObjEvent_Initialize::EventType:
		{
			SoundSettingLayAcc.SetDisp(false);

			DisableInput(SoundSettingLayAcc);

			break;
		}
		case GfMenuObjEvent_Open::EventType:
		{
			SoundSettingLayAcc.SetDisp(true);

			EnableInput(SoundSettingLayAcc);

			GfMenuObjOperationInfo::Add(SoundSettingLayAcc);

			SetCommonFadeIn(SoundSettingLayAcc, GfMenuCommonFadeType_Alpha);

			break;
		}
		case GfMenuObjEvent_Close::EventType:
		{
			SoundSettingLayAcc.SetDisp(false);

			DisableInput(SoundSettingLayAcc);

			GfMenuObjOperationInfo::Remove(SoundSettingLayAcc);

			SetCommonFadeOut(SoundSettingLayAcc, GfMenuCommonFadeType_Alpha);

			break;
		}
		default:
		{
			GfMenuObjListener::ReceiveEvent(InEvent, InObjHandle);

			break;
		}
	}
}
