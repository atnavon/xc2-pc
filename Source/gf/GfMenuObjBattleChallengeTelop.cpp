#include "GfMenuObjBattleChallengeTelop.h"

#include "GfMenuAdapterManager.h"
#include "GfMenuManager.h"
#include "GfMenuObjBattleChallengeTutorial.h"
#include "GfMenuObjUtil.h"
#include "GfMenuReferenceAdapter.h"
#include "GfMenuReferenceNumber.h"
#include "UIO_dlc105_btlch_telop.h"

#include "ui/ObjAcc.h"

bool GfMenuObjBattleChallengeTelop::Open(GfMenuCallContext* InCallContext, GfMenuBattleChallengeTelopMode InMode, uint32 InWaveIndex)
{
	if (CheckCallContextStart(InCallContext))
	{
		ui::ObjAcc MainLayAcc(GetAttachedObj(GfMenuCallContextType_BattleChallengeTelop));

		if (MainLayAcc.IsTerm())
		{
			InCallContext->Abort();

			return false;
		}

		SendEvent(MainLayAcc, GfMenuObjEvent_BattleChallengeTelopOpen(InMode, InWaveIndex));
		StartCallContext(InCallContext, GfMenuCallContextType_BattleChallengeTelop, MainLayAcc);

		return true;
	}
	else
	{
		InCallContext->Abort();

		return false;
	}
}

void GfMenuObjBattleChallengeTelop::ForceClose()
{
	ui::ObjAcc MainLayAcc(GetAttachedObj(GfMenuCallContextType_BattleChallengeTelop));

	if (MainLayAcc.IsTerm())
	{
		return;
	}

	SendEvent(MainLayAcc, GfMenuObjEvent_Close());
}

GfMenuObjBattleChallengeTelop::GfMenuObjBattleChallengeTelop(ui::ObjHandle InRootHandle)
	: GfMenuObj(InRootHandle)
	, Sequence(this)
{
	WaveIndexRef <<= GfMenuReferenceNumber::Create(MM_TAG_CALL());
}

GfMenuObjBattleChallengeTelop::~GfMenuObjBattleChallengeTelop()
{
}

void GfMenuObjBattleChallengeTelop::Initialize()
{
	ui::ObjAcc MainLayAcc = RootAcc[LAY_main];

	AttachExternalCall(GfMenuCallContextType_BattleChallengeTelop, MainLayAcc);
	CreateListener<MainListener>(this, MainLayAcc);

	GfMenuAdapterManager::BeginCategory(GfMenuAdapterCategory_BattleChallenge);

	GfMenuReferenceAdapter::Create(MainLayAcc[TXT_wave_title], WaveIndexRef, false);
	GfMenuReferenceAdapter::Create(MainLayAcc[TXT_wave_title_shadow], WaveIndexRef, false);

	GfMenuAdapterManager::EndCategory();

	MainLayAcc.SetScaleAnchor(ui::ObjScaleAnchor_Center);

	GfMenuObj::Initialize();
}

void GfMenuObjBattleChallengeTelop::Update()
{
	if (WaitControlHandle and not IsControlBusy(WaitControlHandle))
	{
		WaitControlHandle = ui::ControlHandle();
	}

	Sequence.Update();
}

void GfMenuObjBattleChallengeTelop::Reset()
{
	ui::ObjAcc MainLayAcc = RootAcc[LAY_main];

	Sequence.Clear();

	if (WaitControlHandle)
	{
		StopControl(WaitControlHandle);

		WaitControlHandle = ui::ControlHandle();
	}

	if (WaitAnimationObjHandle)
	{
		ui::ObjAcc WaitAnimationObjAcc(WaitAnimationObjHandle);

		WaitAnimationObjAcc.StopAnimation();

		WaitAnimationObjHandle = ui::ObjHandle();
	}

	MainLayAcc[LAY_start].SetDisp(false);
	MainLayAcc[LAY_start_title].SetDisp(false);
	MainLayAcc[LAY_start_bch].SetDisp(false);
	MainLayAcc[LAY_wave].SetDisp(false);
	MainLayAcc[LAY_result].SetDisp(false);
	MainLayAcc[LAY_success_title].SetDisp(false);
	MainLayAcc[LAY_failed_title].SetDisp(false);
	MainLayAcc[LAY_timeup_title].SetDisp(false);
}

bool GfMenuObjBattleChallengeTelop::SeqStartTitleOpen()
{
	ui::ObjAcc StartLayAcc = RootAcc[LAY_start];

	StartLayAcc.SetDisp(true);
	StartLayAcc[IMG_start_base].StartAnimation("start_battlechallenge");

	WaitAnimationObjHandle = StartLayAcc[IMG_start_base];

	if (not GfMenuManager::IsOpenBattleChallengeTutorial())
	{
		GfMenuObjUtil::PlaySe("dlc_se_btl_chbtl001");
	}

	StartLayAcc[LAY_start_title].SetDisp(true);

	WaitControlHandle = StartControl(StartLayAcc[LAY_start_title], GfMenuControlBuilder()
		.Motion("cmn_fade_motion_zoom", "fade_in")
		.StartDefault()
		.EndDefault());

	Sequence.Call(&GfMenuObjBattleChallengeTelop::SeqWaitAnimation);
	Sequence.Call(&GfMenuObjBattleChallengeTelop::SeqStartOpen);

	return true;
}

bool GfMenuObjBattleChallengeTelop::SeqStartOpen()
{
	ui::ObjAcc StartLayAcc = RootAcc[LAY_start];

	StartLayAcc.SetDisp(true);
	StartLayAcc[IMG_start_base].StartAnimation("start_start");

	WaitAnimationObjHandle = StartLayAcc[IMG_start_base];

	StartLayAcc[LAY_start_title].SetDisp(false);
	StartLayAcc[LAY_start_bch].SetDisp(true);

	WaitControlHandle = StartControl(StartLayAcc[LAY_start_bch], GfMenuControlBuilder()
		.Motion("cmn_fade_motion_zoom_2", "fade_in")
		.StartDefault()
		.EndDefault());

	Sequence.Call(&GfMenuObjBattleChallengeTelop::SeqWaitAnimation);
	Sequence.Call(&GfMenuObjBattleChallengeTelop::SeqStartFadeOut);

	return true;
}

bool GfMenuObjBattleChallengeTelop::SeqStartFadeOut()
{
	ui::ObjAcc StartLayAcc = RootAcc[LAY_start];

	StartLayAcc.SetDisp(true);
	StartLayAcc[IMG_start_base].StartAnimation("end");

	WaitAnimationObjHandle = StartLayAcc[IMG_start_base];
	WaitControlHandle = StartControl(StartLayAcc[LAY_start_bch], GfMenuControlBuilder()
		.Motion("cmn_fade_motion_zoom", "fade_out")
		.StartDefault()
		.EndDefault()
		.EndHide());

	Sequence.Call(&GfMenuObjBattleChallengeTelop::SeqWaitAnimation);
	Sequence.Call(&GfMenuObjBattleChallengeTelop::SeqEnd);

	return true;
}

bool GfMenuObjBattleChallengeTelop::SeqWaveOpen()
{
	ui::ObjAcc WaveLayAcc = RootAcc[LAY_wave];

	WaveLayAcc.SetDisp(true);
	WaveLayAcc[IMG_wave_base].StartAnimation(bTimeUp ? "start_time" : "start");

	WaitAnimationObjHandle = WaveLayAcc[IMG_wave_base];

	if (not GfMenuManager::IsOpenBattleChallengeTutorial())
	{
		GfMenuObjUtil::PlaySe("dlc_se_btl_chbtl002");
	}

	WaveLayAcc[LAY_weve_title].SetDisp(true);

	WaitControlHandle = StartControl(WaveLayAcc[LAY_weve_title], GfMenuControlBuilder()
		.Motion("cmn_fade_motion_lr", "fade_in_l")
		.StartDefault()
		.EndDefault());

	Sequence.Call(&GfMenuObjBattleChallengeTelop::SeqWaitAnimation);
	Sequence.Call(&GfMenuObjBattleChallengeTelop::SeqWaveFadeOut);

	return true;
}

bool GfMenuObjBattleChallengeTelop::SeqWaveFadeOut()
{
	ui::ObjAcc WaveLayAcc = RootAcc[LAY_wave];

	WaveLayAcc.SetDisp(true);
	WaveLayAcc[IMG_wave_base].StartAnimation(bTimeUp ? "end_time" : "end");

	WaitAnimationObjHandle = WaveLayAcc[IMG_wave_base];
	WaitControlHandle = StartControl(WaveLayAcc[LAY_weve_title], GfMenuControlBuilder()
		.FadeOut()
		.Duration(GetControlMotionDuration("cmn_fade_motion_lr", "fade_in_l"))
		.StartDefault()
		.EndDefault()
		.EndHide());

	Sequence.Call(&GfMenuObjBattleChallengeTelop::SeqWaitAnimation);
	Sequence.Call(&GfMenuObjBattleChallengeTelop::SeqEnd);

	return true;
}

bool GfMenuObjBattleChallengeTelop::SeqSuccessOpen()
{
	ui::ObjAcc ResultLayAcc = RootAcc[LAY_result];

	ResultLayAcc.SetDisp(true);
	ResultLayAcc[IMG_result_base].StartAnimation("start_success");

	WaitAnimationObjHandle = ResultLayAcc[IMG_result_base];

	ResultLayAcc[LAY_success_title].SetDisp(true);

	WaitControlHandle = StartControl(ResultLayAcc[LAY_success_title], GfMenuControlBuilder()
		.Motion("cmn_fade_motion_lr", "fade_in_l")
		.StartDefault()
		.EndDefault());

	Sequence.Call(&GfMenuObjBattleChallengeTelop::SeqWaitControl);
	Sequence.Call(&GfMenuObjBattleChallengeTelop::SeqWaitAnimation);
	Sequence.Call(&GfMenuObjBattleChallengeTelop::SeqSuccessFadeOut);

	return true;
}

bool GfMenuObjBattleChallengeTelop::SeqSuccessFadeOut()
{
	ui::ObjAcc ResultLayAcc = RootAcc[LAY_result];

	ResultLayAcc.SetDisp(true);
	ResultLayAcc[IMG_result_base].StartAnimation("end_success");

	WaitAnimationObjHandle = ResultLayAcc[IMG_result_base];
	WaitControlHandle = StartControl(ResultLayAcc[LAY_success_title], GfMenuControlBuilder()
		.FadeOut()
		.Duration(GetControlMotionDuration("cmn_fade_motion_lr", "fade_in_l"))
		.StartDefault()
		.EndDefault()
		.EndHide());

	Sequence.Call(&GfMenuObjBattleChallengeTelop::SeqWaitAnimation);
	Sequence.Call(&GfMenuObjBattleChallengeTelop::SeqEnd);

	return true;
}

bool GfMenuObjBattleChallengeTelop::SeqFailedOpen()
{
	ui::ObjAcc ResultLayAcc = RootAcc[LAY_result];

	ResultLayAcc.SetDisp(true);
	ResultLayAcc[IMG_result_base].StartAnimation("start_failed");

	WaitAnimationObjHandle = ResultLayAcc[IMG_result_base];

	ui::ObjAcc TitleLayAcc;

	if (bTimeUp)
	{
		TitleLayAcc = ResultLayAcc[LAY_timeup_title];
	}
	else
	{
		TitleLayAcc = ResultLayAcc[LAY_failed_title];
	}

	TitleLayAcc.SetDisp(true);

	WaitControlHandle = StartControl(TitleLayAcc, GfMenuControlBuilder()
		.Motion("cmn_fade_motion_lr", "fade_in_l")
		.StartDefault()
		.EndDefault());

	Sequence.Call(&GfMenuObjBattleChallengeTelop::SeqWaitControl);
	Sequence.Call(&GfMenuObjBattleChallengeTelop::SeqWaitAnimation);
	Sequence.Call(&GfMenuObjBattleChallengeTelop::SeqFailedFadeOut);

	return true;
}

bool GfMenuObjBattleChallengeTelop::SeqFailedFadeOut()
{
	ui::ObjAcc ResultLayAcc = RootAcc[LAY_result];

	ResultLayAcc.SetDisp(true);
	ResultLayAcc[IMG_result_base].StartAnimation("end_failed");

	WaitAnimationObjHandle = ResultLayAcc[IMG_result_base];

	ui::ObjAcc TitleLayAcc;

	if (bTimeUp)
	{
		TitleLayAcc = ResultLayAcc[LAY_timeup_title];
	}
	else
	{
		TitleLayAcc = ResultLayAcc[LAY_failed_title];
	}

	WaitControlHandle = StartControl(TitleLayAcc, GfMenuControlBuilder()
		.FadeOut()
		.Duration(GetControlMotionDuration("cmn_fade_motion_lr", "fade_in_l"))
		.StartDefault()
		.EndDefault()
		.EndHide());

	Sequence.Call(&GfMenuObjBattleChallengeTelop::SeqWaitAnimation);
	Sequence.Call(&GfMenuObjBattleChallengeTelop::SeqEnd);

	return true;
}

bool GfMenuObjBattleChallengeTelop::SeqEnd()
{
	SendEvent(RootAcc[LAY_main], GfMenuObjEvent_Close());

	return true;
}

bool GfMenuObjBattleChallengeTelop::SeqWaitAnimation()
{
	if (WaitAnimationObjHandle)
	{
		ui::ObjAcc WaitAnimationObjAcc(WaitAnimationObjHandle);

		if (WaitAnimationObjAcc.IsPlayingAnimation())
		{
			return false;
		}

		WaitAnimationObjHandle = ui::ObjHandle();
	}

	return true;
}

bool GfMenuObjBattleChallengeTelop::SeqWaitControl()
{
	if (WaitControlHandle)
	{
		if (IsControlBusy(WaitControlHandle))
		{
			return false;
		}

		WaitControlHandle = ui::ControlHandle();
	}

	return true;
}

void GfMenuObjBattleChallengeTelop::MainListener::ReceiveEvent(const ui::ObjEvent& InEvent, ui::ObjHandle InObjHandle)
{
	ui::ObjAcc MainLayAcc(InObjHandle);

	switch (InEvent.Type)
	{
		case ui::ObjEvent_Initialize::EventType:
		{
			MainLayAcc.SetDisp(true);
			MainLayAcc.SetSuspend(true);

			break;
		}
		case GfMenuObjEvent_BattleChallengeTelopOpen::EventType:
		{
			const GfMenuObjEvent_BattleChallengeTelopOpen& Event = InEvent.As<GfMenuObjEvent_BattleChallengeTelopOpen>();

			This->Reset();

			This->bTimeUp = mm::OneOf(Event.Mode, GfMenuBattleChallengeTelopMode_WaveTimeUp, GfMenuBattleChallengeTelopMode_FailedTimeUp);

			switch (Event.Mode)
			{
				case GfMenuBattleChallengeTelopMode_Title:
					This->Sequence.Call(&GfMenuObjBattleChallengeTelop::SeqStartTitleOpen);
					break;
				case GfMenuBattleChallengeTelopMode_Wave:
				case GfMenuBattleChallengeTelopMode_WaveTimeUp:
					This->Sequence.Call(&GfMenuObjBattleChallengeTelop::SeqWaveOpen);
					This->WaveIndexRef->SetValue(Event.WaveIndex);
					break;
				case GfMenuBattleChallengeTelopMode_Success:
					This->Sequence.Call(&GfMenuObjBattleChallengeTelop::SeqSuccessOpen);
					break;
				case GfMenuBattleChallengeTelopMode_Failed:
				case GfMenuBattleChallengeTelopMode_FailedTimeUp:
					This->Sequence.Call(&GfMenuObjBattleChallengeTelop::SeqFailedOpen);
					break;
			}

			if (This->Sequence.IsRunning())
			{
				MainLayAcc.SetDisp(true);
				MainLayAcc.SetSuspend(false);

				bOpen = true;
			}
			else
			{
				TermCallContext(MainLayAcc);
			}

			break;
		}
		case GfMenuObjEvent_Close::EventType:
		{
			if (bOpen)
			{
				This->Reset();

				MainLayAcc.SetDisp(true);
				MainLayAcc.SetSuspend(false);

				TermCallContext(MainLayAcc);

				bOpen = false;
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
