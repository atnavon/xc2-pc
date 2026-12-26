#include "GfMenuObjSaveLoad.h"

#include "GfBdat_FLD_maplist.h"
#include "GfBdat_MSG_fld_mapinfo.h"
#include "GfDataMap.h"
#include "GfDataMenu.h"
#include "GfDataUtil.h"
#include "GfGameManager.h"
#include "GfGameSave.h"
#include "GfMenuBladeList.h"
#include "GfMenuCharDataAdapter.h"
#include "GfMenuDriverList.h"
#include "GfMenuFullscreen.h"
#include "GfMenuManager.h"
#include "GfMenuObjCommonText.h"
#include "GfMenuObjFade.h"
#include "GfMenuObjMainMenu.h"
#include "GfMenuObjOperationInfo.h"
#include "GfMenuObjUtil.h"
#include "GfMenuReferenceAdapter.h"
#include "GfMenuReferenceNumber.h"
#include "GfMenuSoundManager.h"
#include "GfReqCommand.h"
#include "GfReqManager.h"
#include "GfSaveDataUtil.h"
#include "UIO_mnu033_save2.h"

#include "tl/TitleMain.h"

#include "ui/ObjAcc.h"
#include "ui/ObjPluginNumber.h"
#include "ui/ObjPluginText.h"
#include "ui/ObjPluginTime.h"
#include "ui/SelectObjList.h"

static constexpr ui::NameList BladeImgLists[] =
{
	IMG_blade1$,
	IMG_blade2$,
	IMG_blade3$,
};

void GfMenuObjSaveLoad::SetChapterSave()
{
	RegisterFSLayerParam(GetFSMenuLayerId(GfFSMenuId_Save), true);
}

void GfMenuObjSaveLoad::SetFadeIn(ui::ObjHandle InObjHandle, uint32 InType)
{
	switch (InType)
	{
		case 0:
		{
			StartPresetControl(InObjHandle, GfMenuPresetControlBuilder()
				.Alpha()
				.In()
				.EventParam(1));

			break;
		}
		case 1:
		{
			StartControl(InObjHandle, GfMenuControlBuilder()
				.Motion("cmn_fade_motion_lr", "fade_in_l_early")
				.StartDefault()
				.EventParam(1));

			break;
		}
		case 2:
		{
			StartControl(InObjHandle, GfMenuControlBuilder()
				.Motion("cmn_fade_motion_lr", "fade_in_r_early")
				.StartDefault()
				.EventParam(1));

			break;
		}
	}
}

void GfMenuObjSaveLoad::SetFadeOut(ui::ObjHandle InObjHandle, uint32 InType)
{
	switch (InType)
	{
		case 0:
		{
			StartPresetControl(InObjHandle, GfMenuPresetControlBuilder()
				.Alpha()
				.Out()
				.EventParam(2));

			break;
		}
		case 1:
		{
			StartControl(InObjHandle, GfMenuControlBuilder()
				.Motion("cmn_fade_motion_lr", "fade_out_l_early")
				.StartDefault()
				.EndDefault()
				.EndHide()
				.EventParam(2));

			break;
		}
		case 2:
		{
			StartControl(InObjHandle, GfMenuControlBuilder()
				.Motion("cmn_fade_motion_lr", "fade_out_r_early")
				.StartDefault()
				.EndDefault()
				.EndHide()
				.EventParam(2));

			break;
		}
	}
}

GfMenuObjSaveLoad::GfMenuObjSaveLoad(ui::ObjHandle InRootHandle)
	: GfMenuObj(InRootHandle)
	, Sequence(this)
{
}

GfMenuObjSaveLoad::~GfMenuObjSaveLoad()
{
}

void GfMenuObjSaveLoad::Initialize()
{
	PopFSLayerParam(LayerId, bChapterSave);

	ui::ObjAcc MainLayAcc = RootAcc[LAY_main];

	CreateListener<MainListener>(this, MainLayAcc);
	AttachExternalCall(GfMenuCallContextType_SaveLoad, MainLayAcc);

	DialogCallContext <<= GfMenuCallContext::Create(MM_TAG_CALL());
	CharObjList <<= ui::SelectObjList::Create(MM_TAG_CALL(), GfMem_Program);
	DriverList <<= GfMenuDriverList::Create(MM_TAG_CALL());

	GfMenuDriverListPartyParams DriverListParams;

	DriverListParams.Type = GfMenuDriverListPartyType_Active;

	DriverList->SetupFromParty(DriverListParams);

	BladeList <<= GfMenuBladeList::Create(MM_TAG_CALL());

	GfMenuBladeListTeamParams BladeListParams;

	BladeListParams.Type = GfMenuBladeListTeamType_Party;
	BladeListParams.bEmptySpots = true;

	BladeList->SetupFromTeam(BladeListParams);

	for (uint32 i = 0; i < GF_PARTY_ACTIVE_MAX; ++i)
	{
		DriverLevelRef[i] <<= GfMenuReferenceNumber::Create(MM_TAG_CALL());
		DriverLevelRef[i]->SetValue(1);
	}

	RootAcc[IMG_clear_mark].SetDisp(GfGameManager::IsClearGame());

	GfMenuObj::Initialize();
}

void GfMenuObjSaveLoad::Update()
{
	Sequence.Update();
}

void GfMenuObjSaveLoad::SetupSave(ui::ObjAcc InMainLayAcc)
{
	for (uint32 i = 0; i < GF_PARTY_ACTIVE_MAX; ++i)
	{
		GfMenuCharDataAdapter::CreateFromDriverList(InMainLayAcc[TXT_char_name$(i)], GfMenuCharDataAdapterMode_Text_Name, DriverList, i, false);
		GfMenuReferenceAdapter::Create(InMainLayAcc[TXT_lv_num$(i)], DriverLevelRef[i], false);
	}

	DatePlugin = ui::ObjPluginTime::Create(InMainLayAcc[TXT_year_num], ui::ObjTimeFormat_DayMonthYear);
	TimePlugin = ui::ObjPluginTime::Create(InMainLayAcc[TXT_time_num], ui::ObjTimeFormat_HourMinute);
	ProgressPlugin = ui::ObjPluginNumber::Create(InMainLayAcc[TXT_progress]);
	ElapsedTimePlugin = ui::ObjPluginTime::Create(InMainLayAcc[TXT_game_time], ui::ObjTimeFormat_ElapsedHourMinuteSecond);
	AreaPlugin = ui::ObjPluginText::Create(InMainLayAcc[TXT_area]);
}

void GfMenuObjSaveLoad::RefreshSave(ui::ObjAcc InMainLayAcc, bool bInNewSave)
{
	tl::TitleMain* TitleMain = tl::TitleMain::GetPtr();
	const GfSaveData* SaveBuffer;

	if (TitleMain and TitleMain->GetSaveBuffer()->System.Magic == GF_SAVE_DATA_MAGIC)
	{
		SaveBuffer = TitleMain->GetSaveBuffer();
	}
	else
	{
		SaveBuffer = &GfGameSave::GetSaveData();
	}

	GfSaveDataMenuInfo SaveInfo;

	GfSaveDataUtil::GetSaveDataMenuInfo(SaveInfo);

	bool bValidSave = bInNewSave or not SaveInfo.bInvalidSave;

	if (not bValidSave)
	{
		for (uint32 i = 0; i < GF_PARTY_ACTIVE_MAX; ++i)
		{
			SaveInfo.Drivers[i].DriverId = 0;
		}

		InMainLayAcc[LAY_dr0].SetDisp(true);
		InMainLayAcc[LAY_dr2].SetDisp(false);
		InMainLayAcc[LAY_dr3].SetDisp(true);
	}

	InMainLayAcc[LAY_time_data].SetDisp(bValidSave);
	InMainLayAcc[LAY_progress_data].SetDisp(bValidSave);
	InMainLayAcc[LAY_game_time_data].SetDisp(bValidSave);
	InMainLayAcc[LAY_area_data].SetDisp(bValidSave);

	DriverList->Clear();
	BladeList->Clear();

	for (uint32 i = 0; i < GF_PARTY_ACTIVE_MAX; ++i)
	{
		const GfSaveDataMenuDriverInfo& DriverInfo = SaveInfo.Drivers[i];
		uint32 DriverId = DriverInfo.DriverId;

		DriverList->AddContents(GfMenuDriverInfo(DriverId));

		uint32 DriverFaceIconId = GfMenuObjUtil::GetFaceIconId(SaveBuffer->Game, GfObjType_Driver, DriverId);

		InMainLayAcc[IMG_driver$(i)].SetImageIndex(GfDataMenu::GetIconImageIndex(DriverFaceIconId));

		uint32 BladeSlotCount = GfMenuObjUtil::GetBladeSlotCount();

		for (uint32 j = 0; j < BladeSlotCount; ++j)
		{
			uint32 BladeId = DriverInfo.BladeIds[(DriverInfo.BladeSlot + j) % BladeSlotCount];

			BladeList->AddContents(GfMenuBladeInfo(BladeId));

			ui::ObjAcc BladeImgAcc = InMainLayAcc[BladeImgLists[j](i)];

			if (GfMenuObjUtil::IsValidBlade(BladeId))
			{
				uint32 BladeFaceIconId = GfMenuObjUtil::GetFaceIconId(SaveBuffer->Game, GfObjType_Blade, BladeId);

				BladeImgAcc.SetImageIndex(GfDataMenu::GetIconImageIndex(BladeFaceIconId));
				BladeImgAcc.SetDisp(true);
			}
			else
			{
				BladeImgAcc.SetDisp(false);
			}
		}

		for (uint32 j = BladeSlotCount; j < GF_DRIVER_BLADE_SLOT_MAX; ++j)
		{
			BladeList->AddContents(GfMenuBladeInfo());

			InMainLayAcc[BladeImgLists[j](i)].SetDisp(false);
		}
	}

	DatePlugin->SetYear(SaveInfo.SaveTime.Year);
	DatePlugin->SetMonth(SaveInfo.SaveTime.Month);
	DatePlugin->SetDay(SaveInfo.SaveTime.Day);
	TimePlugin->SetHour(SaveInfo.SaveTime.Hour);
	TimePlugin->SetMinute(SaveInfo.SaveTime.Minute);
	ProgressPlugin->SetNumber(SaveInfo.Chapter);
	ElapsedTimePlugin->SetElapsedHour(SaveInfo.ElapsedTime.Hour);
	ElapsedTimePlugin->SetMinute(SaveInfo.ElapsedTime.Minute);
	ElapsedTimePlugin->SetSecond(SaveInfo.ElapsedTime.Second);

	if (uint32 MapId = GfDataMap::GetMapId(SaveInfo.MapJumpId))
	{
		if (SaveInfo.Scenario == GF_SCENARIO(9, 38))
		{
			MapId = GfMapId_WorldTree;
		}

		ui::Str MapName(fld_mapinfo, FLD_maplist_nameID(MapId));

		AreaPlugin->SetText(MapName);
	}

	uint32 DriverCount = 0;

	for (uint32 i = 0; i < GF_PARTY_ACTIVE_MAX; ++i)
	{
		if (SaveInfo.Drivers[i].DriverId)
		{
			DriverLevelRef[i]->SetValue(SaveInfo.Drivers[i].Level);

			DriverCount++;
		}
	}

	CharObjList->Clear();

	for (uint32 i = 0; i < GF_PARTY_ACTIVE_MAX; ++i)
	{
		ui::ObjAcc CharLayAcc = InMainLayAcc[LAY_char$(i)];

		if (i < DriverCount)
		{
			CharObjList->AddContents(CharLayAcc);

			CharLayAcc.SetDisp(true);
		}
		else
		{
			CharLayAcc.SetDisp(false);
		}
	}

	InMainLayAcc[LAY_dr0].SetDisp(DriverCount == 0);
	InMainLayAcc[LAY_dr2].SetDisp(DriverCount == 2);
	InMainLayAcc[LAY_dr3].SetDisp(DriverCount == 3);

	mm::Recti16 PlaceRect1 = InMainLayAcc.GetLayoutRect("sv_icon_grp01");
	mm::Recti16 PlaceRect2 = InMainLayAcc.GetLayoutRect("sv_icon_grp02");

	GfMenuObjUtil::PlaceObjectsHorz(CharObjList, mm::Recti16::GetCenter(PlaceRect2), PlaceRect2.Pos.X - PlaceRect1.Pos.X - 1);
}

bool GfMenuObjSaveLoad::SeqSave()
{
	DisableInput(RootAcc[LAY_main]);

	GfMenuObjMainMenu::SetCloseKeyEnable(false);

	SaveReqHandle = GfReqCommand::ReqSave(GF_SAVE_SLOT_AUTO);

	GfMenuObjFade::DispSaving(true, 0);

	return true;
}

bool GfMenuObjSaveLoad::SeqSaveWait()
{
	if (GfReqManager::IsValid(SaveReqHandle))
	{
		return false;
	}

	GfMenuObjUtil::PlaySe(GfMenuSeId_Save);
	GfMenuObjFade::DispSaving(false, 0);

	ui::ObjAcc MainLayAcc = RootAcc[LAY_main];

	RefreshSave(MainLayAcc, true);

	GfMenuObjMainMenu::SetCloseKeyEnable(true);

	EnableInput(MainLayAcc);

	SaveReqHandle = GfReqHandle();

	return true;
}

bool GfMenuObjSaveLoad::SeqSaveWaitToClose()
{
	if (GfReqManager::IsValid(SaveReqHandle))
	{
		return false;
	}

	GfMenuObjUtil::PlaySe(GfMenuSeId_Save);
	GfMenuObjFade::DispSaving(false, 0);

	ui::ObjAcc MainLayAcc = RootAcc[LAY_main];

	RefreshSave(MainLayAcc, true);

	GfMenuObjMainMenu::SetCloseKeyEnable(true);

	SendEvent(MainLayAcc, GfMenuObjEvent_Close());

	SaveReqHandle = GfReqHandle();

	return true;
}

void GfMenuObjSaveLoad::MainListener::ReceiveEvent(const ui::ObjEvent& InEvent, ui::ObjHandle InObjHandle)
{
	ui::ObjAcc MainLayAcc(InObjHandle);

	switch (InEvent.Type)
	{
		case ui::ObjEvent_Initialize::EventType:
		{
			This->SetupSave(MainLayAcc);
			This->RefreshSave(MainLayAcc, false);

			if (This->bChapterSave)
			{
				GfMenuObjOperationInfo::Open(MainLayAcc);
				GfMenuObjOperationInfo::SetGuideText(GfMenuOperationGuideId_SaveGameProgress, GfMenuOperationInfoGuideType_Top);
				GfMenuSoundManager::FadeOutFieldBgm(0.5f);
			}
			else
			{
				GfMenuObjOperationInfo::Add(MainLayAcc);
				GfMenuObjMainMenu::SetSubIndexText(GfMenuMainSubContentsId_SaveGame);
				GfMenuObjOperationInfo::SetGuideText(GfMenuOperationGuideId_SaveGameProgress, GfMenuOperationInfoGuideType_MainMenu);
			}

			SetFadeIn(MainLayAcc, 2);

			break;
		}
		case ui::ObjEvent_ControlEnd::EventType:
		{
			const ui::ObjEvent_ControlEnd& Event = InEvent.As<ui::ObjEvent_ControlEnd>();

			if (Event.Param == 2)
			{
				ReturnFSLayer(This->RootAcc, GfMenuFullscreen::GetLayerIndex(This->LayerId));
			}

			break;
		}
		case ui::ObjEvent_InputAction::EventType:
		{
			const ui::ObjEvent_InputAction& Event = InEvent.As<ui::ObjEvent_InputAction>();

			GfMenuObjUtil::PlaySeAction(Event.Action);

			if (Event.Action == ui::InputActionType_Confirm)
			{
				GfMenuObjCommonText::Open(This->DialogCallContext, GfMenuCommonWindowId_ConfirmSaveGame, false);

				This->bLeaving = false;

				SetCallContextEventHandler(This->DialogCallContext, MainLayAcc);
				DisableInput(MainLayAcc);
			}
			else if (Event.Action == ui::InputActionType_Cancel)
			{
				if (This->bChapterSave)
				{
					GfMenuObjCommonText::Open(This->DialogCallContext, GfMenuCommonWindowId_ConfirmLeaveSaveScreen, false);

					This->bLeaving = true;

					SetCallContextEventHandler(This->DialogCallContext, MainLayAcc);
					DisableInput(MainLayAcc);
				}
				else
				{
					SendEvent(MainLayAcc, GfMenuObjEvent_Close());
				}
			}

			break;
		}
		case GfMenuObjEvent_Close::EventType:
		{
			if (This->bChapterSave)
			{
				GfMenuObjOperationInfo::Close();
				GfMenuSoundManager::FadeInFieldBgm(1.0f);
			}
			else
			{
				GfMenuObjOperationInfo::Remove(MainLayAcc);
				GfMenuObjMainMenu::SetCloseKeyEnable(false);
			}

			SetFadeOut(MainLayAcc, 2);

			break;
		}
		case GfMenuObjEvent_CallContextResult::EventType:
		{
			const GfMenuObjEvent_CallContextResult& Event = InEvent.As<GfMenuObjEvent_CallContextResult>();

			if (This->DialogCallContext and Event.Id == This->DialogCallContext->GetId())
			{
				if (Event.Result.Value1 == 0)
				{
					if (This->bLeaving)
					{
						SendEvent(MainLayAcc, GfMenuObjEvent_Close());
					}
					else
					{
						bool bEndGameSave = GfDataUtil::GetScenario() > GF_SCENARIO(10, 42);

						This->Sequence.Clear();
						This->Sequence.Call(&GfMenuObjSaveLoad::SeqSave);

						if (bEndGameSave)
						{
							This->Sequence.Call(&GfMenuObjSaveLoad::SeqSaveWaitToClose);
						}
						else
						{
							This->Sequence.Call(&GfMenuObjSaveLoad::SeqSaveWait);
						}
					}
				}
				else
				{
					EnableInput(MainLayAcc);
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
