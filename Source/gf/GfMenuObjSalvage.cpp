#include "GfMenuObjSalvage.h"

#include "GfArenaBattle.h"
#include "GfArenaUtil.h"
#include "GfGameArena.h"
#include "GfGameManager.h"
#include "GfMenuAdapterManager.h"
#include "GfMenuBattleAdapter.h"
#include "GfMenuBattleChallengeAdapter.h"
#include "GfMenuObjOperationInfo.h"
#include "GfMenuObjUtil.h"
#include "GfMenuReference.h"
#include "GfMenuReferenceNumber.h"
#include "GfSaveData.h"
#include "UIO_mnu064_salvage.h"

#include "ui/EventCondition.h"
#include "ui/InputLayer.h"
#include "ui/ObjAcc.h"

static constexpr uint32 COND_ID_BOX_FULL = 1;

static constexpr ui::Name RecordLayNames[] =
{
	LAY_time_new_record,
	LAY_ether_new_record,
	LAY_score_new_record,
};
static constexpr ui::Name RecordTxtNames[] =
{
	TXT_time_new_record,
	TXT_ether_new_record,
	TXT_score_new_record,
};
static constexpr ui::Name RecordImgNames[] =
{
	IMG_time_new_record_eff,
	IMG_ether_new_record_eff,
	IMG_score_new_record_eff,
};

void GfMenuObjSalvage::SetBattleChallengeNewRecord(bool bInEnable)
{
	if (GfGameManager::IsBattleChallengeInstalled())
	{
		bBattleChallengeNewRecord = bInEnable;
	}
}

void GfMenuObjSalvage::OpenResult(GfMenuCallContext* InCallContext, uint8 InRank, bool bInBattleChallenge)
{
	if (CheckCallContextStart(InCallContext))
	{
		if (bInBattleChallenge and not GfGameManager::IsBattleChallengeInstalled())
		{
			InCallContext->Abort();

			return;
		}

		if (bInBattleChallenge)
		{
			InRank = 1;
		}

		ui::ObjAcc ResultLayAcc(GetAttachedObj(GfMenuCallContextType_Salvage), LAY_result);

		SendEvent(ResultLayAcc, GfMenuObjEvent_SalvageResultOpen(InRank, bInBattleChallenge));
		StartCallContext(InCallContext, GfMenuCallContextType_Salvage, ResultLayAcc);
	}
}

void GfMenuObjSalvage::OpenRecord(GfMenuCallContext* InCallContext)
{
	if (not GfGameManager::IsBattleChallengeInstalled() or not GfGameArena::IsActive())
	{
		InCallContext->Abort();

		return;
	}

	if (CheckCallContextStart(InCallContext))
	{
		ui::ObjAcc RecordLayAcc(GetAttachedObj(GfMenuCallContextType_Salvage), LAY_record);

		SendEvent(RecordLayAcc, GfMenuObjEvent_Open());
		StartCallContext(InCallContext, GfMenuCallContextType_Salvage, RecordLayAcc);
	}
}

GfMenuObjSalvage::GfMenuObjSalvage(ui::ObjHandle InRootHandle)
	: GfMenuObj(InRootHandle)
	, Sequence(this)
{
	ChallengeIdRef <<= GfMenuReferenceNumber::Create(MM_TAG_CALL());
}

GfMenuObjSalvage::~GfMenuObjSalvage()
{
}

void GfMenuObjSalvage::Initialize()
{
	ui::ObjAcc MainLayAcc = RootAcc[LAY_main];

	AttachExternalCall(GfMenuCallContextType_Salvage, MainLayAcc);
	CreateListener<ResultListener>(this, MainLayAcc[LAY_result]);

	GfMenuAdapterManager::BeginCategory(GfMenuAdapterCategory_BattleChallenge);

	CreateListener<RecordListener>(this, MainLayAcc[LAY_record]);

	ui::ObjAcc TimeLayAcc = MainLayAcc[LAY_result$01];

	GfMenuBattleChallengeAdapter::CreateFromReference(TimeLayAcc[TXT_time], GfMenuBattleChallengeAdapterMode_Time_Clear, ChallengeIdRef, true);
	GfMenuBattleChallengeAdapter::CreateFromReference(TimeLayAcc[TXT_time_shadow], GfMenuBattleChallengeAdapterMode_Time_Clear, ChallengeIdRef, true);

	ui::ObjAcc EtherCubeLayAcc = MainLayAcc[LAY_result$02];

	GfMenuBattleAdapter::Create(EtherCubeLayAcc[TXT_ether_num], GfMenuBattleAdapterMode_Num_BattleChallengeEtherCube);
	GfMenuBattleAdapter::Create(EtherCubeLayAcc[TXT_ether_num_shadow], GfMenuBattleAdapterMode_Num_BattleChallengeEtherCube);

	ui::ObjAcc RecordLayAcc = MainLayAcc[LAY_record];

	for (uint32 i = 0; i < 3; ++i)
	{
		ui::ObjAcc BoxIconAcc = EtherCubeLayAcc[IMG_ether_box_icon$(i)];

		if (GfMenuBattleAdapter* Adapter = GfMenuBattleAdapter::Create(BoxIconAcc, GfMenuBattleAdapterMode_Num_BattleChallengeBoxRate))
		{
			Adapter->SetIndex(i);

			BoxIconAcc.StartAnimation("percent", true);

			AddNumberEventCondition(RecordLayAcc, BoxIconAcc, COND_ID_BOX_FULL, i, 1.0f);
		}
	}

	ui::ObjAcc ScoreLayAcc = MainLayAcc[LAY_result$03];

	GfMenuBattleAdapter::Create(ScoreLayAcc[TXT_score_num], GfMenuBattleAdapterMode_Num_BattleChallengeScore);
	GfMenuBattleAdapter::Create(ScoreLayAcc[TXT_score_num_shadow], GfMenuBattleAdapterMode_Num_BattleChallengeScore);

	GfMenuAdapterManager::EndCategory();

	GfMenuObj::Initialize();
}

void GfMenuObjSalvage::Update()
{
	Sequence.Update();
}

bool GfMenuObjSalvage::SeqResultAppear()
{
	ui::ObjAcc ResultLayAcc = RootAcc[LAY_result];

	if (not bAnimation)
	{
		ResultLayAcc.SetDisp(true);
		ResultLayAcc[LAY_result_index_normal].SetDisp(not bBattleChallenge);
		ResultLayAcc[LAY_result_index_bch].SetDisp(bBattleChallenge);

		StartControl(ResultLayAcc[LAY_result_index], GfMenuControlBuilder()
			.Motion("cmn_fade_motion_lr", "fade_in_r"));

		static constexpr const char* AnimationNames[] =
		{
			"rank_1",
			"rank_2",
			"rank_3",
			"rank_4",
		};

		ResultLayAcc[IMG_result_rating].StartAnimation(AnimationNames[Rank]);

		bAnimation = true;

		GfMenuObjUtil::PlayJingle(GfMenuBgmId_JingleSalvageResult);

		return false;
	}

	if (ResultLayAcc[IMG_result_rating].IsPlayingAnimation())
	{
		return false;
	}

	bAnimation = false;

	Sequence.Call(&GfMenuObjSalvage::SeqResultLeave);

	return true;
}

bool GfMenuObjSalvage::SeqResultLeave()
{
	ui::ObjAcc ResultLayAcc = RootAcc[LAY_result];

	if (not bAnimation)
	{
		StartControl(ResultLayAcc, GfMenuControlBuilder()
			.Motion("cmn_fade_motion_lr", "fade_out_l")
			.EndDefault()
			.EndHide());

		bAnimation = true;

		return false;
	}

	if (IsControlBusy(ResultLayAcc))
	{
		return false;
	}

	bAnimation = false;

	Sequence.Call(&GfMenuObjSalvage::SeqResultEnd);

	return true;
}

bool GfMenuObjSalvage::SeqResultEnd()
{
	ui::ObjAcc ResultLayAcc = RootAcc[LAY_result];

	TermCallContext(ResultLayAcc);

	return true;
}

bool GfMenuObjSalvage::SeqRecordInfoOpen()
{
	ui::ObjAcc RecordLayAcc = RootAcc[LAY_record];

	const GfArenaMenuInfo& MenuInfo = GfGameArena::GetMenuInfo();

	ChallengeIdRef->SetValue(MenuInfo.ChallengeId);

	uint32 ResultCount = MenuInfo.Type == GfArenaChallengeType_Normal ? 2 : 3;
	mm::Recti16 Range = RecordLayAcc.GetLayoutRect("bar_dummy_range");
	mm::Recti16 Center = RecordLayAcc.GetLayoutRect("bar_dummy_center");

	GfMenuObjUtil::PlaceObjectsVert(RecordLayAcc, LAY_result$, ResultCount, mm::Recti16::GetCenter(Range), Center.Pos.Y - Range.Pos.Y);

	uint32 ResultObjCount = RecordLayAcc.CountChildren(LAY_result$);

	for (uint32 i = 0; i < ResultObjCount; ++i)
	{
		RecordLayAcc[LAY_result$(i)].SetDisp(i < ResultCount);
	}

	RecordLayAcc[LAY_score_index_score].SetDisp(MenuInfo.Type == GfArenaChallengeType_ScoreAttack);
	RecordLayAcc[LAY_score_index_kill].SetDisp(MenuInfo.Type == GfArenaChallengeType_ThirdParty);
	RecordLayAcc[LAY_score_index_lv].SetDisp(MenuInfo.Type == GfArenaChallengeType_LevelUp);
	RecordLayAcc[IMG_result_info_base].StartAnimation("loop");
	RecordLayAcc.SetDisp(true);

	WaitControlHandle = StartControl(RecordLayAcc, GfMenuControlBuilder()
		.Motion("cmn_fade_motion_lr", "fade_in_l")
		.StartDefault());

	RecordLayAcc[LAY_time_new_record].SetDisp(false);

	bRecordConfirm = false;

	GfMenuObjUtil::PlayJingle(GfMenuBgmId_JingleChainAttackResult);

	Sequence.Call(&GfMenuObjSalvage::SeqCtrlWait);

	NewRecordBitmap = 0;

	if (GfGameArena::GetBattle().IsWin())
	{
		const GfArenaChallengeRecordData& RecordData = GfArenaUtil::GetArenaChallengeRecordData(MenuInfo.ChallengeId, GfMenuReference::GetBattleChallengeDifficulty());

		mm::Bit::Set(NewRecordBitmap, 0, bBattleChallengeNewRecord);

		if (RecordData.ClearTime != 0 and MenuInfo.EtherCube > RecordData.EtherCube)
		{
			mm::Bit::Set(NewRecordBitmap, 1);
		}

		if (MenuInfo.Type != GfArenaChallengeType_Normal and RecordData.ClearTime != 0 and MenuInfo.Score > RecordData.Score)
		{
			mm::Bit::Set(NewRecordBitmap, 2);
		}

		if (NewRecordBitmap != 0)
		{
			Sequence.Call(&GfMenuObjSalvage::SeqNewRecordFadeIn);
			Sequence.Wait(5);
			Sequence.Call(&GfMenuObjSalvage::SeqNewRecordSE);
			Sequence.Call(&GfMenuObjSalvage::SeqNewRecordWait);
		}

		bBattleChallengeNewRecord = false;
	}

	Sequence.Call(&GfMenuObjSalvage::SeqRecordStartConfirm);
	Sequence.Call(&GfMenuObjSalvage::SeqRecordWaitConfirm);
	Sequence.Call(&GfMenuObjSalvage::SeqRecordBoxOpen);
	Sequence.Call(&GfMenuObjSalvage::SeqCtrlWait);
	Sequence.Call(&GfMenuObjSalvage::SeqRecordFadeout);

	return true;
}

bool GfMenuObjSalvage::SeqCtrlWait()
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

bool GfMenuObjSalvage::SeqNewRecordFadeIn()
{
	for (uint32 i = 0; i < mm::CountOf(RecordLayNames); ++i)
	{
		if (mm::Bit::Test(NewRecordBitmap, i))
		{
			ui::ObjAcc LayAcc = RootAcc[RecordLayNames[i]];
			ui::ObjAcc TxtAcc = LayAcc[RecordTxtNames[i]];

			LayAcc.SetDisp(true);
			TxtAcc.SetDisp(true);

			StartControl(TxtAcc, GfMenuControlBuilder()
				.Motion("cmn_fade_motion_lr", "fade_in_r")
				.StartDefault());

			LayAcc[RecordImgNames[i]].StartAnimation("start");
		}
	}

	return true;
}

bool GfMenuObjSalvage::SeqNewRecordSE()
{
	GfMenuObjUtil::PlaySe("dlc_se_btl_chbtl004");

	return true;
}

bool GfMenuObjSalvage::SeqNewRecordWait()
{
	for (uint32 i = 0; i < mm::CountOf(RecordImgNames); ++i)
	{
		if (mm::Bit::Test(NewRecordBitmap, i) and RootAcc[RecordImgNames[i]].IsPlayingAnimation())
		{
			return false;
		}
	}

	return true;
}

bool GfMenuObjSalvage::SeqRecordStartConfirm()
{
	ui::ObjAcc RecordLayAcc = RootAcc[LAY_record];

	EnableInput(RecordLayAcc);

	GfMenuObjOperationInfo::Open(RecordLayAcc);
	GfMenuObjOperationInfo::SetGuideDisp(false);

	return true;
}

bool GfMenuObjSalvage::SeqRecordWaitConfirm()
{
	return bRecordConfirm;
}

bool GfMenuObjSalvage::SeqRecordBoxOpen()
{
	ui::ObjAcc RecordLayAcc = RootAcc[LAY_record];

	WaitControlHandle = ui::ControlHandle();

	for (uint32 i = 0; i < 3; ++i)
	{
		if (not RecordLayAcc[LAY_ether_box_icon$(i)].IsDisp())
		{
			WaitControlHandle = StartControl(RecordLayAcc[LAY_ether_box_loop$(i)], GfMenuControlBuilder()
				.PosAddTop(40)
				.FadeOut()
				.Duration(0.5f)
				.Delay(i * 0.2f)
				.Curve(ui::CurveType_Sin90Rev)
				.StartDefault()
				.EndHide());
		}
	}

	return true;
}

bool GfMenuObjSalvage::SeqRecordFadeout()
{
	ui::ObjAcc RecordLayAcc = RootAcc[LAY_record];

	RecordLayAcc.SetDisp(true);

	WaitControlHandle = StartControl(RecordLayAcc, GfMenuControlBuilder()
		.Motion("cmn_fade_motion_lr", "fade_out_r")
		.StartDefault()
		.EndHide());

	GfMenuObjUtil::PlaySeConfirm();

	Sequence.Call(&GfMenuObjSalvage::SeqCtrlWait);
	Sequence.Call(&GfMenuObjSalvage::SeqRecordEnd);

	return true;
}

bool GfMenuObjSalvage::SeqRecordEnd()
{
	ui::ObjAcc RecordLayAcc = RootAcc[LAY_record];

	for (uint32 i = 0; i < 3; ++i)
	{
		RecordLayAcc[LAY_ether_box_icon$(i)].SetDisp(true);
		RecordLayAcc[IMG_ether_box_icon_eff$(i)].SetDisp(false);
		RecordLayAcc[IMG_ether_box_icon$(i)].SetAlpha(1.0f);
		RecordLayAcc[IMG_ether_box_icon$(i)].StartAnimation("percent", true);
		RecordLayAcc[LAY_ether_box_loop$(i)].SetDisp(true);
		RecordLayAcc[LAY_ether_box_loop$(i)].SetAlpha(0.0f);
	}

	RecordLayAcc[LAY_time_new_record].SetDisp(false);
	RecordLayAcc[LAY_ether_new_record].SetDisp(false);
	RecordLayAcc[LAY_score_new_record].SetDisp(false);

	TermCallContext(RecordLayAcc);

	ChallengeIdRef->SetValue(0);

	return true;
}

void GfMenuObjSalvage::ResultListener::ReceiveEvent(const ui::ObjEvent& InEvent, ui::ObjHandle InObjHandle)
{
	ui::ObjAcc ResultLayAcc(InObjHandle);

	switch (InEvent.Type)
	{
		case ui::ObjEvent_Initialize::EventType:
		{
			ResultLayAcc.SetDisp(false);

			break;
		}
		case GfMenuObjEvent_SalvageResultOpen::EventType:
		{
			const GfMenuObjEvent_SalvageResultOpen& Event = InEvent.As<GfMenuObjEvent_SalvageResultOpen>();

			This->Rank = Event.Rank;
			This->bBattleChallenge = Event.bBattleChallenge;

			This->Sequence.Clear();
			This->Sequence.Call(&GfMenuObjSalvage::SeqResultAppear);

			This->bAnimation = false;

			break;
		}
		default:
		{
			GfMenuObjListener::ReceiveEvent(InEvent, InObjHandle);

			break;
		}
	}
}

void GfMenuObjSalvage::RecordListener::ReceiveEvent(const ui::ObjEvent& InEvent, ui::ObjHandle InObjHandle)
{
	ui::ObjAcc RecordLayAcc(InObjHandle);

	switch (InEvent.Type)
	{
		case ui::ObjEvent_Initialize::EventType:
		{
			DisableInput(RecordLayAcc);

			break;
		}
		case ui::ObjEvent_InputAction::EventType:
		{
			const ui::ObjEvent_InputAction& Event = InEvent.As<ui::ObjEvent_InputAction>();

			if (Event.Action == ui::InputActionType_Confirm)
			{
				This->bRecordConfirm = true;

				DisableInput(RecordLayAcc);

				GfMenuObjOperationInfo::Close();
			}

			break;
		}
		case ui::ObjEvent_AnimationEnd::EventType:
		{
			const ui::ObjEvent_AnimationEnd& Event = InEvent.As<ui::ObjEvent_AnimationEnd>();

			if (RecordLayAcc[IMG_ether_box_icon_eff$(Event.Param)].IsDisp())
			{
				RecordLayAcc[LAY_ether_box_icon$(Event.Param)].SetDisp(false);
				RecordLayAcc[LAY_ether_box_loop$(Event.Param)].SetAlpha(1.0f);
			}

			break;
		}
		case ui::ObjEvent_Condition::EventType:
		{
			const ui::ObjEvent_Condition& Event = InEvent.As<ui::ObjEvent_Condition>();

			if (Event.Id == COND_ID_BOX_FULL)
			{
				ui::ObjAcc IconAcc = RecordLayAcc[IMG_ether_box_icon$(Event.Index)];
				ui::ObjAcc EffectAcc = RecordLayAcc[IMG_ether_box_icon_eff$(Event.Index)];

				if (Event.Result == ui::EventConditionResult_NumberLess)
				{
					IconAcc.SetAlpha(1.0f);
					EffectAcc.SetDisp(false);
					RecordLayAcc[LAY_ether_box_icon$(Event.Index)].SetDisp(true);
					RecordLayAcc[LAY_ether_box_loop$(Event.Index)].SetAlpha(0.0f);
				}
				else if (Event.Result == ui::EventConditionResult_NumberEqual)
				{
					IconAcc.SetAlpha(0.0f);
					EffectAcc.SetDisp(true);
					EffectAcc.StartAnimation("get");

					HookAnimationEvent(RecordLayAcc, EffectAcc, Event.Index);
				}
			}

			break;
		}
		case GfMenuObjEvent_Open::EventType:
		{
			This->Sequence.Clear();
			This->Sequence.Call(&GfMenuObjSalvage::SeqRecordInfoOpen);
			This->bAnimation = false;

			break;
		}
		default:
		{
			GfMenuObjListener::ReceiveEvent(InEvent, InObjHandle);

			break;
		}
	}
}
