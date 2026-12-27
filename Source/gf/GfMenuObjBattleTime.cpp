#include "GfMenuObjBattleTime.h"

#include "GfGameArena.h"
#include "GfGameManager.h"
#include "GfMenuAdapterManager.h"
#include "GfMenuBattleAdapter.h"
#include "GfMenuObjUtil.h"
#include "UIO_mnu108_btl_time.h"

#include "ui/EventCondition.h"
#include "ui/ObjAcc.h"

static constexpr uint32 COND_ID_ETHER_FULL = 1;

static void SendTypeEvent(ui::ObjAcc InMainLayAcc, GfMenuBattleTimeType InType, const ui::ObjEvent& InEvent)
{
	if (InType == GfMenuBattleTimeType_Time)
	{
		GfMenuObj::SendEvent(InMainLayAcc[LAY_time], InEvent);
	}
	else if (InType == GfMenuBattleTimeType_Ether)
	{
		if (GfGameManager::IsBattleChallengeActive())
		{
			GfMenuObj::SendEvent(InMainLayAcc[LAY_ether], InEvent);
		}
	}
	else if (InType == GfMenuBattleTimeType_Score)
	{
		if (GfGameManager::IsBattleChallengeActive())
		{
			GfMenuObj::SendEvent(InMainLayAcc[LAY_score], InEvent);
		}
	}
}

void GfMenuObjBattleTime::Open(GfMenuBattleTimeType InType, uint32 InParam)
{
	ui::ObjAcc MainLayAcc(GetAttachedObj(GfMenuCallContextType_BattleTime));

	if (MainLayAcc.IsTerm())
	{
		return;
	}

	SendTypeEvent(MainLayAcc, InType, GfMenuObjEvent_BattleTimeOpen(InParam));
}

void GfMenuObjBattleTime::Close(GfMenuBattleTimeType InType)
{
	ui::ObjAcc MainLayAcc(GetAttachedObj(GfMenuCallContextType_BattleTime));

	if (MainLayAcc.IsTerm())
	{
		return;
	}

	SendTypeEvent(MainLayAcc, InType, GfMenuObjEvent_Close());
}

void GfMenuObjBattleTime::OpenFromBattleChallenge()
{
	if (GfGameManager::IsBattleChallengeInstalled())
	{
		Open(GfMenuBattleTimeType_Time);
		Open(GfMenuBattleTimeType_Ether);

		switch (GfGameArena::GetMenuInfo().Type)
		{
			case GfArenaChallengeType_ScoreAttack:
				Open(GfMenuBattleTimeType_Score, 0);
				break;
			case GfArenaChallengeType_ThirdParty:
				Open(GfMenuBattleTimeType_Score, 1);
				break;
			default:
				Close(GfMenuBattleTimeType_Score);
				break;
		}
	}
}

void GfMenuObjBattleTime::CloseAll()
{
	Close(GfMenuBattleTimeType_Time);

	if (GfGameManager::IsBattleChallengeInstalled())
	{
		Close(GfMenuBattleTimeType_Ether);
		Close(GfMenuBattleTimeType_Score);
	}
}

void GfMenuObjBattleTime::Reset()
{
	ui::ObjAcc MainLayAcc(GetAttachedObj(GfMenuCallContextType_BattleTime));

	if (MainLayAcc.IsTerm())
	{
		return;
	}

	SendTypeEvent(MainLayAcc, GfMenuBattleTimeType_Time, GfMenuObjEvent_BattleTimeReset());

	if (GfGameManager::IsBattleChallengeInstalled())
	{
		SendTypeEvent(MainLayAcc, GfMenuBattleTimeType_Ether, GfMenuObjEvent_BattleTimeReset());
		SendTypeEvent(MainLayAcc, GfMenuBattleTimeType_Score, GfMenuObjEvent_BattleTimeReset());
	}
}

void GfMenuObjBattleTime::NoticeNewRecord()
{
	ui::ObjAcc MainLayAcc(GetAttachedObj(GfMenuCallContextType_BattleTime));

	if (MainLayAcc.IsTerm())
	{
		return;
	}

	SendTypeEvent(MainLayAcc, GfMenuBattleTimeType_Time, GfMenuObjEvent_BattleTimeNoticeNewRecord());
}

void GfMenuObjBattleTime::NoticeTimeLimit()
{
	ui::ObjAcc MainLayAcc(GetAttachedObj(GfMenuCallContextType_BattleTime));

	if (MainLayAcc.IsTerm())
	{
		return;
	}

	SendTypeEvent(MainLayAcc, GfMenuBattleTimeType_Time, GfMenuObjEvent_BattleTimeNoticeTimeLimit());
}

GfMenuObjBattleTime::GfMenuObjBattleTime(ui::ObjHandle InRootHandle)
	: GfMenuObj(InRootHandle)
	, NewRecordSequence(this)
	, GetBoxSequence(this)
{
}

GfMenuObjBattleTime::~GfMenuObjBattleTime()
{
}

void GfMenuObjBattleTime::Initialize()
{
	ui::ObjAcc MainLayAcc = RootAcc[LAY_main];

	AttachExternalCall(GfMenuCallContextType_BattleTime, MainLayAcc);

	ui::ObjAcc TimeLayAcc = MainLayAcc[LAY_time];

	CreateListener<TimeListener>(this, TimeLayAcc);

	GfMenuBattleAdapter::Create(TimeLayAcc[TXT_time], GfMenuBattleAdapterMode_Time_BattleTime);
	GfMenuBattleAdapter::Create(TimeLayAcc[TXT_time_shadow], GfMenuBattleAdapterMode_Time_BattleTime);

	if (GfGameManager::IsBattleChallengeInstalled())
	{
		GfMenuAdapterManager::BeginCategory(GfMenuAdapterCategory_BattleChallenge);

		ui::ObjAcc EtherLayAcc = MainLayAcc[LAY_ether];

		CreateListener<EtherListener>(this, EtherLayAcc);

		if (GfMenuBattleAdapter* Adapter = GfMenuBattleAdapter::Create(EtherLayAcc[TXT_ether_num], GfMenuBattleAdapterMode_Num_BattleChallengeEtherCube))
		{
			Adapter->SetNumberInterpolateMode(0.25f);
		}

		if (GfMenuBattleAdapter* Adapter = GfMenuBattleAdapter::Create(EtherLayAcc[TXT_ether_num_shadow], GfMenuBattleAdapterMode_Num_BattleChallengeEtherCube))
		{
			Adapter->SetNumberInterpolateMode(0.25f);
		}

		for (uint32 i = 0; i < 3; ++i)
		{
			if (GfMenuBattleAdapter* Adapter = GfMenuBattleAdapter::Create(EtherLayAcc[IMG_ether_box_icon$(i)], GfMenuBattleAdapterMode_Num_BattleChallengeBoxRate))
			{
				Adapter->SetNumberInterpolateMode(0.25f);
				Adapter->SetIndex(i);

				AddNumberEventCondition(EtherLayAcc, EtherLayAcc[IMG_ether_box_icon$(i)], COND_ID_ETHER_FULL, i, 1.0f);
			}
		}

		ui::ObjAcc ScoreLayAcc = MainLayAcc[LAY_score];

		CreateListener<ScoreListener>(this, ScoreLayAcc);

		if (GfMenuBattleAdapter* Adapter = GfMenuBattleAdapter::Create(ScoreLayAcc[TXT_score_num], GfMenuBattleAdapterMode_Num_BattleChallengeScore))
		{
			Adapter->SetNumberInterpolateMode(0.25f);
		}

		if (GfMenuBattleAdapter* Adapter = GfMenuBattleAdapter::Create(ScoreLayAcc[TXT_score_num_shadow], GfMenuBattleAdapterMode_Num_BattleChallengeScore))
		{
			Adapter->SetNumberInterpolateMode(0.25f);
		}

		if (GfMenuBattleAdapter* Adapter = GfMenuBattleAdapter::Create(ScoreLayAcc[TXT_score_num_slash_num], GfMenuBattleAdapterMode_Num_BattleChallengeScore))
		{
			Adapter->SetNumberInterpolateMode(0.25f);
		}

		if (GfMenuBattleAdapter* Adapter = GfMenuBattleAdapter::Create(ScoreLayAcc[TXT_score_num_slash_num_sw], GfMenuBattleAdapterMode_Num_BattleChallengeScore))
		{
			Adapter->SetNumberInterpolateMode(0.25f);
		}

		if (GfMenuBattleAdapter* Adapter = GfMenuBattleAdapter::Create(ScoreLayAcc[TXT_score_num_slash_max], GfMenuBattleAdapterMode_Num_BattleChallengeScoreNeed))
		{
			Adapter->SetNumberInterpolateMode(0.25f);
		}

		if (GfMenuBattleAdapter* Adapter = GfMenuBattleAdapter::Create(ScoreLayAcc[TXT_score_num_slash_max_sw], GfMenuBattleAdapterMode_Num_BattleChallengeScoreNeed))
		{
			Adapter->SetNumberInterpolateMode(0.25f);
		}

		GfMenuAdapterManager::EndCategory();
	}

	MainLayAcc[LAY_time].SetScaleAnchor(ui::ObjScaleAnchor_LeftTop);
	MainLayAcc[LAY_ether].SetScaleAnchor(ui::ObjScaleAnchor_LeftTop);
	MainLayAcc[LAY_score].SetScaleAnchor(ui::ObjScaleAnchor_RightTop);

	GfMenuObj::Initialize();

	Reset();
}

void GfMenuObjBattleTime::Update()
{
	NewRecordSequence.Update();
	GetBoxSequence.Update();
}

void GfMenuObjBattleTime::ResetGetBox()
{
	ui::ObjAcc BoxGetTxtAcc = RootAcc[TXT_ether_box_get];

	StopControl(BoxGetTxtAcc);

	BoxGetTxtAcc.SetDisp(false);
}

bool GfMenuObjBattleTime::SeqNewRecordFadeIn()
{
	ui::ObjAcc NewRecordLayAcc = RootAcc[LAY_time_new_record];

	NewRecordLayAcc.SetDisp(true);

	NewRecordLayAcc[TXT_time_new_record].SetDisp(true);

	StartControl(NewRecordLayAcc[TXT_time_new_record], GfMenuControlBuilder()
		.Motion("cmn_fade_motion_lr", "fade_in_l")
		.StartDefault()
		.EndDefault());

	NewRecordLayAcc[IMG_time_new_record_eff].StartAnimation("start");

	NewRecordSequence.Wait(5);
	NewRecordSequence.Call(&GfMenuObjBattleTime::SeqNewRecordSe);
	NewRecordSequence.Call(&GfMenuObjBattleTime::SeqNewRecordWait);

	return true;
}

bool GfMenuObjBattleTime::SeqNewRecordSe()
{
	GfMenuObjUtil::PlaySe(GfMenuSeId_ArtsReady);

	return true;
}

bool GfMenuObjBattleTime::SeqNewRecordWait()
{
	if (RootAcc[IMG_time_new_record_eff].IsPlayingAnimation())
	{
		return false;
	}

	NewRecordSequence.Call(&GfMenuObjBattleTime::SeqNewRecordFadeOut);

	return true;
}

bool GfMenuObjBattleTime::SeqNewRecordFadeOut()
{
	ui::ObjAcc NewRecordLayAcc = RootAcc[LAY_time_new_record];

	StartControl(NewRecordLayAcc[TXT_time_new_record], GfMenuControlBuilder()
		.Motion("cmn_fade_motion_lr", "fade_out_r")
		.StartDefault()
		.EndDefault()
		.EndHide());

	NewRecordSequence.Call(&GfMenuObjBattleTime::SeqNewRecordFadeWait);

	return true;
}

bool GfMenuObjBattleTime::SeqNewRecordFadeWait()
{
	if (IsControlBusy(RootAcc[TXT_time_new_record]))
	{
		return false;
	}

	NewRecordSequence.Call(&GfMenuObjBattleTime::SeqNewRecordEnd);

	return true;
}

bool GfMenuObjBattleTime::SeqNewRecordEnd()
{
	RootAcc[LAY_time_new_record].SetDisp(false);

	SendEvent(RootAcc[LAY_time], GfMenuObjEvent_BattleTimeNoticeNewRecordClose());

	return true;
}

bool GfMenuObjBattleTime::SeqGetBoxStart()
{
	ResetGetBox();

	RootAcc[TXT_ether_box_get].SetDisp(true);

	StartControl(RootAcc[TXT_ether_box_get], GfMenuControlBuilder()
		.Motion("cmn_fade_motion_lr", "fade_in_l")
		.StartDefault()
		.EndDefault());

	GetBoxSequence.Call(&GfMenuObjBattleTime::SeqGetBoxWait);

	return true;
}

bool GfMenuObjBattleTime::SeqGetBoxWait()
{
	if (IsControlBusy(RootAcc[TXT_ether_box_get]))
	{
		return false;
	}

	GetBoxSequence.Wait(60);
	GetBoxSequence.Call(&GfMenuObjBattleTime::SeqGetBoxEnd);

	return true;
}

bool GfMenuObjBattleTime::SeqGetBoxEnd()
{
	StartControl(RootAcc[TXT_ether_box_get], GfMenuControlBuilder()
		.Motion("cmn_fade_motion_lr", "fade_out_r")
		.StartDefault()
		.EndDefault()
		.EndHide());

	return true;
}

void GfMenuObjBattleTime::TimeListener::ReceiveEvent(const ui::ObjEvent& InEvent, ui::ObjHandle InObjHandle)
{
	ui::ObjAcc TimeLayAcc(InObjHandle);

	switch (InEvent.Type)
	{
		case ui::ObjEvent_Initialize::EventType:
		{
			TimeLayAcc.SetDisp(false);
			TimeLayAcc.SetSuspend(true);

			bOpen = false;
			bNewRecord = false;
			bReset = true;
			ControlHandle = ui::ControlHandle();

			break;
		}
		case ui::ObjEvent_ControlEnd::EventType:
		{
			const ui::ObjEvent_ControlEnd& Event = InEvent.As<ui::ObjEvent_ControlEnd>();

			if (Event.Param == 2 and not bOpen)
			{
				TimeLayAcc.SetSuspend(true);
			}

			break;
		}
		case GfMenuObjEvent_BattleTimeOpen::EventType:
		{
			if (not bOpen)
			{
				ui::ControlHandle NewControlHandle = StartPresetControl(TimeLayAcc, GfMenuPresetControlBuilder()
					.Left()
					.In()
					.Delay((bReset and GfGameManager::IsBattleChallengeActive()) ? 0.5f : 0.0f)
					.EndKeepSlot()
					.Slot(ControlHandle)
					.EventParam(1));

				if (NewControlHandle)
				{
					bOpen = true;
					ControlHandle = NewControlHandle;
				}

				ClearNewRecord(TimeLayAcc);

				TimeLayAcc.SetSuspend(false);

				bReset = false;
			}
			else if (bNewRecord)
			{
				ClearNewRecord(TimeLayAcc);
			}

			break;
		}
		case GfMenuObjEvent_Close::EventType:
		{
			if (bOpen)
			{
				if (This->NewRecordSequence.IsRunning())
				{
					bNewRecord = true;
				}
				else
				{
					ui::ControlHandle NewControlHandle = StartPresetControl(TimeLayAcc, GfMenuPresetControlBuilder()
						.Left()
						.Out()
						.EndKeepSlot()
						.Slot(ControlHandle)
						.EventParam(2));

					if (NewControlHandle)
					{
						bOpen = false;
						ControlHandle = NewControlHandle;
					}

					ClearNewRecord(TimeLayAcc);
				}
			}

			break;
		}
		case GfMenuObjEvent_BattleTimeNoticeNewRecord::EventType:
		{
			if (bOpen)
			{
				This->NewRecordSequence.Clear();
				This->NewRecordSequence.Call(&GfMenuObjBattleTime::SeqNewRecordFadeIn);
			}

			break;
		}
		case GfMenuObjEvent_BattleTimeNoticeTimeLimit::EventType:
		{
			StartControl(TimeLayAcc[LAY_time_info], GfMenuControlBuilder()
				.ColorMul(GfMenuObjUtil::GetPresetColor("tgt_cursor_lv01"))
				.Duration(1.0f)
				.Curve(ui::CurveType_Triangle)
				.Loop()
				.EndDefault());

			break;
		}
		case GfMenuObjEvent_BattleTimeNoticeNewRecordClose::EventType:
		{
			if (bNewRecord)
			{
				Close(GfMenuBattleTimeType_Time);
			}

			break;
		}
		case GfMenuObjEvent_BattleTimeReset::EventType:
		{
			StopControl(TimeLayAcc[LAY_time_info]);

			bReset = true;

			break;
		}
		default:
		{
			GfMenuObjListener::ReceiveEvent(InEvent, InObjHandle);

			break;
		}
	}
}

void GfMenuObjBattleTime::TimeListener::ClearNewRecord(ui::ObjAcc TimeLayAcc)
{
	TimeLayAcc[LAY_time_new_record].SetDisp(false);

	This->NewRecordSequence.Clear();

	bNewRecord = false;
}

void GfMenuObjBattleTime::EtherListener::ReceiveEvent(const ui::ObjEvent& InEvent, ui::ObjHandle InObjHandle)
{
	ui::ObjAcc EtherLayAcc(InObjHandle);

	switch (InEvent.Type)
	{
		case ui::ObjEvent_Initialize::EventType:
		{
			EtherLayAcc.SetDisp(false);
			EtherLayAcc.SetSuspend(true);

			bOpen = false;
			ControlHandle = ui::ControlHandle();

			break;
		}
		case ui::ObjEvent_ControlEnd::EventType:
		{
			const ui::ObjEvent_ControlEnd& Event = InEvent.As<ui::ObjEvent_ControlEnd>();

			if (Event.Param == 2 and not bOpen)
			{
				EtherLayAcc.SetSuspend(true);
			}

			break;
		}
		case ui::ObjEvent_AnimationEnd::EventType:
		{
			const ui::ObjEvent_AnimationEnd& Event = InEvent.As<ui::ObjEvent_AnimationEnd>();

			if (EtherLayAcc[IMG_ether_box_icon_eff$(Event.Param)].IsDisp())
			{
				EtherLayAcc[LAY_ether_box_icon$(Event.Param)].SetDisp(false);
				EtherLayAcc[LAY_ether_box_loop$(Event.Param)].SetAlpha(1.0f);
			}

			break;
		}
		case ui::ObjEvent_Condition::EventType:
		{
			const ui::ObjEvent_Condition& Event = InEvent.As<ui::ObjEvent_Condition>();

			if (Event.Id == COND_ID_ETHER_FULL)
			{
				if (Event.Result == ui::EventConditionResult_NumberEqual)
				{
					EtherLayAcc[IMG_ether_box_icon$(Event.Index)].SetAlpha(0.0f);
					EtherLayAcc[IMG_ether_box_icon_eff$(Event.Index)].SetDisp(true);
					EtherLayAcc[IMG_ether_box_icon_eff$(Event.Index)].StartAnimation("get");

					HookAnimationEvent(EtherLayAcc, EtherLayAcc[IMG_ether_box_icon_eff$(Event.Index)], Event.Index);

					GfMenuObjUtil::PlaySe("dlc_se_btl_chbtl006");

					This->GetBoxSequence.Clear();
					This->GetBoxSequence.Call(&GfMenuObjBattleTime::SeqGetBoxStart);
				}
				else if (Event.Result == ui::EventConditionResult_NumberLess)
				{
					EtherLayAcc[IMG_ether_box_icon$(Event.Index)].SetAlpha(1.0f);
					EtherLayAcc[IMG_ether_box_icon_eff$(Event.Index)].SetDisp(false);
					EtherLayAcc[LAY_ether_box_icon$(Event.Index)].SetDisp(true);
					EtherLayAcc[LAY_ether_box_loop$(Event.Index)].SetAlpha(0.0f);
				}
			}

			break;
		}
		case GfMenuObjEvent_BattleTimeOpen::EventType:
		{
			if (not bOpen)
			{
				ui::ControlHandle NewControlHandle = StartPresetControl(EtherLayAcc, GfMenuPresetControlBuilder()
					.Left()
					.In()
					.Delay(GfGameManager::IsBattleChallengeActive() ? 0.5f : 0.0f)
					.EndKeepSlot()
					.Slot(ControlHandle)
					.EventParam(1));

				if (NewControlHandle)
				{
					bOpen = true;
					ControlHandle = NewControlHandle;
				}

				This->ResetGetBox();

				EtherLayAcc.SetSuspend(false);
			}

			break;
		}
		case GfMenuObjEvent_Close::EventType:
		{
			if (bOpen)
			{
				ui::ControlHandle NewControlHandle = StartPresetControl(EtherLayAcc, GfMenuPresetControlBuilder()
					.Left()
					.Out()
					.EndKeepSlot()
					.Slot(ControlHandle)
					.EventParam(2));

				if (NewControlHandle)
				{
					bOpen = false;
					ControlHandle = NewControlHandle;
				}

				This->ResetGetBox();
			}

			break;
		}
		case GfMenuObjEvent_BattleTimeReset::EventType:
		{
			for (uint32 i = 0; i < 3; ++i)
			{
				EtherLayAcc[IMG_ether_box_icon$(i)].SetAlpha(1.0f);
				EtherLayAcc[IMG_ether_box_icon_eff$(i)].SetDisp(false);
				EtherLayAcc[LAY_ether_box_icon$(i)].SetDisp(true);
				EtherLayAcc[LAY_ether_box_loop$(i)].SetAlpha(0.0f);
				EtherLayAcc[IMG_ether_box_icon$(i)].StartAnimation("percent", true);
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

void GfMenuObjBattleTime::ScoreListener::ReceiveEvent(const ui::ObjEvent& InEvent, ui::ObjHandle InObjHandle)
{
	ui::ObjAcc ScoreLayAcc(InObjHandle);

	switch (InEvent.Type)
	{
		case ui::ObjEvent_Initialize::EventType:
		{
			ScoreLayAcc.SetDisp(false);
			ScoreLayAcc.SetSuspend(true);

			bOpen = false;
			ControlHandle = ui::ControlHandle();

			break;
		}
		case ui::ObjEvent_ControlEnd::EventType:
		{
			const ui::ObjEvent_ControlEnd& Event = InEvent.As<ui::ObjEvent_ControlEnd>();

			if (Event.Param == 2 and not bOpen)
			{
				ScoreLayAcc.SetSuspend(true);
			}

			break;
		}
		case GfMenuObjEvent_BattleTimeOpen::EventType:
		{
			const GfMenuObjEvent_BattleTimeOpen& Event = InEvent.As<GfMenuObjEvent_BattleTimeOpen>();

			if (not bOpen)
			{
				ScoreLayAcc[LAY_score_index_score].SetDisp(Event.Param == 0);
				ScoreLayAcc[LAY_score_num].SetDisp(Event.Param == 0);
				ScoreLayAcc[LAY_score_index_kill].SetDisp(Event.Param == 1);
				ScoreLayAcc[LAY_score_num_max].SetDisp(Event.Param == 1);

				ui::ControlHandle NewControlHandle = StartPresetControl(ScoreLayAcc, GfMenuPresetControlBuilder()
					.Right()
					.In()
					.Delay(GfGameManager::IsBattleChallengeActive() ? 0.5f : 0.0f)
					.EndKeepSlot()
					.Slot(ControlHandle)
					.EventParam(1));

				if (NewControlHandle)
				{
					bOpen = true;
					ControlHandle = NewControlHandle;
				}

				ScoreLayAcc.SetSuspend(false);
			}

			break;
		}
		case GfMenuObjEvent_Close::EventType:
		{
			if (bOpen)
			{
				ui::ControlHandle NewControlHandle = StartPresetControl(ScoreLayAcc, GfMenuPresetControlBuilder()
					.Right()
					.Out()
					.EndKeepSlot()
					.Slot(ControlHandle)
					.EventParam(2));

				if (NewControlHandle)
				{
					bOpen = false;
					ControlHandle = NewControlHandle;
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
