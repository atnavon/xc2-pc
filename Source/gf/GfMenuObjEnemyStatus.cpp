#include "GfMenuObjEnemyStatus.h"

#include "GfBdat_BTL_ElementalEffect.h"
#include "GfBdat_MSG_btl_arts_bl_ms.h"
#include "GfBdat_MSG_btl_arts_blsp_ms.h"
#include "GfBdat_MSG_btl_arts_dr_ms.h"
#include "GfBdat_MSG_btl_arts_en_ms.h"
#include "GfBdat_MSG_btl_elementaleffect_ms.h"
#include "GfGameManager.h"
#include "GfMenuCharDataAdapter.h"
#include "GfMenuGameObjAdapter.h"
#include "GfMenuManager.h"
#include "GfMenuObjUtil.h"
#include "GfObjPropertyEnemy.h"
#include "GfObjUtil.h"
#include "UIO_mnu030_enemystatus.h"

#include "btl/ArtsData.h"

#include "ui/EventCondition.h"
#include "ui/ObjAcc.h"
#include "ui/ObjImage.h"
#include "ui/Str.h"

static constexpr uint32 COND_ID_BLADE_CHANGED = 1;
static constexpr uint32 COND_ID_ELEM_COMBO_SUSPEND = 2;
static constexpr uint32 COND_ID_REACTION = 3;
static constexpr uint32 COND_ID_REACTION_SUSPEND = 4;
static constexpr uint32 COND_ID_ARTS_NAME = 5;
static constexpr uint32 COND_ID_COMBO_DEBUFF = 6;
static constexpr uint32 COND_ID_AWAKE = 7;

void GfMenuObjEnemyStatus::Open()
{
	ui::ObjAcc MainLayAcc(GetAttachedObj(GfMenuCallContextType_EnemyStatus));

	if (MainLayAcc.IsTerm())
	{
		return;
	}

	SendEvent(MainLayAcc, GfMenuObjEvent_EnemyStatusOpen());
}

void GfMenuObjEnemyStatus::Close()
{
	ui::ObjAcc MainLayAcc(GetAttachedObj(GfMenuCallContextType_EnemyStatus));

	if (MainLayAcc.IsTerm())
	{
		return;
	}

	SendEvent(MainLayAcc, GfMenuObjEvent_EnemyStatusClose());
}

void GfMenuObjEnemyStatus::Disp(bool bInEnable)
{
	ui::ObjAcc RootAcc(GetAttachedObj(GfMenuCallContextType_EnemyStatusRoot));

	if (RootAcc.IsTerm())
	{
		return;
	}

	RootAcc.SetDisp(bInEnable);
}

GfMenuObjEnemyStatus::GfMenuObjEnemyStatus(ui::ObjHandle InRootHandle)
	: GfMenuObj(InRootHandle)
	, Sequence(this)
{
}

GfMenuObjEnemyStatus::~GfMenuObjEnemyStatus()
{
}

void GfMenuObjEnemyStatus::Initialize()
{
	ui::ObjAcc MainLayAcc = RootAcc[LAY_main];

	AttachExternalCall(GfMenuCallContextType_EnemyStatusRoot, RootAcc);
	CreateListener<MainListener>(this, MainLayAcc);
	AttachExternalCall(GfMenuCallContextType_EnemyStatus, MainLayAcc);

	if (GfMenuGameObjAdapter* Adapter = GfMenuGameObjAdapter::Create(RootAcc[IMG_bg], GfMenuGameObjAdapterMode_Img_EnemyTypeIcon, GfObjHandle(), true))
	{
		Adapters.Add(Adapter);
	}

	if (ui::ObjAcc HpGaugeImgAcc = MainLayAcc[IMG_hpgauge])
	{
		if (GfMenuGameObjAdapter* Adapter = GfMenuGameObjAdapter::Create(HpGaugeImgAcc, GfMenuGameObjAdapterMode_Num_Hp, GfObjHandle(), true))
		{
			Adapter->SetNumberInterpolateMode(0.25f);

			Adapters.Add(Adapter);
		}

		if (GfMenuGameObjAdapter* Adapter = GfMenuGameObjAdapter::Create(HpGaugeImgAcc, GfMenuGameObjAdapterMode_Disp_Battle, GfObjHandle(), true))
		{
			Adapters.Add(Adapter);
		}

		HpGaugeImgAcc.SetGaugeMode(ui::ImageGaugeMode_Right);
	}

	if (GfMenuGameObjAdapter* Adapter = GfMenuGameObjAdapter::Create(MainLayAcc[TXT_lv], GfMenuGameObjAdapterMode_Num_EnemyLevel, GfObjHandle(), true))
	{
		Adapters.Add(Adapter);
	}

	if (GfMenuCharDataAdapter* Adapter = GfMenuCharDataAdapter::CreateFromGameObj(MainLayAcc[TXT_name], GfMenuCharDataAdapterMode_Text_Name, GfObjHandle(), false))
	{
		Adapters.Add(Adapter);
	}

	if (GfMenuGameObjAdapter* Adapter = GfMenuGameObjAdapter::Create(MainLayAcc[LAY_arts_name], GfMenuGameObjAdapterMode_Num_EnemyArtsId, GfObjHandle(), true))
	{
		Adapters.Add(Adapter);
	}

	AddNumberEventCondition(MainLayAcc, MainLayAcc[LAY_arts_name], COND_ID_ARTS_NAME, 0);

	ui::ObjAcc ElemComboLayAcc = MainLayAcc[LAY_elem2];

	CreateListener<ElemComboListener>(this, ElemComboLayAcc);

	if (GfMenuGameObjAdapter* Adapter = GfMenuGameObjAdapter::Create(ElemComboLayAcc, GfMenuGameObjAdapterMode_Disp_EnemyElemComboState, GfObjHandle(), true))
	{
		Adapters.Add(Adapter);
	}

	AddDispEventCondition(ElemComboLayAcc, ElemComboLayAcc, COND_ID_BLADE_CHANGED, 0);

	if (GfMenuGameObjAdapter* Adapter = GfMenuGameObjAdapter::Create(ElemComboLayAcc[TXT_elem_eff], GfMenuGameObjAdapterMode_Text_EnemyElemComboName, GfObjHandle(), true))
	{
		Adapters.Add(Adapter);
	}

	if (GfMenuGameObjAdapter* Adapter = GfMenuGameObjAdapter::Create(ElemComboLayAcc[IMG_elem_lv_icon], GfMenuGameObjAdapterMode_Img_EnemyElemComboAttrIcon, GfObjHandle(), true))
	{
		Adapters.Add(Adapter);
	}

	if (GfMenuGameObjAdapter* Adapter = GfMenuGameObjAdapter::Create(ElemComboLayAcc[IMG_elem_lv_icon_base], GfMenuGameObjAdapterMode_Img_EnemyElemComboAttrIcon, GfObjHandle(), true))
	{
		Adapters.Add(Adapter);
	}

	ui::ObjAcc ElemComboTimeImgAcc = ElemComboLayAcc[IMG_elem_time];

	if (GfMenuGameObjAdapter* Adapter = GfMenuGameObjAdapter::Create(ElemComboTimeImgAcc, GfMenuGameObjAdapterMode_Num_EnemyElemComboTime, GfObjHandle(), true))
	{
		Adapters.Add(Adapter);
	}

	if (GfMenuGameObjAdapter* Adapter = GfMenuGameObjAdapter::Create(ElemComboTimeImgAcc, GfMenuGameObjAdapterMode_Col_EnemyElemComboAttrColor, GfObjHandle(), true))
	{
		Adapters.Add(Adapter);
	}

	ElemComboTimeImgAcc.SetGaugeMode(ui::ImageGaugeMode_Left);

	ui::ObjAcc ElemComboTimeSuspendImgAcc = ElemComboLayAcc[IMG_elem_time_suspend];

	if (GfMenuGameObjAdapter* Adapter = GfMenuGameObjAdapter::Create(ElemComboTimeSuspendImgAcc, GfMenuGameObjAdapterMode_Num_EnemyElemComboTime, GfObjHandle(), true))
	{
		Adapters.Add(Adapter);
	}

	ElemComboTimeSuspendImgAcc.SetGaugeMode(ui::ImageGaugeMode_Left);

	if (GfMenuGameObjAdapter* Adapter = GfMenuGameObjAdapter::Create(ElemComboLayAcc[LAY_elem_time_suspend], GfMenuGameObjAdapterMode_Disp_EnemyElemComboSuspend, GfObjHandle(), true))
	{
		Adapters.Add(Adapter);
	}

	AddDispEventCondition(ElemComboLayAcc, ElemComboLayAcc[LAY_elem_time_suspend], COND_ID_ELEM_COMBO_SUSPEND, 0);

	MainLayAcc[LAY_debuff].SetDisp(false);

	if (GfMenuGameObjAdapter* Adapter = GfMenuGameObjAdapter::Create(MainLayAcc[IMG_infoicon], GfMenuGameObjAdapterMode_Img_InfoIcon, GfObjHandle(), true))
	{
		Adapters.Add(Adapter);
	}

	if (GfMenuGameObjAdapter* Adapter = GfMenuGameObjAdapter::Create(MainLayAcc[IMG_reaction_icon], GfMenuGameObjAdapterMode_Img_EnemyFightComboIcon, GfObjHandle(), true))
	{
		Adapters.Add(Adapter);
	}

	if (GfMenuGameObjAdapter* Adapter = GfMenuGameObjAdapter::Create(MainLayAcc[IMG_reaction_icon_eff], GfMenuGameObjAdapterMode_Img_EnemyFightComboIcon, GfObjHandle(), true))
	{
		Adapters.Add(Adapter);
	}

	AddNumberEventCondition(MainLayAcc, MainLayAcc[IMG_reaction_icon], COND_ID_REACTION, 0);
	AddDispEventCondition(MainLayAcc, MainLayAcc[IMG_reaction_icon], COND_ID_REACTION, 0);

	if (GfMenuGameObjAdapter* Adapter = GfMenuGameObjAdapter::Create(MainLayAcc[TXT_reaction], GfMenuGameObjAdapterMode_Text_EnemyFightComboName, GfObjHandle(), true))
	{
		Adapters.Add(Adapter);
	}

	ui::ObjAcc ReactionTimeImgAcc = MainLayAcc[IMG_reaction_gauge];

	if (GfMenuGameObjAdapter* Adapter = GfMenuGameObjAdapter::Create(ReactionTimeImgAcc, GfMenuGameObjAdapterMode_Num_EnemyFightComboTime, GfObjHandle(), true))
	{
		Adapters.Add(Adapter);
	}

	ReactionTimeImgAcc.SetGaugeMode(ui::ImageGaugeMode_Right);

	ui::ObjAcc ReactionTimeSuspendImgAcc = MainLayAcc[IMG_reaction_time_suspend];

	if (GfMenuGameObjAdapter* Adapter = GfMenuGameObjAdapter::Create(ReactionTimeSuspendImgAcc, GfMenuGameObjAdapterMode_Num_EnemyFightComboTime, GfObjHandle(), true))
	{
		Adapters.Add(Adapter);
	}

	ReactionTimeSuspendImgAcc.SetGaugeMode(ui::ImageGaugeMode_Right);

	if (GfMenuGameObjAdapter* Adapter = GfMenuGameObjAdapter::Create(MainLayAcc[LAY_reaction_time_suspend], GfMenuGameObjAdapterMode_Disp_EnemyFightComboSuspend, GfObjHandle(), true))
	{
		Adapters.Add(Adapter);
	}

	AddDispEventCondition(MainLayAcc, MainLayAcc[LAY_reaction_time_suspend], COND_ID_REACTION_SUSPEND, 0);

	GfMenuObjUtil::CreateFollowDispPlugin(MainLayAcc[LAY_reaction], MainLayAcc[IMG_reaction_icon]);

	if (GfMenuGameObjAdapter* Adapter = GfMenuGameObjAdapter::Create(MainLayAcc[IMG_state_weak_elem_icon], GfMenuGameObjAdapterMode_Img_EnemyWeakAttrIcon, GfObjHandle(), true))
	{
		Adapter->SetLinkDispObjHandle(MainLayAcc[LAY_state_weak_elem]);

		Adapters.Add(Adapter);
	}

	if (GfMenuGameObjAdapter* Adapter = GfMenuGameObjAdapter::Create(MainLayAcc[IMG_state_angry_icon], GfMenuGameObjAdapterMode_Disp_EnemyAngry, GfObjHandle(), true))
	{
		Adapter->SetLinkDispObjHandle(MainLayAcc[LAY_state_angry]);

		Adapters.Add(Adapter);
	}

	if (GfGameManager::IsBattleChallengeInstalled())
	{
		if (GfMenuGameObjAdapter* Adapter = GfMenuGameObjAdapter::Create(MainLayAcc[IMG_state_awake], GfMenuGameObjAdapterMode_Disp_EnemyAwake, GfObjHandle(), true))
		{
			Adapter->SetLinkDispObjHandle(MainLayAcc[LAY_state_awake]);

			Adapters.Add(Adapter);
		}
	}

	ui::ObjAcc ComboDebuffLayAcc = MainLayAcc[LAY_combo_debuff];

	if (GfMenuGameObjAdapter* Adapter = GfMenuGameObjAdapter::Create(ComboDebuffLayAcc, GfMenuGameObjAdapterMode_Num_EnemyElementalEffectType, GfObjHandle(), true))
	{
		Adapters.Add(Adapter);
	}

	ComboDebuffLayAcc.SetDisp(false);

	AddNumberEventCondition(MainLayAcc, ComboDebuffLayAcc, COND_ID_COMBO_DEBUFF, 0);

	MainLayAcc.SetScaleAnchor(ui::ObjScaleAnchor_Top);

	GfMenuObj::Initialize();
}

void GfMenuObjEnemyStatus::Update()
{
	GfObjHandle NewTargetObjHandle = GfMenuManager::GetTargetObjHandle();

	if (TargetObjHandle != NewTargetObjHandle)
	{
		for (IGfMenuGameObjAdapter* Adapter : Adapters)
		{
			Adapter->ChangeGameObj(NewTargetObjHandle);
		}

		SendEvent(RootAcc[LAY_main], GfMenuObjEvent_EnemyStatusDisp(GfObjUtil::GetType(NewTargetObjHandle) != GfObjType_Enemy));

		TargetObjHandle = NewTargetObjHandle;
	}

	Sequence.Update();

	if (GfGameManager::IsBattleChallengeInstalled())
	{
		bool bFutureView = GfMenuManager::IsBattleState(GfMenuBattleState_FutureView);

		RootAcc[LAY_arts_name].SetAlpha(bFutureView ? 0.0f : 1.0f);
	}
}

void GfMenuObjEnemyStatus::MainListener::ReceiveEvent(const ui::ObjEvent& InEvent, ui::ObjHandle InObjHandle)
{
	ui::ObjAcc MainLayAcc(InObjHandle);

	switch (InEvent.Type)
	{
		case ui::ObjEvent_Initialize::EventType:
		{
			MainLayAcc[LAY_arts_name].SetDisp(false);

			bArtsNameDisp = false;
			ReactionControlHandle = ui::ControlHandle();
			ReactionEffectControlHandle = ui::ControlHandle();

			MainLayAcc.SetDisp(false);

			break;
		}
		case ui::ObjEvent_ControlEnd::EventType:
		{
			const ui::ObjEvent_ControlEnd& Event = InEvent.As<ui::ObjEvent_ControlEnd>();

			if (Event.Param == 1)
			{
				ui::ObjAcc ReactionEffectImgAcc = MainLayAcc[IMG_reaction_icon_eff];

				ReactionEffectImgAcc.SetAlpha(1.0f);

				ReactionEffectControlHandle = StartControl(ReactionEffectImgAcc, GfMenuControlBuilder()
					.Motion("pulse", "pulse")
					.Loop()
					.StartDefault()
					.EndKeepSlot());
			}

			break;
		}
		case ui::ObjEvent_AnimationEnd::EventType:
		{
			if (not bArtsNameDisp)
			{
				MainLayAcc[LAY_arts_name].SetDisp(false);
			}

			break;
		}
		case ui::ObjEvent_Condition::EventType:
		{
			const ui::ObjEvent_Condition& Event = InEvent.As<ui::ObjEvent_Condition>();

			if (Event.Id == COND_ID_REACTION)
			{
				if (MainLayAcc.IsDisp())
				{
					ui::ObjAcc ReactionLayAcc = MainLayAcc[LAY_reaction];

					ReactionLayAcc.SetColorAdd("white");

					StartControl(ReactionLayAcc, GfMenuControlBuilder()
						.Duration(0.5f)
						.ColorAdd(GfMenuObjUtil::GetPresetColor("black")));

					ReactionControlHandle = StartControl(MainLayAcc[IMG_reaction_icon], GfMenuControlBuilder()
						.Motion("fadein", "label")
						.StartDefault()
						.EndKeepSlot()
						.EventObj(MainLayAcc)
						.EventParam(1)
						.Slot(ReactionControlHandle));

					if (ReactionEffectControlHandle)
					{
						MainLayAcc[IMG_reaction_icon_eff].SetAlpha(0.0f);

						SuspendControl(ReactionEffectControlHandle);
					}

					if (mm::OneOf(Event.Result, ui::EventConditionResult_NumberChanged, ui::EventConditionResult_DispOn))
					{
						GfMenuObjUtil::PlaySe(GfMenuSeId_PartySwitch);
					}
				}
			}
			else if (Event.Id == COND_ID_REACTION_SUSPEND)
			{
				ui::ObjAcc ReactionTimeSuspendLayAcc = MainLayAcc[LAY_reaction_time_suspend];

				if (Event.Result == ui::EventConditionResult_DispOn)
				{
					ReactionTimeSuspendLayAcc.SetDisp(true);
					ReactionTimeSuspendLayAcc.SetAlpha(0.0f);

					StartControl(ReactionTimeSuspendLayAcc, GfMenuControlBuilder()
						.Duration(0.5f)
						.Curve(ui::CurveType_Triangle)
						.Alpha(1.0f)
						.Loop());
				}
				else
				{
					if (ui::ControlHandle ControlHandle = GetControlHandle(ReactionTimeSuspendLayAcc))
					{
						StopControl(ControlHandle);

						ReactionTimeSuspendLayAcc.SetDisp(false);
					}
				}
			}
			else if (Event.Id == COND_ID_ARTS_NAME)
			{
				ui::ObjAcc ArtsNameLayAcc = MainLayAcc[LAY_arts_name];

				if (Event.Value)
				{
					ui::Str NameText;

					if (GfObjPropertyEnemy* PropertyEnemy = GfObjUtil::GetPropertyEnemy(This->TargetObjHandle))
					{
						const bdat::Sheet* NameSheet = nullptr;

						switch (PropertyEnemy->ArtsType)
						{
							case btl::ArtsDataType_Driver:
								NameSheet = btl_arts_dr_ms;
								break;
							case btl::ArtsDataType_Blade:
								NameSheet = btl_arts_bl_ms;
								break;
							case btl::ArtsDataType_Enemy:
								NameSheet = btl_arts_en_ms;
								break;
							case btl::ArtsDataType_SpAttack:
								NameSheet = btl_arts_blsp_ms;
								break;
						}

						NameText = ui::Str(NameSheet, PropertyEnemy->ArtsNameId);
					}

					if (NameText)
					{
						bArtsNameDisp = true;

						ArtsNameLayAcc.SetDisp(true);
						ArtsNameLayAcc[TXT_artsname].SetText(NameText);
						ArtsNameLayAcc[TXT_artsname].SetDisp(true);

						StartControl(ArtsNameLayAcc[TXT_artsname], GfMenuControlBuilder()
							.Motion("cmn_fade_emotion", "fade_in_select")
							.StartDefault());

						ArtsNameLayAcc[IMG_arts_base].StartAnimation("in");
					}
					else
					{
						ArtsNameLayAcc.SetDisp(false);
					}
				}
				else if (bArtsNameDisp)
				{
					ArtsNameLayAcc[TXT_artsname].SetDisp(false);
					ArtsNameLayAcc[IMG_arts_base].StartAnimation("out");

					HookAnimationEvent(MainLayAcc, ArtsNameLayAcc[IMG_arts_base], 0);

					bArtsNameDisp = false;
				}
			}
			else if (Event.Id == COND_ID_COMBO_DEBUFF)
			{
				ui::ObjAcc ComboDebuffLayAcc = MainLayAcc[LAY_combo_debuff];

				if (Event.Value)
				{
					if (uint32 NameId = BTL_ElementalEffect_Name(Event.Value))
					{
						ComboDebuffLayAcc[TXT_combo_debuff].SetText(ui::Str(btl_elementaleffect_ms, NameId));
						ComboDebuffLayAcc[IMG_combo_debuff_eff].StartAnimation("fade_in");
					}

					ComboDebuffLayAcc.SetDisp(true);
					ComboDebuffLayAcc.SetAlpha(1.0f);
				}
				else if (ComboDebuffLayAcc.IsDisp())
				{
					StartControl(ComboDebuffLayAcc, GfMenuControlBuilder()
						.FadeOut()
						.Duration(0.2f)
						.EndDefault()
						.EndHide());
				}
			}
			else if (Event.Id == COND_ID_AWAKE)
			{
				if (GfGameManager::IsBattleChallengeInstalled())
				{
					ui::ObjAcc AwakeImgAcc = MainLayAcc[IMG_state_awake];

					This->Sequence.Clear();

					if (Event.Result == ui::EventConditionResult_DispOn)
					{
						This->Sequence.Animate(AwakeImgAcc, "start");
						This->Sequence.Animate(AwakeImgAcc, "loop");
					}
					else
					{
						AwakeImgAcc.StopAnimation();
					}
				}
			}

			break;
		}
		case GfMenuObjEvent_EnemyStatusOpen::EventType:
		{
			MainLayAcc.SetDisp(true);

			break;
		}
		case GfMenuObjEvent_EnemyStatusClose::EventType:
		{
			MainLayAcc.SetDisp(false);

			break;
		}
		case GfMenuObjEvent_EnemyStatusDisp::EventType:
		{
			MainLayAcc[IMG_lv_name_eff].StartAnimation("start");

			break;
		}
		default:
		{
			GfMenuObjListener::ReceiveEvent(InEvent, InObjHandle);

			break;
		}
	}
}

void GfMenuObjEnemyStatus::ElemComboListener::ReceiveEvent(const ui::ObjEvent& InEvent, ui::ObjHandle InObjHandle)
{
	ui::ObjAcc ElemComboLayAcc(InObjHandle);

	switch (InEvent.Type)
	{
		case ui::ObjEvent_Initialize::EventType:
		{
			ElemComboLayAcc.SetDisp(false);

			break;
		}
		case ui::ObjEvent_Condition::EventType:
		{
			const ui::ObjEvent_Condition& Event = InEvent.As<ui::ObjEvent_Condition>();

			if (Event.Id == COND_ID_BLADE_CHANGED)
			{
				if (Event.Result == ui::EventConditionResult_DispOn)
				{
					ElemComboLayAcc.SetColorAdd("white");

					StartControl(ElemComboLayAcc, GfMenuControlBuilder()
						.Duration(0.5f)
						.ColorAdd(GfMenuObjUtil::GetPresetColor("black")));
				}
			}
			else if (Event.Id == COND_ID_ELEM_COMBO_SUSPEND)
			{
				ui::ObjAcc ElemComboTimeSuspendLayAcc = ElemComboLayAcc[LAY_elem_time_suspend];

				if (Event.Result == ui::EventConditionResult_DispOn)
				{
					ElemComboTimeSuspendLayAcc.SetDisp(true);
					ElemComboTimeSuspendLayAcc.SetAlpha(0.0f);

					This->ElemComboTimeSuspendControlHandle = StartControl(ElemComboTimeSuspendLayAcc, GfMenuControlBuilder()
						.Duration(0.5f)
						.Curve(ui::CurveType_Triangle)
						.Alpha(1.0f)
						.Loop());
				}
				else
				{
					if (This->ElemComboTimeSuspendControlHandle)
					{
						StopControl(This->ElemComboTimeSuspendControlHandle);

						This->ElemComboTimeSuspendControlHandle = ui::ControlHandle();

						ElemComboTimeSuspendLayAcc.SetDisp(false);
					}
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
