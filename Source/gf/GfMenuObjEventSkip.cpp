#include "GfMenuObjEventSkip.h"

#include "GfMenuObjOperationInfo.h"
#include "GfMenuObjUtil.h"
#include "UIO_mnu041_eventskip.h"

#include "ui/ObjAcc.h"

void GfMenuObjEventSkip::Open(GfMenuCallContext* InCallContext)
{
	ui::ObjAcc MainLayAcc(GetAttachedObj(GfMenuCallContextType_EventSkip));

	if (MainLayAcc.IsTerm())
	{
		return;
	}

	StartCallContext(InCallContext, GfMenuCallContextType_EventSkip, MainLayAcc);
	SendEvent(MainLayAcc, GfMenuObjEvent_Open());

	GfMenuObjUtil::PlaySe(GfMenuSeId_OpenMenu);
}

void GfMenuObjEventSkip::Close()
{
	ui::ObjAcc MainLayAcc(GetAttachedObj(GfMenuCallContextType_EventSkip));

	if (MainLayAcc.IsTerm())
	{
		return;
	}

	SendEvent(MainLayAcc, GfMenuObjEvent_Close());
}

GfMenuObjEventSkip::GfMenuObjEventSkip(ui::ObjHandle InRootHandle)
	: GfMenuObj(InRootHandle)
{
}

GfMenuObjEventSkip::~GfMenuObjEventSkip()
{
}

void GfMenuObjEventSkip::Initialize()
{
	ui::ObjAcc MainLayAcc = RootAcc[LAY_main];

	CreateListener<MainListener>(this, MainLayAcc);
	AttachExternalCall(GfMenuCallContextType_EventSkip, MainLayAcc);

	GfMenuObj::Initialize();
}

void GfMenuObjEventSkip::MainListener::ReceiveEvent(const ui::ObjEvent& InEvent, ui::ObjHandle InObjHandle)
{
	ui::ObjAcc MainLayAcc(InObjHandle);

	switch (InEvent.Type)
	{
		case ui::ObjEvent_Initialize::EventType:
		{
			ui::ObjAcc PauseTxtAcc = MainLayAcc[TXT_pause];
			ui::ObjAcc AccentLeftImgAcc = MainLayAcc[IMG_accent_l];
			ui::ObjAcc AccentRightImgAcc = MainLayAcc[IMG_accent_r];

			GfMenuObjUtil::DockPos(AccentLeftImgAcc, PauseTxtAcc, ui::DockMode_Left, false);
			GfMenuObjUtil::AddPos(AccentLeftImgAcc, -16, 0);

			GfMenuObjUtil::DockPos(AccentRightImgAcc, PauseTxtAcc, ui::DockMode_Right, false);
			GfMenuObjUtil::AddPos(AccentRightImgAcc, 16, 0);

			MainLayAcc.SetDisp(false);

			DisableInput(MainLayAcc);

			break;
		}
		case ui::ObjEvent_Terminate::EventType:
		{
			TermCallContext(MainLayAcc);

			MainLayAcc.SetDisp(false);
			MainLayAcc.SetTerm();

			break;
		}
		case ui::ObjEvent_ControlEnd::EventType:
		{
			if (ui::ObjAcc PauseLayAcc = MainLayAcc[LAY_pause])
			{
				if (bOpen)
				{
					PauseLayAcc.SetAlpha(1.0f);

					StartControl(PauseLayAcc, GfMenuControlBuilder()
						.Duration(1.0f)
						.FadeOut()
						.EventObj(MainLayAcc));

					bOpen = false;
				}
				else
				{
					PauseLayAcc.SetAlpha(0.0f);

					StartControl(PauseLayAcc, GfMenuControlBuilder()
						.Duration(1.0f)
						.FadeIn()
						.EventObj(MainLayAcc));

					bOpen = true;
				}
			}

			break;
		}
		case ui::ObjEvent_InputAction::EventType:
		{
			const ui::ObjEvent_InputAction& Event = InEvent.As<ui::ObjEvent_InputAction>();

			if (Event.Action == ui::InputActionType_Confirm)
			{
				AddResultCallContext(MainLayAcc, 0);
				Close();
			}
			else if (mm::OneOf(Event.Action, ui::InputActionType_Cancel, ui::InputActionType_Action1))
			{
				AddResultCallContext(MainLayAcc, 1);
				Close();
			}

			GfMenuObjUtil::PlaySeAction(Event.Action);

			break;
		}
		case GfMenuObjEvent_Open::EventType:
		{
			MainLayAcc.SetDisp(true);

			bOpen = true;

			SendEvent(MainLayAcc, ui::ObjEvent_ControlEnd(0, MainLayAcc));
			EnableInput(MainLayAcc);

			GfMenuObjOperationInfo::Open(MainLayAcc);
			GfMenuObjOperationInfo::SetGuideDisp(false);

			break;
		}
		case GfMenuObjEvent_Close::EventType:
		{
			TermCallContext(MainLayAcc);
			DisableInput(MainLayAcc);

			GfMenuObjOperationInfo::Close();

			MainLayAcc.SetDisp(false);

			break;
		}
		default:
		{
			GfMenuObjListener::ReceiveEvent(InEvent, InObjHandle);

			break;
		}
	}
}
