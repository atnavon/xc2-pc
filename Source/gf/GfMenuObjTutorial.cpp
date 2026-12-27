#include "GfMenuObjTutorial.h"

#include "GfBdat_MSG_menu_tutorial.h"
#include "GfMenuManager.h"
#include "GfMenuObjUtil.h"
#include "UIO_mnu069_tutorial.h"

#include "ui/ObjAcc.h"
#include "ui/Str.h"
#include "ui/Util.h"

void GfMenuObjTutorial::Start()
{
	if (CheckCallContextStart(CallContext))
	{
		ui::ObjAcc MainLayAcc(GetAttachedObj(GfMenuCallContextType_Tutorial));

		if (MainLayAcc.IsTerm())
		{
			return;
		}

		SendEvent(MainLayAcc, GfMenuObjEvent_TutorialStart());
		StartCallContext(CallContext, GfMenuCallContextType_Tutorial, MainLayAcc);
	}
}

void GfMenuObjTutorial::OpenText(uint32 InIndex, uint32 InTextId)
{
	if (CheckCallContextStart(CallContext))
	{
		ui::ObjAcc MainLayAcc(GetAttachedObj(GfMenuCallContextType_Tutorial));

		if (MainLayAcc.IsTerm())
		{
			return;
		}

		SendEvent(MainLayAcc, GfMenuObjEvent_TutorialOpenText(InIndex, InTextId));
		StartCallContext(CallContext, GfMenuCallContextType_Tutorial, MainLayAcc);
	}
}

void GfMenuObjTutorial::OpenFocus(uint32 InIndex, const mm::Vec2i16& InPos, uint32 InAnchor)
{
	ui::ObjAcc MainLayAcc(GetAttachedObj(GfMenuCallContextType_Tutorial));

	if (MainLayAcc.IsTerm())
	{
		return;
	}

	SendEvent(MainLayAcc, GfMenuObjEvent_TutorialOpenFocus(InIndex, InPos, InAnchor));
}

void GfMenuObjTutorial::OpenIcon(uint32 InIndex, const mm::Vec2i16& InPos)
{
	ui::ObjAcc MainLayAcc(GetAttachedObj(GfMenuCallContextType_Tutorial));

	if (MainLayAcc.IsTerm())
	{
		return;
	}

	SendEvent(MainLayAcc, GfMenuObjEvent_TutorialOpenIcon(InIndex, InPos));
}

void GfMenuObjTutorial::CloseText(uint32 InIndex)
{
	ui::ObjAcc MainLayAcc(GetAttachedObj(GfMenuCallContextType_Tutorial));

	if (MainLayAcc.IsTerm())
	{
		return;
	}

	SendEvent(MainLayAcc, GfMenuObjEvent_TutorialCloseText(InIndex));
}

void GfMenuObjTutorial::CloseFocus(uint32 InIndex)
{
	ui::ObjAcc MainLayAcc(GetAttachedObj(GfMenuCallContextType_Tutorial));

	if (MainLayAcc.IsTerm())
	{
		return;
	}

	SendEvent(MainLayAcc, GfMenuObjEvent_TutorialCloseFocus(InIndex));
}

void GfMenuObjTutorial::CloseIcon(uint32 InIndex)
{
	ui::ObjAcc MainLayAcc(GetAttachedObj(GfMenuCallContextType_Tutorial));

	if (MainLayAcc.IsTerm())
	{
		return;
	}

	SendEvent(MainLayAcc, GfMenuObjEvent_TutorialCloseIcon(InIndex));
}

void GfMenuObjTutorial::CloseAll()
{
	ui::ObjAcc MainLayAcc(GetAttachedObj(GfMenuCallContextType_Tutorial));

	if (MainLayAcc.IsTerm())
	{
		return;
	}

	SendEvent(MainLayAcc, GfMenuObjEvent_Close());
}

bool GfMenuObjTutorial::IsWaiting()
{
	return CallContext and CallContext->IsActive();
}

GfMenuObjTutorial::GfMenuObjTutorial(ui::ObjHandle InRootHandle)
	: GfMenuObj(InRootHandle)
	, Sequence(this)
{
	CallContext = GfMenuCallContext::Create(MM_TAG_CALL());
}

GfMenuObjTutorial::~GfMenuObjTutorial()
{
	mm::SafeRelease(CallContext);
}

void GfMenuObjTutorial::Initialize()
{
	ui::ObjAcc MainLayAcc = RootAcc[LAY_main];

	CreateListener<MainListener>(this, MainLayAcc);
	AttachExternalCall(GfMenuCallContextType_Tutorial, MainLayAcc);

	GfMenuObj::Initialize();
}

void GfMenuObjTutorial::Update()
{
	Sequence.Update();

	bool bEnableHUDScale = not GfMenuManager::IsOpenBattleChallengeTutorial();

	for (uint32 i = 0; i < 4; ++i)
	{
		if (RootAcc[LAY_focus$(i)].IsDisp() or RootAcc[LAY_icon$(i)].IsDisp())
		{
			bEnableHUDScale = false;
		}
	}

	ui::Util::SetHUDScaleEnable(bEnableHUDScale);
}

bool GfMenuObjTutorial::SeqTelopStart(uint32& InOutState)
{
	if (InOutState == 0)
	{
		RootAcc[LAY_start].SetDisp(true);
		RootAcc[IMG_start].StartAnimation("start");
		RootAcc[TXT_start].SetDisp(true);

		StartControl(RootAcc[TXT_start], GfMenuControlBuilder()
			.Motion("cmn_fade_motion_lr", "fade_in_l")
			.StartDefault()
			.EndDefault());

		GfMenuObjUtil::PlayJingle(GfMenuBgmId_JingleTutorial);

		InOutState++;

		return false;
	}

	if (InOutState++ == 5)
	{
		TermCallContext(RootAcc[LAY_main]);
	}

	if (RootAcc[IMG_start].IsPlayingAnimation())
	{
		return false;
	}

	return true;
}

bool GfMenuObjTutorial::SeqTelopEnd(uint32& InOutState)
{
	if (InOutState == 0)
	{
		RootAcc[IMG_start].StartAnimation("end");
		RootAcc[TXT_start].SetDisp(true);

		StartControl(RootAcc[TXT_start], GfMenuControlBuilder()
			.Motion("cmn_fade_motion_lr", "fade_out_l")
			.StartDefault()
			.EndDefault()
			.EndHide());

		InOutState++;

		return false;
	}

	if (RootAcc[IMG_start].IsPlayingAnimation())
	{
		return false;
	}

	RootAcc[LAY_start].SetDisp(false);

	return true;
}

bool GfMenuObjTutorial::SeqEnd()
{
	SendEvent(RootAcc[LAY_main], GfMenuObjEvent_TutorialEnd());

	return true;
}

void GfMenuObjTutorial::MainListener::ReceiveEvent(const ui::ObjEvent& InEvent, ui::ObjHandle InObjHandle)
{
	ui::ObjAcc MainLayAcc(InObjHandle);

	switch (InEvent.Type)
	{
		case ui::ObjEvent_Initialize::EventType:
		{
			DisableInput(MainLayAcc);

			MainLayAcc.SetDisp(true);

			break;
		}
		case ui::ObjEvent_InputAction::EventType:
		{
			const ui::ObjEvent_InputAction& Event = InEvent.As<ui::ObjEvent_InputAction>();

			if (Event.Action == ui::InputActionType_Confirm)
			{
				TermCallContext(MainLayAcc);
				DisableInput(MainLayAcc);
				ReleaseTimer(MainLayAcc);

				MainLayAcc[IMG_info_arrow$01].SetDisp(false);
				MainLayAcc[IMG_info_arrow$02].SetDisp(false);
			}

			break;
		}
		case ui::ObjEvent_Timer::EventType:
		{
			const ui::ObjEvent_Timer& Event = InEvent.As<ui::ObjEvent_Timer>();
			bool bDispArrow = mm::Math::Even(Event.RepeatCount);

			MainLayAcc[IMG_info_arrow$01].SetDisp(bDispArrow);
			MainLayAcc[IMG_info_arrow$02].SetDisp(bDispArrow);

			break;
		}
		case GfMenuObjEvent_Close::EventType:
		{
			for (uint32 i = 0; i < 2; ++i)
			{
				CloseText(i);
			}

			for (uint32 i = 0; i < 4; ++i)
			{
				CloseFocus(i);
			}

			for (uint32 i = 0; i < 4; ++i)
			{
				CloseIcon(i);
			}

			break;
		}
		case GfMenuObjEvent_TutorialOpenText::EventType:
		{
			const GfMenuObjEvent_TutorialOpenText& Event = InEvent.As<GfMenuObjEvent_TutorialOpenText>();

			MainLayAcc[LAY_info$(Event.Index)].SetDisp(true);
			MainLayAcc[TXT_info$(Event.Index)].SetText(ui::Str(menu_tutorial, Event.TextId));

			EnableInput(MainLayAcc);
			RegisterTimer(MainLayAcc, 0, 0.5f, true);

			MainLayAcc[IMG_info_arrow$01].SetDisp(true);
			MainLayAcc[IMG_info_arrow$02].SetDisp(true);

			break;
		}
		case GfMenuObjEvent_TutorialOpenFocus::EventType:
		{
			const GfMenuObjEvent_TutorialOpenFocus& Event = InEvent.As<GfMenuObjEvent_TutorialOpenFocus>();

			ui::ObjAcc FocusLayAcc = MainLayAcc[LAY_focus$(Event.Index)];

			FocusLayAcc.SetDisp(true);

			mm::Vec2i16 FocusSize = FocusLayAcc.GetSize(true);
			mm::Vec2i16 FocusPos = Event.Pos;
			float FocusRotation = 0.0f;

			switch (Event.Dir)
			{
				case 0:
					FocusPos.Y += FocusSize.Y / 2;
					break;
				case 1:
					FocusPos.Y -= FocusSize.Y / 2;
					FocusRotation = MM_PI;
					break;
				case 2:
					FocusPos.X += FocusSize.X / 2;
					FocusRotation = MM_PI * 0.5f;
					break;
				case 3:
					FocusPos.X -= FocusSize.X / 2;
					FocusRotation = MM_PI * 1.5f;
					break;
			}

			FocusLayAcc.SetRotation(FocusRotation);
			FocusLayAcc.SetPositionCenter(FocusPos);

			MainLayAcc[IMG_focus_icon$(Event.Index)].StartAnimation("loop");

			break;
		}
		case GfMenuObjEvent_TutorialOpenIcon::EventType:
		{
			const GfMenuObjEvent_TutorialOpenIcon& Event = InEvent.As<GfMenuObjEvent_TutorialOpenIcon>();

			ui::ObjAcc IconLayAcc = MainLayAcc[LAY_icon$(Event.Index)];

			IconLayAcc.SetDisp(true);
			IconLayAcc.SetPositionCenter(Event.Pos);

			StartControl(IconLayAcc, GfMenuControlBuilder()
				.Scale(1.2f)
				.Duration(0.5f)
				.Curve(ui::CurveType_Sin90)
				.Loop()
				.StartDefault());

			break;
		}
		case GfMenuObjEvent_TutorialCloseText::EventType:
		{
			const GfMenuObjEvent_TutorialCloseText& Event = InEvent.As<GfMenuObjEvent_TutorialCloseText>();

			MainLayAcc[LAY_info$(Event.Index)].SetDisp(false);

			DisableInput(MainLayAcc);
			ReleaseTimer(MainLayAcc);

			MainLayAcc[IMG_info_arrow$01].SetDisp(false);
			MainLayAcc[IMG_info_arrow$02].SetDisp(false);

			break;
		}
		case GfMenuObjEvent_TutorialCloseFocus::EventType:
		{
			const GfMenuObjEvent_TutorialCloseFocus& Event = InEvent.As<GfMenuObjEvent_TutorialCloseFocus>();

			MainLayAcc[LAY_focus$(Event.Index)].SetDisp(false);
			MainLayAcc[IMG_focus_icon$(Event.Index)].StopAnimation();

			break;
		}
		case GfMenuObjEvent_TutorialCloseIcon::EventType:
		{
			const GfMenuObjEvent_TutorialCloseIcon& Event = InEvent.As<GfMenuObjEvent_TutorialCloseIcon>();

			StopControl(MainLayAcc[LAY_icon$(Event.Index)]);

			MainLayAcc[LAY_icon$(Event.Index)].SetDisp(false);

			break;
		}
		case GfMenuObjEvent_TutorialStart::EventType:
		{
			This->Sequence.Clear();
			This->Sequence.Call(&GfMenuObjTutorial::SeqTelopStart);
			This->Sequence.Wait(30);
			This->Sequence.Call(&GfMenuObjTutorial::SeqTelopEnd);
			This->Sequence.Call(&GfMenuObjTutorial::SeqEnd);

			break;
		}
		case GfMenuObjEvent_TutorialEnd::EventType:
		{
			break;
		}
		default:
		{
			GfMenuObjListener::ReceiveEvent(InEvent, InObjHandle);

			break;
		}
	}
}
