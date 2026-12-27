#include "GfMenuObjBattleTelop.h"

#include "GfGameManager.h"
#include "GfMenuObjUtil.h"
#include "GfMenuReferenceAdapter.h"
#include "UIO_mnu062_battle_telop.h"

#include "mm/InlineString.h"

#include "ui/ObjAcc.h"
#include "ui/Str.h"

void GfMenuObjBattleTelop::Open()
{
	if (GfGameManager::IsBattleChallengeActive())
	{
		return;
	}

	ui::ObjAcc MainLayAcc(GetAttachedObj(GfMenuCallContextType_BattleTelop));

	if (MainLayAcc.IsTerm())
	{
		return;
	}

	SendEvent(MainLayAcc[LAY_telop], GfMenuObjEvent_Open());
}

void GfMenuObjBattleTelop::OpenUniteCombo(btl::FightComboType FightComboType, uint32 ElementalComboId, uint32 InDamageBonusLevel, uint32 InTimeBonusLevel, uint32 InPartyBonusLevel)
{
	ui::ObjAcc MainLayAcc(GetAttachedObj(GfMenuCallContextType_BattleTelop));

	if (MainLayAcc.IsTerm())
	{
		return;
	}

	SendEvent(MainLayAcc[LAY_fusion_combo], GfMenuObjEvent_BattleTelopOpenUniteCombo(FightComboType, ElementalComboId, InDamageBonusLevel, InTimeBonusLevel, InPartyBonusLevel));
}

void GfMenuObjBattleTelop::Close()
{
	ui::ObjAcc MainLayAcc(GetAttachedObj(GfMenuCallContextType_BattleTelop));

	if (MainLayAcc.IsTerm())
	{
		return;
	}

	SendEvent(MainLayAcc[LAY_telop], GfMenuObjEvent_Close());
}

void GfMenuObjBattleTelop::CloseUniteCombo()
{
	ui::ObjAcc MainLayAcc(GetAttachedObj(GfMenuCallContextType_BattleTelop));

	if (MainLayAcc.IsTerm())
	{
		return;
	}

	SendEvent(MainLayAcc[LAY_fusion_combo], GfMenuObjEvent_BattleTelopCloseUniteCombo());
}

GfMenuObjBattleTelop::GfMenuObjBattleTelop(ui::ObjHandle InRootHandle)
	: GfMenuObj(InRootHandle)
{
}

GfMenuObjBattleTelop::~GfMenuObjBattleTelop()
{
}

void GfMenuObjBattleTelop::Initialize()
{
	ui::ObjAcc MainLayAcc = RootAcc[LAY_main];

	AttachExternalCall(GfMenuCallContextType_BattleTelop, MainLayAcc);
	CreateListener<MainListener>(this, MainLayAcc[LAY_telop]);
	CreateListener<UniteComboListener>(this, MainLayAcc[LAY_fusion_combo]);

	MainLayAcc[LAY_telop].SetScaleAnchor(ui::ObjScaleAnchor_LeftTop);

	GfMenuObj::Initialize();
}

void GfMenuObjBattleTelop::MainListener::ReceiveEvent(const ui::ObjEvent& InEvent, ui::ObjHandle InObjHandle)
{
	ui::ObjAcc TelopLayAcc(InObjHandle);

	switch (InEvent.Type)
	{
		case ui::ObjEvent_Initialize::EventType:
		{
			TelopLayAcc.SetDisp(false);

			bOpen = false;
			ControlHandle = ui::ControlHandle();

			break;
		}
		case ui::ObjEvent_ControlEnd::EventType:
		{
			const ui::ObjEvent_ControlEnd& Event = InEvent.As<ui::ObjEvent_ControlEnd>();

			if (Event.Param == 1)
			{
				RegisterTimer(TelopLayAcc, 1, 2.0f, false);
			}
			else if (Event.Param == 2)
			{
				TelopLayAcc.SetDisp(false);
			}

			break;
		}
		case ui::ObjEvent_Timer::EventType:
		{
			const ui::ObjEvent_Timer& Event = InEvent.As<ui::ObjEvent_Timer>();

			if (Event.Tag == 1)
			{
				Close();
			}

			break;
		}
		case GfMenuObjEvent_Open::EventType:
		{
			TelopLayAcc[TXT_unite_combo_finish].SetDisp(true);

			if (not bOpen)
			{
				TelopLayAcc.SetDisp(true);

				ControlHandle = StartPresetControl(TelopLayAcc, GfMenuPresetControlBuilder()
					.Left()
					.In()
					.EndKeepSlot()
					.EventParam(1)
					.Slot(ControlHandle));

				if (ControlHandle)
				{
					ReleaseTimer(TelopLayAcc);
				}

				bOpen = true;
			}

			break;
		}
		case GfMenuObjEvent_Close::EventType:
		{
			if (bOpen)
			{
				StartPresetControl(TelopLayAcc, GfMenuPresetControlBuilder()
					.Left()
					.Out()
					.EndKeepSlot()
					.EventParam(2)
					.Slot(ControlHandle));

				bOpen = false;
			}

			ReleaseTimer(TelopLayAcc);

			break;
		}
		default:
		{
			GfMenuObjListener::ReceiveEvent(InEvent, InObjHandle);

			break;
		}
	}
}

void GfMenuObjBattleTelop::UniteComboListener::ReceiveEvent(const ui::ObjEvent& InEvent, ui::ObjHandle InObjHandle)
{
	ui::ObjAcc UniteComboLayAcc(InObjHandle);

	switch (InEvent.Type)
	{
		case ui::ObjEvent_Initialize::EventType:
		{
			UniteComboLayAcc.SetDisp(false);

			State = 0;

			break;
		}
		case ui::ObjEvent_ControlEnd::EventType:
		{
			const ui::ObjEvent_ControlEnd& Event = InEvent.As<ui::ObjEvent_ControlEnd>();

			if (Event.Param == 1)
			{
				StartControl(UniteComboLayAcc[LAY_fusion_bonus], GfMenuControlBuilder()
					.Motion("cmn_fade_motion_up_down", "fade_out_up")
					.Delay(1.25f)
					.StartDefault()
					.EndDefault()
					.EndHide());
			}

			break;
		}
		case ui::ObjEvent_AnimationEnd::EventType:
		{
			if (State == 1)
			{
				UniteComboLayAcc[IMG_fusion_combo].StartAnimation("wait");
				UniteComboLayAcc[IMG_fusion_combo_x].StartAnimation("wait");
				UniteComboLayAcc[LAY_fusion_bonus].SetDisp(true);

				float MotionDuration = GetControlMotionDuration("cmn_fade_motion_up_down", "fade_in_down") * 0.5f;
				ui::ControlHandle BonusControlHandle;

				for (uint32 i = 0; i < 3; ++i)
				{
					ui::ObjAcc BonusLayAcc = UniteComboLayAcc[LAY_fusion_bonus$(i)];

					if (uint8 BonusLevel = This->BonusLevels[i])
					{
						BonusLayAcc[IMG_fusion_bonus_lv$(i)].StartAnimationIndex(BonusLevel - 1);
						BonusLayAcc.SetDisp(true);
						BonusControlHandle = StartControl(BonusLayAcc, GfMenuControlBuilder()
							.Duration(MotionDuration)
							.Motion("cmn_fade_motion_up_down", "fade_in_down")
							.Delay(i * 0.1f)
							.StartDefault()
							.EndDefault()
							.EventParam(1));
						BonusLayAcc.SetAlpha(0.0f);
					}
					else
					{
						BonusLayAcc.SetDisp(false);
					}
				}

				if (BonusControlHandle)
				{
					HookControlEvent(UniteComboLayAcc, BonusControlHandle);
				}

				State = 2;
			}
			else if (State == 2)
			{
				StartControl(UniteComboLayAcc[TXT_fusion_combo_fight], GfMenuControlBuilder()
					.Motion("mnu062_fightcombo", "fade_out")
					.StartDefault()
					.EndDefault()
					.EndHide());
				StartControl(UniteComboLayAcc[TXT_fusion_combo_fight_sw], GfMenuControlBuilder()
					.Motion("mnu062_fightcombo", "fade_out")
					.StartDefault()
					.EndDefault()
					.EndHide());

				StartControl(UniteComboLayAcc[TXT_fusion_combo_elem], GfMenuControlBuilder()
					.Motion("mnu062_elemcombo", "fade_out")
					.StartDefault()
					.EndDefault()
					.EndHide());
				StartControl(UniteComboLayAcc[TXT_fusion_combo_elem_sw], GfMenuControlBuilder()
					.Motion("mnu062_elemcombo", "fade_out")
					.StartDefault()
					.EndDefault()
					.EndHide());

				UniteComboLayAcc[IMG_fusion_combo].StartAnimation("fade_out");
				UniteComboLayAcc[IMG_fusion_combo_x].StartAnimation("fade_out");

				State = 3;
			}
			else if (State == 3)
			{
				StartControl(UniteComboLayAcc[LAY_fusion_telop], GfMenuControlBuilder()
					.Duration(0.1f)
					.FadeOut()
					.EndDefault()
					.EndHide());
			}

			break;
		}
		case GfMenuObjEvent_BattleTelopOpenUniteCombo::EventType:
		{
			const GfMenuObjEvent_BattleTelopOpenUniteCombo& Event = InEvent.As<GfMenuObjEvent_BattleTelopOpenUniteCombo>();

			UniteComboLayAcc.SetDisp(true);
			UniteComboLayAcc[LAY_fusion_telop].SetDisp(true);

			ui::Str FightComboName = GfMenuObjUtil::GetFightComboName(Event.FightComboType);

			UniteComboLayAcc[TXT_fusion_combo_fight].SetText(FightComboName);
			UniteComboLayAcc[TXT_fusion_combo_fight_sw].SetText(FightComboName);
			UniteComboLayAcc[TXT_fusion_combo_fight_eff].SetText(FightComboName);

			UniteComboLayAcc[TXT_fusion_combo_fight].SetDisp(true);
			UniteComboLayAcc[TXT_fusion_combo_fight_eff].SetDisp(true);
			UniteComboLayAcc[TXT_fusion_combo_fight_sw].SetDisp(true);

			StartControl(UniteComboLayAcc[TXT_fusion_combo_fight], GfMenuControlBuilder()
				.Motion("mnu062_fightcombo", "fade_in")
				.StartDefault()
				.EndDefault());
			StartControl(UniteComboLayAcc[TXT_fusion_combo_fight_sw], GfMenuControlBuilder()
				.Motion("mnu062_fightcombo", "fade_in")
				.StartDefault()
				.EndDefault());
			StartControl(UniteComboLayAcc[TXT_fusion_combo_fight_eff], GfMenuControlBuilder()
				.Motion("mnu062_fightcombo_flash", "fade_in")
				.StartDefault()
				.EndDefault()
				.EndHide());

			ui::Str ElementalComboName = GfMenuObjUtil::GetElementalComboName(Event.ElementalComboId);

			UniteComboLayAcc[TXT_fusion_combo_elem].SetText(ElementalComboName);
			UniteComboLayAcc[TXT_fusion_combo_elem_sw].SetText(ElementalComboName);
			UniteComboLayAcc[TXT_fusion_combo_elem_eff].SetText(ElementalComboName);

			GfAttribute Attribute = GfMenuObjUtil::GetElementalComboAttribute(Event.ElementalComboId);
			mm::Str32 FacePattern = mm::Str32::Format("element%02d", Attribute);
			mm::Str32 AddColor = mm::Str32::Format("elemental%02d", Attribute);

			UniteComboLayAcc[TXT_fusion_combo_elem].SetTextFacePattern(FacePattern);
			UniteComboLayAcc[TXT_fusion_combo_elem_eff].SetTextFacePattern(FacePattern);
			UniteComboLayAcc[TXT_fusion_combo_elem].SetColorAdd(AddColor);
			UniteComboLayAcc[TXT_fusion_combo_elem_eff].SetColorAdd(AddColor);

			UniteComboLayAcc[TXT_fusion_combo_elem].SetDisp(true);
			UniteComboLayAcc[TXT_fusion_combo_elem_sw].SetDisp(true);
			UniteComboLayAcc[TXT_fusion_combo_elem_eff].SetDisp(true);

			StartControl(UniteComboLayAcc[TXT_fusion_combo_elem], GfMenuControlBuilder()
				.Motion("mnu062_elemcombo", "fade_in")
				.StartDefault()
				.EndDefault());
			StartControl(UniteComboLayAcc[TXT_fusion_combo_elem_sw], GfMenuControlBuilder()
				.Motion("mnu062_elemcombo", "fade_in")
				.StartDefault()
				.EndDefault());
			StartControl(UniteComboLayAcc[TXT_fusion_combo_elem_eff], GfMenuControlBuilder()
				.Motion("mnu062_elemcombo_flash", "fade_in")
				.StartDefault()
				.EndDefault()
				.EndHide());

			UniteComboLayAcc[IMG_fusion_combo].StartAnimation("fade_in");
			UniteComboLayAcc[IMG_fusion_combo_x].StartAnimation("fade_in");

			HookAnimationEvent(UniteComboLayAcc, UniteComboLayAcc[IMG_fusion_combo], 0);

			UniteComboLayAcc[LAY_fusion_bonus].SetDisp(false);

			This->BonusLevels[0] = Event.DamageBonusLevel;
			This->BonusLevels[1] = Event.TimeBonusLevel;
			This->BonusLevels[2] = Event.PartyBonusLevel;

			GfMenuObjUtil::PlaySe(GfMenuSeId_UniteCombo);

			State = 1;

			break;
		}
		case GfMenuObjEvent_BattleTelopCloseUniteCombo::EventType:
		{
			StopControl(UniteComboLayAcc[LAY_fusion_telop]);
			StopControl(UniteComboLayAcc[LAY_fusion_bonus]);
			StartControl(UniteComboLayAcc, GfMenuControlBuilder()
				.Duration(0.1f)
				.FadeOut()
				.EndDefault()
				.EndHide());

			State = 0;

			break;
		}
		default:
		{
			GfMenuObjListener::ReceiveEvent(InEvent, InObjHandle);

			break;
		}
	}
}
