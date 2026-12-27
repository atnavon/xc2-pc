#include "GfMenuObjChainAttack.h"

#include "GfMenuBattleAdapter.h"
#include "GfMenuGameObjAdapter.h"
#include "GfMenuManager.h"
#include "GfMenuObjArtsPalette.h"
#include "GfMenuObjBladeChange.h"
#include "GfMenuObjUtil.h"
#include "GfObjPropertyEnemy.h"
#include "GfObjUtil.h"
#include "UIO_mnu065_chain_attack.h"

#include "ui/EventCondition.h"
#include "ui/ObjAcc.h"
#include "ui/ObjImage.h"
#include "ui/ObjPluginFit.h"

static constexpr uint32 COND_ID_ELEMENT_BURST = 0;
static constexpr uint32 COND_ID_ELEMENT_TARGET = 1;
static constexpr uint32 COND_ID_ELEMENT_HP = 2;
static constexpr uint32 COND_ID_DAMAGE = 3;
static constexpr uint32 COND_ID_OVERKILL_DAMAGE = 4;
static constexpr uint32 COND_ID_GAUGE = 5;

void GfMenuObjChainAttack::OpenStart(GfMenuCallContext* InCallContext)
{
	if (CheckCallContextStart(InCallContext))
	{
		ui::ObjAcc MainLayAcc(GetAttachedObj(GfMenuCallContextType_ChainAttack));

		if (MainLayAcc.IsTerm())
		{
			return;
		}

		ui::ObjAcc StartLayAcc = MainLayAcc[LAY_start];

		SendEvent(StartLayAcc, GfMenuObjEvent_Open());
		StartCallContext(InCallContext, GfMenuCallContextType_ChainAttack, StartLayAcc);
	}
}

void GfMenuObjChainAttack::OpenStatus(GfMenuCallContext* InCallContext)
{
	ui::ObjAcc MainLayAcc(GetAttachedObj(GfMenuCallContextType_ChainAttack));

	if (MainLayAcc.IsTerm())
	{
		return;
	}

	SendEvent(MainLayAcc[LAY_status], GfMenuObjEvent_Open());

	GfMenuObjArtsPalette::StartChainAttack();
	GfMenuObjBladeChange::StartChainAttack(InCallContext);
}

void GfMenuObjChainAttack::OpenOverkill(GfMenuCallContext* InCallContext)
{
	if (CheckCallContextStart(InCallContext))
	{
		ui::ObjAcc MainLayAcc(GetAttachedObj(GfMenuCallContextType_ChainAttack));

		if (MainLayAcc.IsTerm())
		{
			return;
		}

		ui::ObjAcc OverkillLayAcc = MainLayAcc[LAY_ovk_start];

		SendEvent(OverkillLayAcc, GfMenuObjEvent_Open());
		StartCallContext(InCallContext, GfMenuCallContextType_ChainAttack, OverkillLayAcc);
	}
}

void GfMenuObjChainAttack::OpenResult(bool bInDead, float InDuration)
{
	ui::ObjAcc MainLayAcc(GetAttachedObj(GfMenuCallContextType_ChainAttack));

	if (MainLayAcc.IsTerm())
	{
		return;
	}

	SendEvent(MainLayAcc[LAY_result], GfMenuObjChainAttack_OpenResult(bInDead, InDuration));
}

void GfMenuObjChainAttack::OpenFullBurst(GfMenuCallContext* InCallContext)
{
	if (CheckCallContextStart(InCallContext))
	{
		ui::ObjAcc MainLayAcc(GetAttachedObj(GfMenuCallContextType_ChainAttack));

		if (MainLayAcc.IsTerm())
		{
			return;
		}

		ui::ObjAcc FullBurstLayAcc = MainLayAcc[LAY_full_burst];

		SendEvent(FullBurstLayAcc, GfMenuObjEvent_Open());
		StartCallContext(InCallContext, GfMenuCallContextType_ChainAttack, FullBurstLayAcc);
	}
}

void GfMenuObjChainAttack::OpenRoundExtend()
{
	ui::ObjAcc MainLayAcc(GetAttachedObj(GfMenuCallContextType_ChainAttack));

	if (MainLayAcc.IsTerm())
	{
		return;
	}

	SendEvent(MainLayAcc[LAY_extend], GfMenuObjEvent_Open());
}

void GfMenuObjChainAttack::CloseStatus()
{
	ui::ObjAcc MainLayAcc(GetAttachedObj(GfMenuCallContextType_ChainAttack));

	if (MainLayAcc.IsTerm())
	{
		return;
	}

	SendEvent(MainLayAcc[LAY_status], GfMenuObjEvent_Close());

	GfMenuObjArtsPalette::ExitChainAttack();
	GfMenuObjBladeChange::ExitChainAttack();
}

void GfMenuObjChainAttack::CloseResult()
{
	ui::ObjAcc MainLayAcc(GetAttachedObj(GfMenuCallContextType_ChainAttack));

	if (MainLayAcc.IsTerm())
	{
		return;
	}

	SendEvent(MainLayAcc[LAY_result], GfMenuObjEvent_Close());
}

void GfMenuObjChainAttack::CloseRoundExtend()
{
	ui::ObjAcc MainLayAcc(GetAttachedObj(GfMenuCallContextType_ChainAttack));

	if (MainLayAcc.IsTerm())
	{
		return;
	}

	SendEvent(MainLayAcc[LAY_extend], GfMenuObjEvent_Close());
}

void GfMenuObjChainAttack::ChangeCharacter()
{
	GfMenuObjUtil::PlaySe(GfMenuSeId_ChainAttackChangeCharacter);
}

GfMenuObjChainAttack::GfMenuObjChainAttack(ui::ObjHandle InRootHandle)
	: GfMenuObj(InRootHandle)
{
}

GfMenuObjChainAttack::~GfMenuObjChainAttack()
{
}

void GfMenuObjChainAttack::Initialize()
{
	ui::ObjAcc MainLayAcc = RootAcc[LAY_main];

	AttachExternalCall(GfMenuCallContextType_ChainAttack, MainLayAcc);
	CreateListener<StartListener>(this, MainLayAcc[LAY_start]);

	ui::ObjAcc StatusLayAcc = MainLayAcc[LAY_status];

	CreateListener<StatusListener>(this, StatusLayAcc);

	GfMenuBattleAdapter::Create(StatusLayAcc[TXT_status_damage_num], GfMenuBattleAdapterMode_Num_ChainAttackDamageRate);
	GfMenuBattleAdapter::Create(StatusLayAcc[TXT_status_damage_num_b], GfMenuBattleAdapterMode_Num_ChainAttackDamageRate);

	AddNumberEventCondition(StatusLayAcc, StatusLayAcc[TXT_status_damage_num], COND_ID_DAMAGE, 0);

	if (GfMenuBattleAdapter* Adapter = GfMenuBattleAdapter::Create(StatusLayAcc[TXT_status_ovk_num], GfMenuBattleAdapterMode_Num_ChainAttackOverkillBonus))
	{
		Adapter->SetNumberInterpolateMode(0.2f);
	}

	AddNumberEventCondition(StatusLayAcc, StatusLayAcc[TXT_status_ovk_num], COND_ID_OVERKILL_DAMAGE, 0);

	for (uint32 i = 0; i < 8; ++i)
	{
		if (GfMenuGameObjAdapter* Adapter = GfMenuGameObjAdapter::CreateFromTargetEnemy(StatusLayAcc[IMG_status_elem_icon$(i)], GfMenuGameObjAdapterMode_Img_EnemyResAttrHp, true))
		{
			Adapter->SetIndex(i);
			Adapter->SetLinkDispObjHandle(StatusLayAcc[IMG_status_elem_base_dummy$(i)]);
		}

		AddNumberEventCondition(StatusLayAcc, StatusLayAcc[IMG_status_elem_icon$(i)], COND_ID_ELEMENT_HP, i);

		if (GfMenuGameObjAdapter* Adapter = GfMenuGameObjAdapter::CreateFromTargetEnemy(StatusLayAcc[IMG_status_elem_icon_eff$(i)], GfMenuGameObjAdapterMode_Img_EnemyResAttrHp, true))
		{
			Adapter->SetIndex(i);
		}

		if (GfMenuGameObjAdapter* Adapter = GfMenuGameObjAdapter::CreateFromTargetEnemy(StatusLayAcc[LAY_status_elem_target$(i)], GfMenuGameObjAdapterMode_Disp_EnemyResAttrTarget, true))
		{
			Adapter->SetIndex(i);
		}

		AddDispEventCondition(StatusLayAcc, StatusLayAcc[LAY_status_elem_target$(i)], COND_ID_ELEMENT_TARGET, i);

		if (GfMenuGameObjAdapter* Adapter = GfMenuGameObjAdapter::CreateFromTargetEnemy(StatusLayAcc[TXT_status_elem_burst$(i)], GfMenuGameObjAdapterMode_Disp_EnemyResAttrBurst, true))
		{
			Adapter->SetIndex(i);
		}

		AddDispEventCondition(StatusLayAcc, StatusLayAcc[TXT_status_elem_burst$(i)], COND_ID_ELEMENT_BURST, i);
	}

	GfMenuObjUtil::CreateFitPlugin(StatusLayAcc[IMG_status_elem_base], StatusLayAcc[LAY_status_elem_base], ui::ObjFitFlag_KeepHeight, mm::Vec2i16(20, 0));

	ui::ObjAcc StatusGaugeBarImgAcc = StatusLayAcc[IMG_status_gauge_bar];

	if (GfMenuBattleAdapter* Adapter = GfMenuBattleAdapter::Create(StatusGaugeBarImgAcc, GfMenuBattleAdapterMode_Num_PartyGaugeAll))
	{
		Adapter->SetNumberInterpolateMode(0.2f);
	}

	StatusGaugeBarImgAcc.SetGaugeMode(ui::ImageGaugeMode_Right);

	AddNumberEventCondition(StatusLayAcc, StatusGaugeBarImgAcc, COND_ID_GAUGE, 0, 1.0f);

	ui::ObjAcc ResultLayAcc = MainLayAcc[LAY_result];

	CreateListener<ResultListener>(this, ResultLayAcc);

	GfMenuBattleAdapter::Create(ResultLayAcc[TXT_result_total_damage_num], GfMenuBattleAdapterMode_Num_ChainAttackTotalDamage);
	GfMenuBattleAdapter::Create(ResultLayAcc[TXT_result_burst_num], GfMenuBattleAdapterMode_Num_ChainAttackBurstCount);

	CreateListener<FullBurstListener>(this, MainLayAcc[LAY_full_burst]);
	CreateListener<ExtendListener>(this, MainLayAcc[LAY_extend]);
	CreateListener<OverkillListener>(this, MainLayAcc[LAY_ovk_start]);

	StatusLayAcc[LAY_status_gauge].SetScaleAnchor(ui::ObjScaleAnchor_LeftTop);
	StatusLayAcc[LAY_status_damage].SetScaleAnchor(ui::ObjScaleAnchor_Left);
	StatusLayAcc[LAY_status_ovk].SetScaleAnchor(ui::ObjScaleAnchor_Left);
	StatusLayAcc[LAY_status_elem].SetScaleAnchor(ui::ObjScaleAnchor_Top);
	StatusLayAcc[IMG_status_elem_base].SetScaleAnchor(ui::ObjScaleAnchor_Top);
	MainLayAcc[LAY_extend].SetScaleAnchor(ui::ObjScaleAnchor_Left);

	GfMenuObj::Initialize();
}

void GfMenuObjChainAttack::StartListener::ReceiveEvent(const ui::ObjEvent& InEvent, ui::ObjHandle InObjHandle)
{
	ui::ObjAcc StartLayAcc(InObjHandle);

	switch (InEvent.Type)
	{
		case ui::ObjEvent_Initialize::EventType:
		{
			StartLayAcc.SetDisp(false);

			break;
		}
		case ui::ObjEvent_ControlEnd::EventType:
		{
			const ui::ObjEvent_ControlEnd& Event = InEvent.As<ui::ObjEvent_ControlEnd>();

			if (Event.Param == 1)
			{
				TermCallContext(StartLayAcc);
			}

			break;
		}
		case ui::ObjEvent_AnimationEnd::EventType:
		{
			StartControl(StartLayAcc, GfMenuControlBuilder()
				.Motion("cmn_fade_motion_lr", "fade_out_l")
				.StartDefault()
				.EndDefault()
				.EndHide()
				.EventParam(1));

			break;
		}
		case GfMenuObjEvent_Open::EventType:
		{
			ui::ObjAcc StartBaseImgAcc = StartLayAcc[IMG_start_base];

			StartBaseImgAcc.StartAnimationID(1);

			HookAnimationEvent(StartLayAcc, StartBaseImgAcc, 0);
			StartControl(StartLayAcc[TXT_start_caption], GfMenuControlBuilder()
				.Motion("cmn_fade_motion_lr", "fade_in_r")
				.StartDefault()
				.EndDefault());

			GfMenuObjUtil::PlaySe(GfMenuSeId_ChainAttackStart);

			StartLayAcc.SetDisp(true);

			break;
		}
		default:
		{
			GfMenuObjListener::ReceiveEvent(InEvent, InObjHandle);

			break;
		}
	}
}

void GfMenuObjChainAttack::StatusListener::ReceiveEvent(const ui::ObjEvent& InEvent, ui::ObjHandle InObjHandle)
{
	ui::ObjAcc StatusLayAcc(InObjHandle);

	switch (InEvent.Type)
	{
		case ui::ObjEvent_Initialize::EventType:
		{
			StatusLayAcc.SetDisp(false);

			bOpen = false;
			bOverkill = false;

			break;
		}
		case ui::ObjEvent_ControlEnd::EventType:
		{
			const ui::ObjEvent_ControlEnd& Event = InEvent.As<ui::ObjEvent_ControlEnd>();

			if (Event.Param == 1)
			{
				bOpen = true;

				TermCallContext(StatusLayAcc);
			}
			else if (Event.Param == 2)
			{
				StopControl(StatusLayAcc[LAY_status_ovk_text]);
			}

			break;
		}
		case ui::ObjEvent_Condition::EventType:
		{
			const ui::ObjEvent_Condition& Event = InEvent.As<ui::ObjEvent_Condition>();

			if (Event.Id == COND_ID_ELEMENT_BURST)
			{
				if (Event.Result == ui::EventConditionResult_DispOn)
				{
					StartControl(StatusLayAcc[TXT_status_elem_burst$(Event.Index)], GfMenuControlBuilder()
						.Motion("cmn_fade_emotion", "fade_in")
						.StartDefault());
				}
				else
				{
					StatusLayAcc[TXT_status_elem_burst$(Event.Index)].SetDisp(false);
				}
			}
			else if (Event.Id == COND_ID_ELEMENT_TARGET)
			{
				StopControl(StatusLayAcc[IMG_status_elem_icon_eff$(Event.Index)]);

				if (Event.Result == ui::EventConditionResult_DispOn)
				{
					StartControl(StatusLayAcc[IMG_status_elem_icon_eff$(Event.Index)], GfMenuControlBuilder()
						.Duration(1.0f)
						.Curve(ui::CurveType_Sin90)
						.FadeOut()
						.ScaleAdd(0.3f)
						.Loop()
						.EndDefault());
				}
				else
				{
					StatusLayAcc[IMG_status_elem_icon_eff$(Event.Index)].SetDisp(false);
				}
			}
			else if (Event.Id == COND_ID_ELEMENT_HP)
			{
				if (bOpen and Event.Result == ui::EventConditionResult_NumberChanged)
				{
					if (GfObjPropertyEnemy* ObjPropertyEnemy = GfObjUtil::GetPropertyEnemy(GfMenuManager::GetTargetObjHandle()))
					{
						if (Event.Index < ObjPropertyEnemy->ChainAttackResistantAttributes.GetSize())
						{
							if (GfAttribute Attribute = ObjPropertyEnemy->ChainAttackResistantAttributes[Event.Index])
							{
								uint32 Hp = 4 * Attribute - 1 - Event.Value;
								uint32 Damage = This->ResistantAttributeHp[Attribute] - Hp;

								if (Damage >= 1)
								{
									if (Damage == 1)
									{
										StatusLayAcc[IMG_status_elem_eff$(Event.Index)].StartAnimation("damage_a");
									}
									else
									{
										StatusLayAcc[IMG_status_elem_eff$(Event.Index)].StartAnimation("damage_b");
									}

									StartControl(StatusLayAcc[LAY_status_elem$(Event.Index)], GfMenuControlBuilder()
										.Motion("cmn_damage", "fadein")
										.StartDefault()
										.EndDefault());

									This->ResistantAttributeHp[Attribute] = Hp;
								}
							}
						}
					}
				}
			}
			else if (Event.Id == COND_ID_DAMAGE)
			{
				StartControl(StatusLayAcc[TXT_status_damage_num], GfMenuControlBuilder()
					.Motion("cmn_fade_motion_lr", "fade_in_l")
					.StartDefault()
					.EndDefault());
				StartControl(StatusLayAcc[LAY_status_damage_num_eff], GfMenuControlBuilder()
					.Motion("cmn_levelup_text_fadein_blur", "fade_in")
					.StartDefault()
					.EndDefault());
			}
			else if (Event.Id == COND_ID_OVERKILL_DAMAGE)
			{
				if (not bOverkill and Event.Value >= 1 and This->OverkillIndex == 0)
				{
					StatusLayAcc[LAY_status_ovk].SetDisp(true);
					StatusLayAcc[LAY_status_ovk_text].SetColorAdd("black");

					StartControl(StatusLayAcc[LAY_status_ovk_text], GfMenuControlBuilder()
						.Duration(0.5f)
						.Curve(ui::CurveType_Sin180)
						.Brightness(1.0f)
						.Loop()
						.StartDefault());

					bOverkill = true;
				}

				static constexpr int32 OverkillThresholds[] =
				{
					400, 500, 600, 700, 800, 900,
				};

				if (This->OverkillIndex < mm::CountOf(OverkillThresholds) and Event.Value >= OverkillThresholds[This->OverkillIndex])
				{
					This->OverkillIndex++;

					StatusLayAcc[IMG_status_ovk_eff].StartAnimation("start");
				}
			}
			else if (Event.Id == COND_ID_GAUGE)
			{
				if (Event.Result == ui::EventConditionResult_NumberEqual)
				{
					StartControl(StatusLayAcc[IMG_status_gauge_bar], GfMenuControlBuilder()
						.Duration(1.0f)
						.Curve(ui::CurveType_Sin180)
						.Brightness(1.0f)
						.Loop()
						.EndDefault());

					GfMenuObjUtil::PlaySe(GfMenuSeId_PartyGaugeFull);
				}
				else
				{
					StopControl(StatusLayAcc[IMG_status_gauge_bar]);
				}
			}

			break;
		}
		case GfMenuObjEvent_Open::EventType:
		{
			StartControl(StatusLayAcc, GfMenuControlBuilder()
				.Duration(GfMenuObjUtil::GetMenuParams()->ChainAttackStartTime)
				.Motion("cmn_fade_motion_lr", "fade_in_l")
				.EventParam(1));

			if (GfObjPropertyEnemy* ObjPropertyEnemy = GfObjUtil::GetPropertyEnemy(GfMenuManager::GetTargetObjHandle()))
			{
				uint32 ResistantAttributeCount = ObjPropertyEnemy->ChainAttackResistantAttributes.GetSize();
				mm::Recti16 CenterRect = StatusLayAcc.GetLayoutRect("elem2_center");
				mm::Recti16 RangeRect = StatusLayAcc.GetLayoutRect("elem2_center_range");

				GfMenuObjUtil::PlaceObjectsHorz(StatusLayAcc, LAY_status_elem$, ResistantAttributeCount, mm::Recti16::GetCenter(CenterRect), RangeRect.Pos.X - CenterRect.Pos.X);
				GfMenuObjUtil::PlaceObjectsHorz(StatusLayAcc, IMG_status_elem_base_dummy$, ResistantAttributeCount, mm::Recti16::GetCenter(CenterRect), RangeRect.Pos.X - CenterRect.Pos.X);

				StatusLayAcc[IMG_status_elem_base].SetDisp(ResistantAttributeCount != 0);

				for (uint32 i = 0; i < GfAttribute_COUNT; ++i)
				{
					This->ResistantAttributeHp[i] = ObjPropertyEnemy->AttributeInfos[i].Hp;
				}
			}

			This->OverkillIndex = 0;

			bOverkill = false;

			StatusLayAcc[LAY_status_ovk].SetDisp(false);

			break;
		}
		case GfMenuObjEvent_Close::EventType:
		{
			StopControl(StatusLayAcc[IMG_status_gauge_bar]);
			StartControl(StatusLayAcc, GfMenuControlBuilder()
				.Motion("cmn_fade_motion_lr", "fade_out_l")
				.EndDefault()
				.EndHide()
				.EventParam(2));

			bOpen = false;

			break;
		}
		default:
		{
			GfMenuObjListener::ReceiveEvent(InEvent, InObjHandle);

			break;
		}
	}
}

void GfMenuObjChainAttack::ResultListener::ReceiveEvent(const ui::ObjEvent& InEvent, ui::ObjHandle InObjHandle)
{
	ui::ObjAcc ResultLayAcc(InObjHandle);

	switch (InEvent.Type)
	{
		case ui::ObjEvent_Initialize::EventType:
		{
			ResultLayAcc.SetDisp(false);

			bOpen = false;

			break;
		}
		case ui::ObjEvent_Timer::EventType:
		{
			CloseResult();

			break;
		}
		case ui::ObjEvent_AnimationEnd::EventType:
		{
			RegisterTimer(ResultLayAcc, 0, Duration, false);

			break;
		}
		case GfMenuObjChainAttack_OpenResult::EventType:
		{
			if (bOpen)
			{
				break;
			}

			const GfMenuObjChainAttack_OpenResult& Event = InEvent.As<GfMenuObjChainAttack_OpenResult>();

			ResultLayAcc[IMG_result_info_bg].StartAnimationID(1);

			HookAnimationEvent(ResultLayAcc, ResultLayAcc[IMG_result_info_bg], 0);

			StartControl(ResultLayAcc[LAY_result_info], GfMenuControlBuilder()
				.Motion("cmn_fade_motion_lr", "fade_in_r")
				.StartDefault()
				.EndDefault());

			ResultLayAcc.SetDisp(true);

			Duration = Event.Duration;

			GfMenuObjUtil::PlayJingle(GfMenuBgmId_JingleChainAttackResult);

			bOpen = true;

			break;
		}
		case GfMenuObjEvent_Close::EventType:
		{
			if (not bOpen)
			{
				break;
			}

			StartControl(ResultLayAcc, GfMenuControlBuilder()
				.Duration(0.25f)
				.FadeOut()
				.EndDefault()
				.EndHide());

			ReleaseTimer(ResultLayAcc);

			bOpen = false;

			break;
		}
		default:
		{
			GfMenuObjListener::ReceiveEvent(InEvent, InObjHandle);

			break;
		}
	}
}

void GfMenuObjChainAttack::FullBurstListener::ReceiveEvent(const ui::ObjEvent& InEvent, ui::ObjHandle InObjHandle)
{
	ui::ObjAcc FullBurstLayAcc(InObjHandle);

	switch (InEvent.Type)
	{
		case ui::ObjEvent_Initialize::EventType:
		{
			FullBurstLayAcc.SetDisp(false);

			break;
		}
		case ui::ObjEvent_ControlEnd::EventType:
		{
			const ui::ObjEvent_ControlEnd& Event = InEvent.As<ui::ObjEvent_ControlEnd>();

			if (Event.Param == 1)
			{
				FullBurstLayAcc.SetDisp(false);
			}

			break;
		}
		case ui::ObjEvent_AnimationEnd::EventType:
		{
			TermCallContext(FullBurstLayAcc);

			StartControl(FullBurstLayAcc[IMG_full_burst_bg], GfMenuControlBuilder()
				.Duration(0.2f)
				.FadeOut()
				.EndDefault()
				.EndHide()
				.EventObj(FullBurstLayAcc)
				.EventParam(1));

			break;
		}
		case GfMenuObjEvent_Open::EventType:
		{
			FullBurstLayAcc[IMG_full_burst_base].StartAnimation("fadein");

			HookAnimationEvent(FullBurstLayAcc, FullBurstLayAcc[IMG_full_burst_base], 0);

			StartControl(FullBurstLayAcc[TXT_full_burst], GfMenuControlBuilder()
				.Motion("mnu065_fb_base", "fadein")
				.StartDefault()
				.EndDefault()
				.EndHide());
			StartControl(FullBurstLayAcc[TXT_full_burst_eff], GfMenuControlBuilder()
				.Motion("mnu065_fb_base_hilight", "fadein")
				.StartDefault()
				.EndDefault()
				.EndHide());

			FullBurstLayAcc[IMG_full_burst_bg].SetAlpha(0.0f);

			StartControl(FullBurstLayAcc[IMG_full_burst_bg], GfMenuControlBuilder()
				.Duration(GetControlMotionDuration("mnu065_fb_base", "fadein") * 0.5f)
				.FadeIn());

			FullBurstLayAcc.SetDisp(true);

			break;
		}
		default:
		{
			GfMenuObjListener::ReceiveEvent(InEvent, InObjHandle);

			break;
		}
	}
}

void GfMenuObjChainAttack::ExtendListener::ReceiveEvent(const ui::ObjEvent& InEvent, ui::ObjHandle InObjHandle)
{
	ui::ObjAcc ExtendLayAcc(InObjHandle);

	switch (InEvent.Type)
	{
		case ui::ObjEvent_Initialize::EventType:
		{
			ExtendLayAcc.SetDisp(false);

			bOpen = false;

			break;
		}
		case GfMenuObjEvent_Open::EventType:
		{
			if (bOpen)
			{
				break;
			}

			ExtendLayAcc.SetDisp(true);

			StartControl(ExtendLayAcc, GfMenuControlBuilder()
				.Motion("cmn_fade_motion_lr", "fade_in_l_early")
				.StartDefault()
				.EndDefault());

			bOpen = true;

			break;
		}
		case GfMenuObjEvent_Close::EventType:
		{
			if (not bOpen)
			{
				break;
			}

			StartControl(ExtendLayAcc, GfMenuControlBuilder()
				.Motion("cmn_fade_motion_lr", "fade_out_r_early")
				.StartDefault()
				.EndDefault()
				.EndHide());

			bOpen = false;

			break;
		}
		default:
		{
			GfMenuObjListener::ReceiveEvent(InEvent, InObjHandle);

			break;
		}
	}
}

void GfMenuObjChainAttack::OverkillListener::ReceiveEvent(const ui::ObjEvent& InEvent, ui::ObjHandle InObjHandle)
{
	ui::ObjAcc OverkillLayAcc(InObjHandle);

	switch (InEvent.Type)
	{
		case ui::ObjEvent_Initialize::EventType:
		{
			OverkillLayAcc.SetDisp(false);

			bOpen = false;

			break;
		}
		case ui::ObjEvent_ControlEnd::EventType:
		{
			const ui::ObjEvent_ControlEnd& Event = InEvent.As<ui::ObjEvent_ControlEnd>();

			if (Event.Param == 2)
			{
				TermCallContext(OverkillLayAcc);
			}

			break;
		}
		case ui::ObjEvent_AnimationEnd::EventType:
		{
			SendEvent(OverkillLayAcc, GfMenuObjEvent_Close());

			break;
		}
		case GfMenuObjEvent_Open::EventType:
		{
			if (bOpen)
			{
				break;
			}

			OverkillLayAcc.SetDisp(true);
			OverkillLayAcc[IMG_ovk_start_base].StartAnimation("start");

			HookAnimationEvent(OverkillLayAcc, OverkillLayAcc[IMG_ovk_start_base], 0);

			StartControl(OverkillLayAcc[TXT_ovk_start], GfMenuControlBuilder()
				.Motion("cmn_fade_motion_lr", "fade_in_l")
				.StartDefault()
				.EndDefault()
				.EventParam(1));

			bOpen = true;

			break;
		}
		case GfMenuObjEvent_Close::EventType:
		{
			if (not bOpen)
			{
				TermCallContext(OverkillLayAcc);

				break;
			}

			StartControl(OverkillLayAcc, GfMenuControlBuilder()
				.Motion("cmn_fade_motion_lr", "fade_out_l")
				.StartDefault()
				.EndDefault()
				.EndHide()
				.EventParam(2));

			bOpen = false;

			break;
		}
		default:
		{
			GfMenuObjListener::ReceiveEvent(InEvent, InObjHandle);

			break;
		}
	}
}
