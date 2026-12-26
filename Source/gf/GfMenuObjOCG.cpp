#include "GfMenuObjOCG.h"

#include "GfMenuBattleAdapter.h"
#include "GfMenuObjUtil.h"
#include "GfMenuReferenceAdapter.h"
#include "GfMenuReferenceNumber.h"
#include "UIO_dlc240_special.h"

#include "fw/Language.h"

#include "ui/Util.h"

static constexpr uint32 COND_ID_GEAR_COUNT = 1;

void GfMenuObjOCG::Disp(bool bInEnable)
{
	ui::ObjAcc MainLayAcc(GetAttachedObj(GfMenuCallContextType_OCG));

	if (MainLayAcc.IsTerm())
	{
		return;
	}

	MainLayAcc.SetDisp(bInEnable);
}

void GfMenuObjOCG::OpenGear()
{
	ui::ObjAcc MainLayAcc(GetAttachedObj(GfMenuCallContextType_OCG));

	if (MainLayAcc.IsTerm())
	{
		return;
	}

	MainLayAcc.SetDisp(true);

	SendEvent(MainLayAcc[LAY_special], GfMenuObjEvent_Open());
}

void GfMenuObjOCG::CloseGear()
{
	ui::ObjAcc MainLayAcc(GetAttachedObj(GfMenuCallContextType_OCG));

	if (MainLayAcc.IsTerm())
	{
		return;
	}

	SendEvent(MainLayAcc[LAY_special], GfMenuObjEvent_Close());
}

void GfMenuObjOCG::OpenResult(GfMenuCallContext* InCallContext, uint32 InPlayerDamage, uint32 InPartyDamage)
{
	if (CheckCallContextStart(InCallContext))
	{
		ui::ObjAcc MainLayAcc(GetAttachedObj(GfMenuCallContextType_OCG));

		if (MainLayAcc.IsTerm())
		{
			return;
		}

		ui::ObjAcc ResultLayAcc = MainLayAcc[LAY_result];

		SendEvent(ResultLayAcc, GfMenuObjEvent_OCGOpenResult(InPlayerDamage, InPartyDamage));
		StartCallContext(InCallContext, GfMenuCallContextType_OCG, ResultLayAcc);
	}
}

void GfMenuObjOCG::CloseResult()
{
	ui::ObjAcc MainLayAcc(GetAttachedObj(GfMenuCallContextType_OCG));

	if (MainLayAcc.IsTerm())
	{
		return;
	}

	SendEvent(MainLayAcc[LAY_result], GfMenuObjEvent_Close());
}

void GfMenuObjOCG::NoticeExtend()
{
	ui::ObjAcc MainLayAcc(GetAttachedObj(GfMenuCallContextType_OCG));

	if (MainLayAcc.IsTerm())
	{
		return;
	}

	SendEvent(MainLayAcc[LAY_special], GfMenuObjEvent_OCGNoticeExtend());
}

GfMenuObjOCG::GfMenuObjOCG(ui::ObjHandle InRootHandle)
	: GfMenuObj(InRootHandle)
	, Sequence(this)
{
	PlayerDamageRef <<= GfMenuReferenceNumber::Create(MM_TAG_CALL());
	PartyDamageRef <<= GfMenuReferenceNumber::Create(MM_TAG_CALL());
}

GfMenuObjOCG::~GfMenuObjOCG()
{
}

void GfMenuObjOCG::Initialize()
{
	RootAcc.SetPriority(ui::Util::GetGroupPriority(ui::GroupType_Field) + 1);

	ui::ObjAcc MainLayAcc = RootAcc[LAY_main];

	AttachExternalCall(GfMenuCallContextType_OCG, MainLayAcc);

	ui::ObjAcc SpecialLayAcc = MainLayAcc[LAY_special];

	CreateListener<MainListener>(this, SpecialLayAcc);

	GfMenuBattleAdapter::Create(SpecialLayAcc[IMG_special_count_dummy], GfMenuBattleAdapterMode_Num_OCGGearCount);

	AddNumberEventCondition(SpecialLayAcc, SpecialLayAcc[IMG_special_count_dummy], COND_ID_GEAR_COUNT, 0);

	for (uint32 i = 0; i < 3; ++i)
	{
		if (GfMenuBattleAdapter* Adapter = GfMenuBattleAdapter::Create(SpecialLayAcc[TXT_special_info_num$(i)], GfMenuBattleAdapterMode_Num_OCGBonus))
		{
			Adapter->SetIndex(i);
		}
	}

	GfMenuBattleAdapter::Create(SpecialLayAcc[IMG_special_time], GfMenuBattleAdapterMode_Num_OCGTimeRatio);

	SpecialLayAcc[IMG_special_time].StartAnimation("time", true);

	uint32 SpecialCountImageIndex = 1;

	switch (fw::Language::GetTextLanguage())
	{
		case fw::LanguageType_ES:
			SpecialCountImageIndex = 2;
			break;
		case fw::LanguageType_IT:
			SpecialCountImageIndex = 3;
			break;
	}

	SpecialLayAcc[IMG_special_count_max].SetImageIndex(SpecialCountImageIndex);

	ui::ObjAcc ResultLayAcc = MainLayAcc[LAY_result];

	PlayerDamageRef->SetMax(btl::OCG_DAMAGE_MAX);
	PartyDamageRef->SetMax(btl::OCG_DAMAGE_MAX);

	GfMenuReferenceAdapter::Create(ResultLayAcc[TXT_result_total_num$01], PlayerDamageRef, false);
	GfMenuReferenceAdapter::Create(ResultLayAcc[TXT_result_total_num$02], PartyDamageRef, false);

	CreateListener<ResultListener>(this, ResultLayAcc);

	GfMenuObj::Initialize();
}

void GfMenuObjOCG::Update()
{
	Sequence.Update();
}

void GfMenuObjOCG::RefreshGearCount(ui::ObjAcc InSpecialLayAcc, uint32 InCount)
{
	if (GearCount != 0 and GearCount == InCount)
	{
		return;
	}

	ui::ObjAcc CountLayAcc = InSpecialLayAcc[LAY_special_count];
	ui::Name ControlObjName;

	if (InCount < 100)
	{
		ControlObjName = LAY_special_count_a;

		CountLayAcc[IMG_special_count_a$01].SetImageIndex(InCount % 10);
		CountLayAcc[IMG_special_count_a$02].SetImageIndex(InCount / 10);
		CountLayAcc[LAY_special_count_a].SetDisp(true);
		CountLayAcc[LAY_special_count_b].SetDisp(false);
		CountLayAcc[LAY_special_count_max].SetDisp(false);
	}
	else if (InCount < btl::OCG_COUNT_MAX)
	{
		ControlObjName = LAY_special_count_b;

		CountLayAcc[IMG_special_count_b$01].SetImageIndex(InCount % 10);
		CountLayAcc[IMG_special_count_b$02].SetImageIndex((InCount / 10) % 10);
		CountLayAcc[IMG_special_count_b$03].SetImageIndex(InCount / 100);
		CountLayAcc[LAY_special_count_a].SetDisp(false);
		CountLayAcc[LAY_special_count_b].SetDisp(true);
		CountLayAcc[LAY_special_count_max].SetDisp(false);
	}
	else
	{
		ControlObjName = LAY_special_count_max;

		StopControl(CountLayAcc[LAY_special_count_a]);
		StopControl(CountLayAcc[LAY_special_count_b]);

		CountLayAcc[LAY_special_count_a].SetDisp(false);
		CountLayAcc[LAY_special_count_b].SetDisp(false);
		CountLayAcc[LAY_special_count_max].SetDisp(true);
	}

	if (InCount >= 999 or (InCount / 10) > (GearCount / 10))
	{
		StartControl(CountLayAcc[ControlObjName], GfMenuControlBuilder()
			.Duration(0.2f)
			.Curve(ui::CurveType_Sin180)
			.ScaleAdd(0.5f)
			.StartDefault()
			.EndDefault());

		if (InCount < 999)
		{
			GfMenuObjUtil::PlaySe("dlc_se_btl_bl40040118");
		}
		else
		{
			GfMenuObjUtil::PlaySe("dlc_se_btl_bl40040119");
		}
	}

	GearCount = InCount;
}

bool GfMenuObjOCG::SeqStartResult()
{
	ui::ObjAcc ResultLayAcc = RootAcc[LAY_result];

	ResultLayAcc.SetDisp(true);
	ResultLayAcc[IMG_result_base].StartAnimation("start");

	ResultAnimationImgHandle = ResultLayAcc[IMG_result_base];

	mm::Recti16 ResultRect = ResultLayAcc.GetLayoutRect("dlc240_result");

	ResultLayAcc[LAY_result_total$01].SetPosition(ResultRect.Pos + mm::Vec2i16(0, 5));
	ResultLayAcc[LAY_result_total$02].SetPosition(ResultRect.Pos - mm::Vec2i16(0, 5));

	StartControl(ResultLayAcc[LAY_result_total$01], GfMenuControlBuilder()
		.Duration(80.0f / ml::FRAME_RATE)
		.Curve(ui::CurveType_Sin90)
		.Pos(ResultRect.X - 30, ResultRect.Y + 5)
		.EndDefault());
	StartControl(ResultLayAcc[LAY_result_total$02], GfMenuControlBuilder()
		.Duration(80.0f / ml::FRAME_RATE)
		.Curve(ui::CurveType_Sin90)
		.Pos(ResultRect.X + 30, ResultRect.Y - 5)
		.EndDefault());

	ResultLayAcc[TXT_result_total_index$01].SetDisp(true);
	ResultLayAcc[TXT_result_total_index$02].SetDisp(true);

	StartControl(ResultLayAcc[TXT_result_total_index$01], GfMenuControlBuilder()
		.Motion("cmn_fade_motion_lr", "fade_in_r_early")
		.StartDefault()
		.EndDefault());
	StartControl(ResultLayAcc[TXT_result_total_index$02], GfMenuControlBuilder()
		.Motion("cmn_fade_motion_lr", "fade_in_l_early")
		.StartDefault()
		.EndDefault());
	StartControl(ResultLayAcc[TXT_result_total_num$01], GfMenuControlBuilder()
		.Motion("sample", "fadein")
		.StartDefault()
		.EndDefault());

	ResultControlHandle = StartControl(ResultLayAcc[TXT_result_total_num$02], GfMenuControlBuilder()
		.Motion("sample", "fadein")
		.StartDefault()
		.EndDefault());

	ResultLayAcc[TXT_result_total_num$01].SetAlpha(0.0f);
	ResultLayAcc[TXT_result_total_num$02].SetAlpha(0.0f);

	Sequence.Call(&GfMenuObjOCG::SeqControlWait);
	Sequence.Call(&GfMenuObjOCG::SeqAnimationWait);
	Sequence.Call(&GfMenuObjOCG::SeqCloseResult);

	GfMenuObjUtil::PlayJingle(GfMenuBgmId_JingleChainAttackResult);

	return true;
}

bool GfMenuObjOCG::SeqCloseResult()
{
	ui::ObjAcc ResultLayAcc = RootAcc[LAY_result];

	ResultLayAcc[IMG_result_base].StartAnimation("end");

	StartControl(ResultLayAcc[LAY_result_total$01], GfMenuControlBuilder()
		.Motion("cmn_fade_motion_lr", "fade_out_r_early")
		.StartDefault()
		.EndDefault()
		.EndHide());

	ResultControlHandle = StartControl(ResultLayAcc[LAY_result_total$02], GfMenuControlBuilder()
		.Motion("cmn_fade_motion_lr", "fade_out_l_early")
		.StartDefault()
		.EndDefault()
		.EndHide());

	Sequence.Call(&GfMenuObjOCG::SeqControlWait);
	Sequence.Call(&GfMenuObjOCG::SeqAnimationWait);
	Sequence.Call(&GfMenuObjOCG::SeqEndResult);

	return true;
}

bool GfMenuObjOCG::SeqEndResult()
{
	ui::ObjAcc ResultLayAcc = RootAcc[LAY_result];

	SendEvent(ResultLayAcc, GfMenuObjEvent_OCGEndResult());

	return true;
}

bool GfMenuObjOCG::SeqControlWait()
{
	if (ResultControlHandle)
	{
		if (IsControlBusy(ResultControlHandle))
		{
			return false;
		}

		ResultControlHandle = ui::ControlHandle();
	}

	return true;
}

bool GfMenuObjOCG::SeqAnimationWait()
{
	if (ResultAnimationImgHandle)
	{
		ui::ObjAcc ResultImgAcc(ResultAnimationImgHandle);

		if (ResultImgAcc.IsPlayingAnimation())
		{
			return false;
		}

		ResultAnimationImgHandle = ui::ObjHandle();
	}

	return true;
}

void GfMenuObjOCG::MainListener::ReceiveEvent(const ui::ObjEvent& InEvent, ui::ObjHandle InObjHandle)
{
	ui::ObjAcc SpecialLayAcc(InObjHandle);

	switch (InEvent.Type)
	{
		case ui::ObjEvent_Initialize::EventType:
		{
			SpecialLayAcc.SetDisp(false);
			SpecialLayAcc.SetSuspend(true);

			break;
		}
		case ui::ObjEvent_ControlEnd::EventType:
		{
			const ui::ObjEvent_ControlEnd& Event = InEvent.As<ui::ObjEvent_ControlEnd>();

			if (Event.Param == 2)
			{
				SpecialLayAcc.SetDisp(false);
				SpecialLayAcc.SetSuspend(true);
			}

			break;
		}
		case ui::ObjEvent_Condition::EventType:
		{
			const ui::ObjEvent_Condition& Event = InEvent.As<ui::ObjEvent_Condition>();

			if (Event.Id == COND_ID_GEAR_COUNT)
			{
				This->RefreshGearCount(SpecialLayAcc, Event.Value);
			}

			break;
		}
		case GfMenuObjEvent_Open::EventType:
		{
			SpecialLayAcc.SetDisp(true);
			SpecialLayAcc.SetSuspend(false);
			SpecialLayAcc[IMG_special_start_eff].StartAnimation("start");
			SpecialLayAcc[IMG_special_start_eff].SetDisp(true);
			SpecialLayAcc[IMG_special_base].StartAnimation("loop");

			SetCommonFadeIn(SpecialLayAcc[LAY_special_main], GfMenuCommonFadeType_Alpha, 1, SpecialLayAcc);

			This->RefreshGearCount(SpecialLayAcc, 0);

			if (This->SeHandle)
			{
				GfMenuObjUtil::StopSe(This->SeHandle, 0.0f);
			}

			This->SeHandle = GfMenuObjUtil::PlaySe("dlc_se_btl_bl40040117");

			break;
		}
		case GfMenuObjEvent_Close::EventType:
		{
			SpecialLayAcc[IMG_special_start_eff].StopAnimation();
			SpecialLayAcc[IMG_special_start_eff].SetDisp(false);

			SetCommonFadeOut(SpecialLayAcc[LAY_special_main], GfMenuCommonFadeType_Alpha, 2, SpecialLayAcc);

			if (This->SeHandle)
			{
				GfMenuObjUtil::StopSe(This->SeHandle, 0.0f);

				This->SeHandle = fw::SoundHandle();
			}

			break;
		}
		case GfMenuObjEvent_OCGNoticeExtend::EventType:
		{
			SpecialLayAcc[IMG_special_time].SetColorAdd(mm::Col3::White);

			StartControl(SpecialLayAcc[IMG_special_time], GfMenuControlBuilder()
				.Duration(0.5f)
				.Curve(ui::CurveType_Sin90)
				.ColorAdd(mm::Col3::Black));

			GfMenuObjUtil::PlaySe(GfMenuSeId_BladeArtsExec);

			SpecialLayAcc[IMG_special_start_eff].StartAnimation("start");
			SpecialLayAcc[IMG_special_start_eff].SetDisp(true);

			break;
		}
		default:
		{
			GfMenuObjListener::ReceiveEvent(InEvent, InObjHandle);

			break;
		}
	}
}

void GfMenuObjOCG::ResultListener::ReceiveEvent(const ui::ObjEvent& InEvent, ui::ObjHandle InObjHandle)
{
	ui::ObjAcc ResultLayAcc(InObjHandle);

	switch (InEvent.Type)
	{
		case ui::ObjEvent_Initialize::EventType:
		{
			ResultLayAcc.SetDisp(false);
			ResultLayAcc.SetSuspend(true);

			break;
		}
		case GfMenuObjEvent_OCGOpenResult::EventType:
		{
			const GfMenuObjEvent_OCGOpenResult& Event = InEvent.As<GfMenuObjEvent_OCGOpenResult>();

			This->PlayerDamageRef->SetValue(Event.PlayerDamage);
			This->PartyDamageRef->SetValue(Event.PartyDamage);
			This->ResultControlHandle = ui::ControlHandle();

			This->Sequence.Clear();
			This->Sequence.Wait(1);
			This->Sequence.Call(&GfMenuObjOCG::SeqStartResult);

			ResultLayAcc.SetSuspend(false);

			break;
		}
		case GfMenuObjEvent_OCGEndResult::EventType:
		{
			TermCallContext(ResultLayAcc);

			break;
		}
		default:
		{
			GfMenuObjListener::ReceiveEvent(InEvent, InObjHandle);

			break;
		}
	}
}
