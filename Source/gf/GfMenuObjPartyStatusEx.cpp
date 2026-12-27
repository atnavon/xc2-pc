#include "GfMenuObjPartyStatusEx.h"

#include "GfGameParty.h"
#include "GfMenuBattleAdapter.h"
#include "GfMenuCharDataAdapter.h"
#include "GfMenuGameObjAdapter.h"
#include "GfMenuObjUtil.h"
#include "GfMenuRewriteNumber.h"
#include "GfObjAcc.h"
#include "UIO_mnu034_partystatus2.h"

#include "ui/EventCondition.h"
#include "ui/ObjAcc.h"
#include "ui/ObjImage.h"

static constexpr uint32 COND_ID_HP = 0;

void GfMenuObjPartyStatusEx::Disp(bool bInEnable)
{
	ui::ObjAcc MainLayAcc(GetAttachedObj(GfMenuCallContextType_PartyStatusEx));

	if (MainLayAcc.IsTerm())
	{
		return;
	}

	MainLayAcc.SetDisp(bInEnable);
}

void GfMenuObjPartyStatusEx::Open()
{
	ui::ObjAcc MainLayAcc(GetAttachedObj(GfMenuCallContextType_PartyStatusEx));

	if (MainLayAcc.IsTerm())
	{
		return;
	}

	SendEvent(MainLayAcc, GfMenuObjEvent_Open());
}

void GfMenuObjPartyStatusEx::Close()
{
	ui::ObjAcc MainLayAcc(GetAttachedObj(GfMenuCallContextType_PartyStatusEx));

	if (MainLayAcc.IsTerm())
	{
		return;
	}

	SendEvent(MainLayAcc, GfMenuObjEvent_Close());
}

void GfMenuObjPartyStatusEx::Levelup(uint32 InPartyIndex)
{
	ui::ObjAcc MainLayAcc(GetAttachedObj(GfMenuCallContextType_PartyStatusEx));

	if (MainLayAcc.IsTerm())
	{
		return;
	}

	SendEvent(MainLayAcc, GfMenuObjEvent_PartyStatusExLevelup(InPartyIndex));
}

void GfMenuObjPartyStatusEx::ClearDying(uint32 InPartyIndex)
{
	ui::ObjAcc MainLayAcc(GetAttachedObj(GfMenuCallContextType_PartyStatusEx));

	if (MainLayAcc.IsTerm())
	{
		return;
	}

	SendEvent(MainLayAcc, ui::ObjEvent_Condition(ui::EventConditionResult_NumberGreater, 0, InPartyIndex, 0));
}

GfMenuObjPartyStatusEx::GfMenuObjPartyStatusEx(ui::ObjHandle InRootHandle)
	: GfMenuObj(InRootHandle)
{
}

GfMenuObjPartyStatusEx::~GfMenuObjPartyStatusEx()
{
}

void GfMenuObjPartyStatusEx::Initialize()
{
	ui::ObjAcc MainLayAcc = RootAcc[LAY_main];

	AttachExternalCall(GfMenuCallContextType_PartyStatusEx, MainLayAcc);
	CreateListener<MainListener>(this, MainLayAcc);

	ui::ObjAcc BuffIconImgAcc = MainLayAcc[IMG_buff_icon];

	GfMenuBattleAdapter::Create(BuffIconImgAcc, GfMenuBattleAdapterMode_Num_ElemComboEffTime);

	BuffIconImgAcc.SetGaugeMode(ui::ImageGaugeMode_Up);

	ui::ObjAcc BuffGaugeImgAcc = MainLayAcc[IMG_buff_gauge];

	GfMenuBattleAdapter::Create(BuffGaugeImgAcc, GfMenuBattleAdapterMode_Num_ElemComboEffTime);

	BuffGaugeImgAcc.SetGaugeMode(ui::ImageGaugeMode_Up);

	MainLayAcc.SetScaleAnchor(ui::ObjScaleAnchor_LeftTop);

	GfMenuObj::Initialize();
}

void GfMenuObjPartyStatusEx::SetupPartyStatus(ui::ObjAcc InMainLayAcc)
{
	for (uint32 i = 0; i < GF_PARTY_ACTIVE_MAX; ++i)
	{
		if (GfMenuCharDataAdapter* Adapter = GfMenuCharDataAdapter::CreateFromPartyDriver(InMainLayAcc[TXT_dr_name$(i)], GfMenuCharDataAdapterMode_Text_Name, i, true))
		{
			Adapter->SetLinkDispObjHandle(InMainLayAcc[LAY_dr$(i)]);
		}

		GfMenuCharDataAdapter::CreateFromPartyDriver(InMainLayAcc[TXT_dr_lv_num$(i)], GfMenuCharDataAdapterMode_Num_Level, i, true);

		if (GfMenuGameObjAdapter* Adapter = GfMenuGameObjAdapter::CreateFromPartyDriver(InMainLayAcc[TXT_dr_hp_num$(i)], GfMenuGameObjAdapterMode_Num_Hp, i, true))
		{
			Adapter->SetNumberInterpolateMode(0.2f);
			Adapter->SetNumberRewrite(HpRewriteNumber);
		}

		ui::ObjAcc HpBarImgAcc = InMainLayAcc[IMG_dr_hp_bar$(i)];

		if (GfMenuGameObjAdapter* Adapter = GfMenuGameObjAdapter::CreateFromPartyDriver(HpBarImgAcc, GfMenuGameObjAdapterMode_Num_Hp, i, true))
		{
			Adapter->SetNumberInterpolateMode(0.2f);
			Adapter->SetNumberRewrite(HpRewriteNumber);
		}

		HpBarImgAcc.SetGaugeMode(ui::ImageGaugeMode_Right);
		HpBarImgAcc.SetColorAdd("dr_hp_normal");

		AddNumberEventCondition(InMainLayAcc, HpBarImgAcc, COND_ID_HP, i);

		ui::ObjAcc HpBarHurtAcc(HpBarImgAcc.Duplicate(InMainLayAcc[LAY_dr_hp$(i)]));

		if (GfMenuGameObjAdapter* Adapter = GfMenuGameObjAdapter::CreateFromPartyDriver(HpBarHurtAcc, GfMenuGameObjAdapterMode_Num_Hp, i, true))
		{
			Adapter->SetNumberInterpolateMode(0.6f);
			Adapter->SetNumberRewrite(HpRewriteNumber);
		}

		HpBarHurtAcc.SetGaugeMode(ui::ImageGaugeMode_Right);
		HpBarHurtAcc.SetColorAdd("red");
		HpBarHurtAcc.SetAlpha(0.5f);
		HpBarHurtAcc.SetPriority(HpBarImgAcc.GetPriority() - 1);

		ui::ObjAcc ExpBarImgAcc = InMainLayAcc[IMG_dr_exp_bar$(i)];

		if (GfMenuCharDataAdapter* Adapter = GfMenuCharDataAdapter::CreateFromPartyDriver(ExpBarImgAcc, GfMenuCharDataAdapterMode_Num_DriverExpProgress, i, true))
		{
			Adapter->SetNumberInterpolateMode(0.2f);
			Adapter->SetNumberRewrite(HpRewriteNumber);
		}

		ExpBarImgAcc.SetGaugeMode(ui::ImageGaugeMode_Right);
	}
}

void GfMenuObjPartyStatusEx::MainListener::ReceiveEvent(const ui::ObjEvent& InEvent, ui::ObjHandle InObjHandle)
{
	ui::ObjAcc MainLayAcc(InObjHandle);

	switch (InEvent.Type)
	{
		case ui::ObjEvent_Initialize::EventType:
		{
			This->HpRewriteNumber <<= GfMenuRewriteNumber::Create(MM_TAG_CALL());

			This->SetupPartyStatus(MainLayAcc);

			MainLayAcc[LAY_dr_list].SetDisp(true);
			MainLayAcc.SetDisp(false);

			break;
		}
		case ui::ObjEvent_ControlEnd::EventType:
		{
			const ui::ObjEvent_ControlEnd& Event = InEvent.As<ui::ObjEvent_ControlEnd>();

			if (Event.Param == 1)
			{
				for (uint32 i = 0; i < GF_PARTY_ACTIVE_MAX; ++i)
				{
					This->MoveControlHandles[i] = StartControl(MainLayAcc[LAY_dr$(i)], GfMenuControlBuilder()
						.Duration(0.3f)
						.Curve(ui::CurveType_Sin90)
						.FadeIn()
						.PosInLeft()
						.Delay(i * 0.1f)
						.StartDefault()
						.EventObj(MainLayAcc)
						.EventParam(3 + i));
				}
			}
			else if (Event.Param == 2)
			{
				for (uint32 i = 0; i < GF_PARTY_ACTIVE_MAX; ++i)
				{
					GfMenuControlBuilder ControlBuilder = GfMenuControlBuilder()
						.Duration(0.3f)
						.Curve(ui::CurveType_Sin90)
						.FadeOut()
						.PosOutLeft()
						.Delay(i * 0.1f)
						.EventObj(MainLayAcc)
						.EventParam(6 + i);

					if (not GfObjAcc(GfGameParty::GetHandleDriver(i)).GetId())
					{
						ControlBuilder.Duration(0.0f);
						ControlBuilder.Delay(0.0f);
					}

					This->MoveControlHandles[i] = StartControl(MainLayAcc[LAY_dr$(i)], ControlBuilder);
				}
			}
			else if (mm::Math::IsWithin(Event.Param, 3, 5))
			{
				uint32 PartyIndex = Event.Param - 3;

				StartControl(MainLayAcc[TXT_dr_name$(PartyIndex)], GfMenuControlBuilder()
					.Duration(0.2f)
					.FadeIn());
				StartControl(MainLayAcc[TXT_dr_hp_num$(PartyIndex)], GfMenuControlBuilder()
					.Duration(0.2f)
					.FadeIn());

				This->MoveControlHandles[PartyIndex] = ui::ControlHandle();
			}
			else if (mm::Math::IsWithin(Event.Param, 6, 8))
			{
				uint32 PartyIndex = Event.Param - 6;

				This->MoveControlHandles[PartyIndex] = ui::ControlHandle();
			}

			break;
		}
		case ui::ObjEvent_Condition::EventType:
		{
			const ui::ObjEvent_Condition& Event = InEvent.As<ui::ObjEvent_Condition>();

			if (Event.Id == COND_ID_HP)
			{
				ui::ObjAcc DriverEffImgAcc = MainLayAcc[IMG_dr_dmg_eff$(Event.Index)];

				if (mm::OneOf(Event.Result, ui::EventConditionResult_NumberEqual, ui::EventConditionResult_NumberLess))
				{
					DriverEffImgAcc.SetDisp(true);
					DriverEffImgAcc.StartAnimation("pinch");
				}
				else
				{
					DriverEffImgAcc.SetDisp(false);
				}
			}

			break;
		}
		case GfMenuObjEvent_Open::EventType:
		{
			if (not bOpen)
			{
				for (uint32 i = 0; i < GF_PARTY_ACTIVE_MAX; ++i)
				{
					StopControl(This->MoveControlHandles[i]);

					This->MoveControlHandles[i] = ui::ControlHandle();
				}

				MainLayAcc.SetDisp(true);

				for (uint32 i = 0; i < GF_PARTY_ACTIVE_MAX; ++i)
				{
					ui::ObjAcc DriverLayAcc = MainLayAcc[LAY_dr$(i)];
					mm::Recti16 LayoutRect = DriverLayAcc.GetLayoutRect(mm::Str32::Format("dr_position%02d", i + 1));

					DriverLayAcc.SetAlpha(0.0f);
					DriverLayAcc.SetPositionX(LayoutRect.X);

					MainLayAcc[TXT_dr_name$(i)].SetAlpha(0.0f);
					MainLayAcc[TXT_dr_hp_num$(i)].SetAlpha(0.0f);
				}

				if (This->HpRewriteNumber)
				{
					This->HpRewriteNumber->SetEnable(false);
				}

				bOpen = true;

				SendEvent(MainLayAcc, ui::ObjEvent_ControlEnd(1, MainLayAcc));
			}

			break;
		}
		case GfMenuObjEvent_Close::EventType:
		{
			if (bOpen)
			{
				bOpen = false;

				for (uint32 i = 0; i < GF_PARTY_ACTIVE_MAX; ++i)
				{
					StopControl(This->MoveControlHandles[i]);

					This->MoveControlHandles[i] = ui::ControlHandle();
				}

				SendEvent(MainLayAcc, ui::ObjEvent_ControlEnd(2, MainLayAcc));
			}

			break;
		}
		case GfMenuObjEvent_PartyStatusExLevelup::EventType:
		{
			const GfMenuObjEvent_PartyStatusExLevelup& Event = InEvent.As<GfMenuObjEvent_PartyStatusExLevelup>();

			MainLayAcc[IMG_dr_exp_eff$(Event.PartyIndex)].StartAnimation("label");

			StartControl(MainLayAcc[TXT_dr_levelup$(Event.PartyIndex)], GfMenuControlBuilder()
				.Motion("mnu034_levelup_move", "level_up")
				.StartDefault()
				.EndDefault());
			StartControl(MainLayAcc[TXT_dr_levelup2$(Event.PartyIndex)], GfMenuControlBuilder()
				.Motion("mnu034_levelup_scale", "level_up")
				.StartDefault()
				.EndDefault());

			GfMenuObjUtil::PlayJingle(GfMenuBgmId_JingleLevelUp);

			break;
		}
		default:
		{
			GfMenuObjListener::ReceiveEvent(InEvent, InObjHandle);

			break;
		}
	}
}
