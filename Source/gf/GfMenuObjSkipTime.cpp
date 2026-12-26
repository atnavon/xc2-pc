#include "GfMenuObjSkipTime.h"

#include "GfDataMenu.h"
#include "GfFieldTime.h"
#include "GfMenuFullscreen.h"
#include "GfMenuObjMainMenu.h"
#include "GfMenuObjOperationInfo.h"
#include "GfMenuObjUtil.h"
#include "UIO_mnu018_skip_time.h"

#include "ui/ObjAcc.h"
#include "ui/ObjPluginTime.h"

ui::ObjPluginTime* GfMenuObjSkipTime::SetupTimeChange(ui::ObjAcc InSkipTimeLayAcc, GfGameTime InBeforeGameTime, GfGameTime InAfterGameTime)
{
	RefreshSelect(InSkipTimeLayAcc);

	ui::ObjPluginTime* BeforeTimePlugin = ui::ObjPluginTime::Create(InSkipTimeLayAcc[TXT_bftimenum], ui::ObjTimeFormat_HourMinuteSecond);

	RotateHand(InSkipTimeLayAcc[IMG_watchneedle$01], InBeforeGameTime);
	SetTime(BeforeTimePlugin, InBeforeGameTime);

	ui::ObjPluginTime* AfterTimePlugin = ui::ObjPluginTime::Create(InSkipTimeLayAcc[TXT_aftimenum], ui::ObjTimeFormat_HourMinuteSecond);

	RotateHand(InSkipTimeLayAcc[IMG_watchneedle$02], InAfterGameTime);
	SetTime(AfterTimePlugin, InAfterGameTime);

	return AfterTimePlugin;
}

void GfMenuObjSkipTime::RefreshSelect(ui::ObjAcc InSkipTimeLayAcc)
{
	InSkipTimeLayAcc[IMG_tagbase$01].SetImageIndex(1);
	InSkipTimeLayAcc[IMG_tagbase$02].SetImageIndex(0);
	InSkipTimeLayAcc[TXT_sellect$01].SetColor("txt_bl_index");
	InSkipTimeLayAcc[TXT_sellect$02].SetColor("txt_dr_index");
}

void GfMenuObjSkipTime::RotateHand(ui::ObjAcc InHandImgAcc, GfGameTime InGameTime)
{
	InHandImgAcc.SetRotation(InGameTime.Hour * -mm::Math::DegToRad(360 / 24));
}

void GfMenuObjSkipTime::SetTime(ui::ObjPluginTime* InTimePlugin, GfGameTime InGameTime)
{
	InTimePlugin->SetHour(InGameTime.Hour);
	InTimePlugin->SetMinute(InGameTime.Minute);
	InTimePlugin->SetSecond(InGameTime.Second);
}

GfMenuObjSkipTime::GfMenuObjSkipTime(ui::ObjHandle InRootHandle)
	: GfMenuObj(InRootHandle)
{
}

GfMenuObjSkipTime::~GfMenuObjSkipTime()
{
}

void GfMenuObjSkipTime::Initialize()
{
	ui::ObjAcc MainLayAcc = RootAcc[LAY_main];

	CreateListener<MainListener>(this, MainLayAcc);
	AttachExternalCall(GfMenuCallContextType_SkipTime, MainLayAcc);

	CreateListener<TimeChangeListener>(this, MainLayAcc[LAY_skiptime_main]);

	GfMenuObj::Initialize();
}

void GfMenuObjSkipTime::MainListener::ReceiveEvent(const ui::ObjEvent& InEvent, ui::ObjHandle InObjHandle)
{
	ui::ObjAcc MainLayAcc(InObjHandle);

	switch (InEvent.Type)
	{
		case ui::ObjEvent_Initialize::EventType:
		{
			GfMenuObjOperationInfo::Add(MainLayAcc[LAY_skiptime_main]);
			GfMenuObjOperationInfo::SetGuideText(GfMenuOperationGuideId_SkipTime, GfMenuOperationInfoGuideType_MainMenu);
			GfMenuObjMainMenu::SetSubIndexText(GfMenuMainSubContentsId_ChangeTime);

			SetCommonFadeIn(MainLayAcc, GfMenuCommonFadeType_Alpha, 1);

			break;
		}
		case ui::ObjEvent_ControlEnd::EventType:
		{
			const ui::ObjEvent_ControlEnd& Event = InEvent.As<ui::ObjEvent_ControlEnd>();

			if (Event.Param == 2)
			{
				GfMenuObjOperationInfo::Remove(MainLayAcc[LAY_skiptime_main]);

				MainLayAcc.SetDisp(false);
				MainLayAcc.SetTerm();

				ReturnFSLayer(This->RootAcc, GfMenuFullscreen::GetLayerIndex(This->LayerId));
			}

			break;
		}
		case GfMenuObjEvent_Open::EventType:
		{
			MainLayAcc.SetDisp(true);

			break;
		}
		case GfMenuObjEvent_Close::EventType:
		{
			SetCommonFadeOut(MainLayAcc, GfMenuCommonFadeType_Alpha, 2);

			break;
		}
		default:
		{
			GfMenuObjListener::ReceiveEvent(InEvent, InObjHandle);

			break;
		}
	}
}

void GfMenuObjSkipTime::TimeChangeListener::ReceiveEvent(const ui::ObjEvent& InEvent, ui::ObjHandle InObjHandle)
{
	ui::ObjAcc SkipTimeLayAcc(InObjHandle);

	switch (InEvent.Type)
	{
		case ui::ObjEvent_Initialize::EventType:
		{
			This->BeforeGameTime = GfFieldTime::GetGameTime();
			This->AfterGameTime = This->BeforeGameTime;
			This->AfterGameTime.Second = 0;
			This->AfterGameTime.Minute = 0;
			This->TimePlugin = SetupTimeChange(SkipTimeLayAcc, This->BeforeGameTime, This->AfterGameTime);

			SetupInputSelect(SkipTimeLayAcc, This->AfterGameTime.Hour, 24);
			EnableInput(SkipTimeLayAcc);

			break;
		}
		case ui::ObjEvent_InputSelect::EventType:
		{
			const ui::ObjEvent_InputSelect& Event = InEvent.As<ui::ObjEvent_InputSelect>();

			This->AfterGameTime.Hour = Event.Index;

			RotateHand(SkipTimeLayAcc[IMG_watchneedle$02], This->AfterGameTime);
			SetTime(This->TimePlugin, This->AfterGameTime);

			if (Event.PrevIndex != NO_INDEX)
			{
				GfMenuObjUtil::PlaySe(GfMenuSeId_SkipTime);
			}

			SkipTimeLayAcc[IMG_tmzoneicon].SetImageIndex(GfFieldTime::GetTimeRange(This->AfterGameTime.Hour, This->AfterGameTime.Minute));

			break;
		}
		case ui::ObjEvent_InputAction::EventType:
		{
			const ui::ObjEvent_InputAction& Event = InEvent.As<ui::ObjEvent_InputAction>();

			if (Event.Action == ui::InputActionType_Confirm)
			{
				GfFieldTime::SetGameTime(This->AfterGameTime);

				SendEvent(This->RootAcc[LAY_main], GfMenuObjEvent_Close());
				DisableInput(SkipTimeLayAcc);

				GfMenuObjMainMenu::SetCloseKeyEnable(false);
				GfMenuObjUtil::PlaySeConfirm();
			}
			else if (Event.Action == ui::InputActionType_Cancel)
			{
				SendEvent(This->RootAcc[LAY_main], GfMenuObjEvent_Close());
				DisableInput(SkipTimeLayAcc);

				GfMenuObjMainMenu::SetCloseKeyEnable(false);
				GfMenuObjUtil::PlaySeCancel();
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
