#include "GfMenuObjLevelUpMain.h"

#include "GfDataDriver.h"
#include "GfGameManager.h"
#include "GfMenuCharDataAdapter.h"
#include "GfMenuCommon.h"
#include "GfMenuDriverList.h"
#include "GfMenuFlags.h"
#include "GfMenuManager.h"
#include "GfMenuObjCommonText.h"
#include "GfMenuObjFade.h"
#include "GfMenuObjLevelUpSelect.h"
#include "GfMenuObjOperationInfo.h"
#include "GfMenuObjUtil.h"
#include "GfMenuSoundManager.h"
#include "GfSoundManager.h"
#include "UIO_mnu061_inn_main.h"

#include "ui/ControlCursorSelect.h"
#include "ui/ObjAcc.h"
#include "ui/ObjImage.h"
#include "ui/SelectObjList.h"

static constexpr uint32 FS_INPUT_DRIVER = 0;

bool GfMenuObjLevelUpMain::IsEnableLevelDown(uint32 InDriverId)
{
	return GfGameManager::IsClearGame() and GfDataDriver::GetLevel(InDriverId) > 1;
}

GfMenuObjLevelUpMain::GfMenuObjLevelUpMain(ui::ObjHandle InRootHandle)
	: GfMenuObj(InRootHandle)
	, Sequence(this)
{
	ConfirmCallContext <<= GfMenuCallContext::Create(MM_TAG_CALL());
	LevelSelectCallContext <<= GfMenuCallContext::Create(MM_TAG_CALL());
}

GfMenuObjLevelUpMain::~GfMenuObjLevelUpMain()
{
}

void GfMenuObjLevelUpMain::Initialize()
{
	ui::ObjAcc MainLayAcc = RootAcc[LAY_main];

	CreateListener<MainListener>(this, MainLayAcc[LAY_contents]);

	DriverList <<= GfMenuDriverList::Create(MM_TAG_CALL());

	ui::ObjAcc DriverSetLayAcc = MainLayAcc[LAY_lv_driverset];

	DriverObjList <<= ui::SelectObjList::Create(MM_TAG_CALL(), GfMem_Program);
	DriverObjList->PickupObj(DriverSetLayAcc, LAY_lv_drinfo$);

	GfMenuDriverListPartyParams DriverListParams;

	DriverListParams.Type = GfMenuDriverListPartyType_All;
	DriverListParams.PageRowSize = DriverObjList->GetSize();

	DriverList->SetupFromParty(DriverListParams);

	ui::ControlCursorSelectParams CursorParams;

	CursorParams.Type = ui::ControlCursorSelectType_Center;
	CursorParams.bDockAbsolute = true;

	DriverCursor <<= ui::ControlCursorSelect::Create(MM_TAG_CALL(), DriverSetLayAcc[IMG_lv_drcursor], CursorParams, DriverObjList);

	for (uint32 i = 0; i < DriverObjList->GetSize(); ++i)
	{
		if (GfMenuCharDataAdapter* Adapter = GfMenuCharDataAdapter::CreateFromDriverList(DriverSetLayAcc[TXT_lv_drname$(i)], GfMenuCharDataAdapterMode_Text_Name, DriverList, i, false))
		{
			Adapter->SetLinkDispObjHandle(DriverSetLayAcc[LAY_lv_drinfo$(i)]);
		}

		GfMenuCharDataAdapter::CreateFromDriverList(DriverSetLayAcc[IMG_lv_drimage$(i)], GfMenuCharDataAdapterMode_Img_FaceIcon, DriverList, i, false);
		GfMenuCharDataAdapter::CreateFromDriverList(DriverSetLayAcc[TXT_lv_lvnum_num$(i)], GfMenuCharDataAdapterMode_Num_Level, DriverList, i, true);
		GfMenuCharDataAdapter::CreateFromDriverList(DriverSetLayAcc[TXT_lv_lvupeff_num$(i)], GfMenuCharDataAdapterMode_Num_Level, DriverList, i, true);
		GfMenuCharDataAdapter::CreateFromDriverList(DriverSetLayAcc[TXT_lv_nexp_num$(i)], GfMenuCharDataAdapterMode_Num_DriverExpNext, DriverList, i, true);
		GfMenuCharDataAdapter::CreateFromDriverList(DriverSetLayAcc[TXT_lv_bexp_num$(i)], GfMenuCharDataAdapterMode_Num_DriverExpBonus, DriverList, i, true);

		ui::ObjAcc ExpGaugeAcc = DriverSetLayAcc[IMG_lv_exp_gauge_exp$(i)];

		GfMenuCharDataAdapter::CreateFromDriverList(ExpGaugeAcc, GfMenuCharDataAdapterMode_Num_DriverExpProgress, DriverList, i, true);

		ExpGaugeAcc.SetGaugeMode(ui::ImageGaugeMode_Right);

		ui::ObjAcc BonusExpGaugeAcc = DriverSetLayAcc[IMG_lv_exp_gauge_bexp$(i)];

		GfMenuCharDataAdapter::CreateFromDriverList(BonusExpGaugeAcc, GfMenuCharDataAdapterMode_Num_DriverExpProgressBonus, DriverList, i, true);

		BonusExpGaugeAcc.SetGaugeMode(ui::ImageGaugeMode_Right);
	}

	CreateListener<SelectListener>(this, DriverSetLayAcc);
	SetFSInputObj(FS_INPUT_DRIVER, DriverSetLayAcc);

	GfMenuObj::Initialize();
}

void GfMenuObjLevelUpMain::Update()
{
	Sequence.Update();
}

void GfMenuObjLevelUpMain::RefreshLevelUpInfo()
{
	for (uint32 i = 0; i < DriverList->GetSize(); ++i)
	{
		uint32 DriverId = DriverList->GetId(i);
		ui::ObjAcc DriverInfoLayAcc(DriverObjList->GetObj(i));

		DriverInfoLayAcc[LAY_lv_lvup_enable$(i)].SetDisp(GfDataDriver::IsEnableLevelUp(DriverId));
		DriverInfoLayAcc[IMG_lv_lvup_enable$(i)].StartAnimation("loop");
	}
}

bool GfMenuObjLevelUpMain::SeqExecLevelUp()
{
	ui::ObjAcc MainLayAcc = RootAcc[LAY_main];
	uint32 Index = DriverList->GetIndex(true);

	MainLayAcc[IMG_lv_lvup_eff$(Index)].StartAnimation("fade_in");

	StartControl(MainLayAcc[TXT_lv_lvup_text$(Index)], GfMenuControlBuilder()
		.Motion("mnu061_levelup", "fade_in")
		.StartDefault()
		.EndDefault()
		.EndHide());

	StartControl(MainLayAcc[IMG_lv_lvup_text_bg$(Index)], GfMenuControlBuilder()
		.Motion("mnu061_levelup_shadow", "fade_in")
		.StartDefault()
		.EndDefault()
		.EndHide());

	GfMenuObjUtil::PlayJingle(GfMenuBgmId_JingleLevelUp);

	return true;
}

bool GfMenuObjLevelUpMain::SeqEndLevelUp()
{
	ui::ObjAcc MainLayAcc = RootAcc[LAY_main];

	if (MainLayAcc[IMG_lv_lvup_eff$(DriverList->GetIndex(true))].IsPlayingAnimation())
	{
		return false;
	}

	SendEvent(MainLayAcc[LAY_lv_driverset], GfMenuObjEvent_Open());

	RefreshLevelUpInfo();

	return true;
}

bool GfMenuObjLevelUpMain::SeqLevelDownWaitFade()
{
	return not GfMenuManager::IsFading();
}

bool GfMenuObjLevelUpMain::SeqLevelDownNotice(uint32& InOutState)
{
	if (InOutState == 0)
	{
		ConfirmCallContext->Reset();

		GfMenuObjCommonText::Open(ConfirmCallContext, GfMenuCommonWindowId_LevelDownInfo, false);

		InOutState++;

		return false;
	}

	if (ConfirmCallContext->IsActive())
	{
		return false;
	}

	SendEvent(RootAcc[LAY_lv_driverset], GfMenuObjEvent_Open());

	return true;
}

bool GfMenuObjLevelUpMain::SeqClose()
{
	GfMenuSoundManager::FadeOutFieldBgm(2.0f);

	GfMenuFadeParams FadeParams;

	FadeParams.Priority = 2;
	FadeParams.Duration = ml::TimeToFrame(2.0f);
	FadeParams.Color = mm::Col4::Black;

	GfMenuObjFade::Start(FadeParams);

	Sequence.Wait(mm::Math::Trunc(ml::TimeToFrame(2.0f)));
	Sequence.Call(&GfMenuObjLevelUpMain::SeqPlayJingle);

	return true;
}

bool GfMenuObjLevelUpMain::SeqPlayJingle()
{
	JingleSoundHandle = GfMenuObjUtil::PlayJingle(GfMenuBgmId_JingleInn);

	Sequence.Call(&GfMenuObjLevelUpMain::SeqWaitJingle);

	return true;
}

bool GfMenuObjLevelUpMain::SeqWaitJingle()
{
	if (GfSoundManager::IsPlaying(JingleSoundHandle))
	{
		return false;
	}

	GfMenuSoundManager::FadeInFieldBgm(2.0f);
	GfMenuObjOperationInfo::Close();

	CloseFSLayer(RootAcc, true, true);

	return true;
}

void GfMenuObjLevelUpMain::MainListener::ReceiveEvent(const ui::ObjEvent& InEvent, ui::ObjHandle InObjHandle)
{
	ui::ObjAcc ContentsLayAcc(InObjHandle);

	switch (InEvent.Type)
	{
		case ui::ObjEvent_Initialize::EventType:
		{
			StartPresetControl(ContentsLayAcc, GfMenuPresetControlBuilder()
				.Alpha()
				.In()
				.EventParam(1));

			This->RefreshLevelUpInfo();

			break;
		}
		case ui::ObjEvent_ControlEnd::EventType:
		{
			const ui::ObjEvent_ControlEnd& Event = InEvent.As<ui::ObjEvent_ControlEnd>();

			if (Event.Param == 1)
			{
				if (This->bLevelUp)
				{
					This->Sequence.Clear();
					This->Sequence.Call(&GfMenuObjLevelUpMain::SeqExecLevelUp);
					This->Sequence.Call(&GfMenuObjLevelUpMain::SeqEndLevelUp);
				}
				else if (GfGameManager::IsClearGame() and not GfMenuFlags::Get(GfMenuFlag1_LevelDownNoticeDisp))
				{
					This->Sequence.Clear();
					This->Sequence.Call(&GfMenuObjLevelUpMain::SeqLevelDownWaitFade);
					This->Sequence.Call(&GfMenuObjLevelUpMain::SeqLevelDownNotice);

					GfMenuFlags::Set(GfMenuFlag1_LevelDownNoticeDisp, true);
				}
				else
				{
					SendEvent(ContentsLayAcc[LAY_lv_driverset], GfMenuObjEvent_Open());
				}
			}

			break;
		}
		case GfMenuObjEvent_CallContextResult::EventType:
		{
			const GfMenuObjEvent_CallContextResult& Event = InEvent.As<GfMenuObjEvent_CallContextResult>();

			if (Event.Id == This->LevelSelectCallContext->GetId())
			{
				This->bLevelUp = Event.Result.Value1 == 0;
			}

			break;
		}
		case GfMenuObjEvent_CallContextTerm::EventType:
		{
			const GfMenuObjEvent_CallContextTerm& Event = InEvent.As<GfMenuObjEvent_CallContextTerm>();

			if (Event.Id == This->LevelSelectCallContext->GetId())
			{
				StartPresetControl(ContentsLayAcc, GfMenuPresetControlBuilder()
					.Alpha()
					.In()
					.EventParam(1));

				This->RefreshLevelUpInfo();

				GfMenuObjOperationInfo::SetGuideDisp(true);

				if (This->bLevelUp)
				{
					ContentsLayAcc[LAY_lv_lvup_enable$(This->DriverList->GetIndex(true))].SetDisp(false);
				}
			}

			break;
		}
		case GfMenuObjEvent_LevelUpMainSelectDriver::EventType:
		{
			StartPresetControl(ContentsLayAcc, GfMenuPresetControlBuilder()
				.Alpha()
				.Out());

			GfMenuObjOperationInfo::SetGuideDisp(false);
			GfMenuObjLevelUpSelect::OpenLevelSelect(This->LevelSelectCallContext, This->DriverList->GetSelectId());

			This->bLevelUp = false;

			SetCallContextEventHandler(This->LevelSelectCallContext, ContentsLayAcc);

			break;
		}
		default:
		{
			GfMenuObjListener::ReceiveEvent(InEvent, InObjHandle);

			break;
		}
	}
}

void GfMenuObjLevelUpMain::SelectListener::ReceiveEvent(const ui::ObjEvent& InEvent, ui::ObjHandle InObjHandle)
{
	ui::ObjAcc DriverSetLayAcc(InObjHandle);

	switch (InEvent.Type)
	{
		case ui::ObjEvent_Initialize::EventType:
		{
			DriverSetLayAcc[IMG_lv_drcursor].SetDisp(false);

			GfMenuObjOperationInfo::Open(DriverSetLayAcc);
			GfMenuObjOperationInfo::SetGuideText(GfGameManager::IsClearGame() ? GfMenuOperationGuideId_ChangeLevel : GfMenuOperationGuideId_LevelUp, GfMenuOperationInfoGuideType_Top);

			break;
		}
		case ui::ObjEvent_InputSelect::EventType:
		{
			const ui::ObjEvent_InputSelect& Event = InEvent.As<ui::ObjEvent_InputSelect>();

			if (Event.Index != NO_INDEX)
			{
				This->DriverObjList->SetIndex(Event.Index);
				This->DriverList->SetIndex(Event.Index);

				DriverSetLayAcc[IMG_lv_drcursor].SetDisp(true);

				if (Event.PrevIndex != NO_INDEX and Event.Index != Event.PrevIndex)
				{
					GfMenuObjUtil::PlaySeCursor();
				}
			}

			break;
		}
		case ui::ObjEvent_InputAction::EventType:
		{
			const ui::ObjEvent_InputAction& Event = InEvent.As<ui::ObjEvent_InputAction>();

			if (Event.Action == ui::InputActionType_Cancel)
			{
				GfMenuObjCommonText::Open(This->ConfirmCallContext, GfGameManager::IsClearGame() ? GfMenuCommonWindowId_ConfirmChangeLevelEnd : GfMenuCommonWindowId_ConfirmLevelUpEnd, false);

				SetCallContextEventHandler(This->ConfirmCallContext, DriverSetLayAcc);
				DisableInput(DriverSetLayAcc);
			}
			else if (Event.Action == ui::InputActionType_Confirm)
			{
				uint32 DriverId = This->DriverList->GetSelectId();

				if (GfDataDriver::IsEnableLevelUp(DriverId) or IsEnableLevelDown(DriverId))
				{
					SendEvent(DriverSetLayAcc.GetParentHandle(), GfMenuObjEvent_LevelUpMainSelectDriver());

					GfMenuObjUtil::PlaySeConfirm();

					DisableFSInput();
				}
				else
				{
					GfMenuObjUtil::PlaySeError();
				}
			}

			break;
		}
		case GfMenuObjEvent_Open::EventType:
		{
			ResetInputSelect(DriverSetLayAcc);
			SetupInputSelect(DriverSetLayAcc, This->DriverList);
			EnableFSInput(FS_INPUT_DRIVER);

			break;
		}
		case GfMenuObjEvent_Close::EventType:
		{
			DriverSetLayAcc[IMG_lv_drcursor].SetDisp(false);

			break;
		}
		case GfMenuObjEvent_CallContextResult::EventType:
		{
			const GfMenuObjEvent_CallContextResult& Event = InEvent.As<GfMenuObjEvent_CallContextResult>();

			if (Event.Result.Value2 == 0 and Event.Id == This->ConfirmCallContext->GetId())
			{
				if (Event.Result.Value1 == 1)
				{
					EnableInput(DriverSetLayAcc);
				}
				else if (Event.Result.Value1 == 0)
				{
					This->Sequence.Clear();
					This->Sequence.Call(&GfMenuObjLevelUpMain::SeqClose);

					DisableFSInput();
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
