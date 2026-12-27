#include "GfMenuObjBladeChange.h"

#include "GfGameManager.h"
#include "GfGameParty.h"
#include "GfMenuCharDataAdapter.h"
#include "GfMenuGameObjAdapter.h"
#include "GfMenuObjUtil.h"
#include "GfMenuReference.h"
#include "UIO_mnu037_bladechange.h"

#include "ui/EventCondition.h"
#include "ui/ObjAcc.h"
#include "ui/ObjImage.h"
#include "ui/ObjPluginFit.h"
#include "ui/ObjPluginSync.h"

static constexpr uint32 COND_ID_RECAST_READY = 0;
static constexpr uint32 COND_ID_CURRENT = 1;
static constexpr uint32 COND_ID_COMBO_READY = 2;
static constexpr uint32 COND_ID_BLADE_CHANGE = 3;

void GfMenuObjBladeChange::Open()
{
	ui::ObjAcc MainLayAcc(GetAttachedObj(GfMenuCallContextType_BladeChange));

	if (MainLayAcc.IsTerm())
	{
		return;
	}

	SendEvent(MainLayAcc, GfMenuObjEvent_Open());
}

void GfMenuObjBladeChange::Close()
{
	ui::ObjAcc MainLayAcc(GetAttachedObj(GfMenuCallContextType_BladeChange));

	if (MainLayAcc.IsTerm())
	{
		return;
	}

	SendEvent(MainLayAcc, GfMenuObjEvent_Close());
}

void GfMenuObjBladeChange::OpenDriverSolo()
{
	ui::ObjAcc MainLayAcc(GetAttachedObj(GfMenuCallContextType_BladeChange));

	if (MainLayAcc.IsTerm())
	{
		return;
	}

	ui::ObjAcc DriverSoloLayAcc(MainLayAcc.SearchSibling(LAY_dr_solo));

	SendEvent(DriverSoloLayAcc, GfMenuObjEvent_Open());

	bDriverSolo = true;
}

void GfMenuObjBladeChange::CloseDriverSolo()
{
	ui::ObjAcc MainLayAcc(GetAttachedObj(GfMenuCallContextType_BladeChange));

	if (MainLayAcc.IsTerm())
	{
		return;
	}

	ui::ObjAcc DriverSoloLayAcc(MainLayAcc.SearchSibling(LAY_dr_solo));

	SendEvent(DriverSoloLayAcc, GfMenuObjEvent_Close());

	bDriverSolo = false;
}

void GfMenuObjBladeChange::PushRally()
{
	ui::ObjAcc MainLayAcc(GetAttachedObj(GfMenuCallContextType_BladeChange));

	if (MainLayAcc.IsTerm())
	{
		return;
	}

	SendEvent(MainLayAcc, GfMenuObjEvent_BladeChangePushRally());
}

void GfMenuObjBladeChange::Push(uint32 InIndex)
{
	ui::ObjAcc MainLayAcc(GetAttachedObj(GfMenuCallContextType_BladeChange));

	if (MainLayAcc.IsTerm())
	{
		return;
	}

	SendEvent(MainLayAcc, GfMenuObjEvent_BladeChangePush(InIndex));
}

void GfMenuObjBladeChange::DispInfo(bool bInEnable)
{
	ui::ObjAcc MainLayAcc(GetAttachedObj(GfMenuCallContextType_BladeChange));

	if (MainLayAcc.IsTerm())
	{
		return;
	}

	MainLayAcc[LAY_info].SetDisp(bInEnable);
}

void GfMenuObjBladeChange::RefreshBattleMode()
{
	ui::ObjAcc MainLayAcc(GetAttachedObj(GfMenuCallContextType_BladeChange));

	if (MainLayAcc.IsTerm())
	{
		return;
	}

	if (bDriverSolo)
	{
		SendEvent(MainLayAcc.SearchSibling(LAY_dr_solo), GfMenuObjEvent_BladeChangeRefreshBattleMode());
	}
	else
	{
		SendEvent(MainLayAcc, GfMenuObjEvent_BladeChangeRefreshBattleMode());
	}
}

void GfMenuObjBladeChange::StartChainAttack(GfMenuCallContext* InCallContext)
{
	if (CheckCallContextStart(InCallContext))
	{
		ui::ObjAcc MainLayAcc(GetAttachedObj(GfMenuCallContextType_BladeChange));

		if (MainLayAcc.IsTerm())
		{
			return;
		}

		SendEvent(MainLayAcc, GfMenuObjEvent_BladeChangeSetChainAttack(true), GfMenuObjUtil::GetMenuParams()->ChainAttackStartTime);
		StartCallContext(InCallContext, GfMenuCallContextType_BladeChange, MainLayAcc);
	}
}

void GfMenuObjBladeChange::ExitChainAttack()
{
	ui::ObjAcc MainLayAcc(GetAttachedObj(GfMenuCallContextType_BladeChange));

	if (MainLayAcc.IsTerm())
	{
		return;
	}

	SendEvent(MainLayAcc, GfMenuObjEvent_BladeChangeSetChainAttack(false));
}

GfMenuObjBladeChange::GfMenuObjBladeChange(ui::ObjHandle InRootHandle)
	: GfMenuObj(InRootHandle)
	, Sequence(this)
{
}

GfMenuObjBladeChange::~GfMenuObjBladeChange()
{
}

void GfMenuObjBladeChange::Initialize()
{
	ui::ObjAcc MainLayAcc = RootAcc[LAY_main];

	AttachExternalCall(GfMenuCallContextType_BladeChange, MainLayAcc);
	CreateListener<BladeListener>(this, MainLayAcc);

	for (uint32 i = 0; i < GF_DRIVER_BLADE_SLOT_MAX; ++i)
	{
		if (GfMenuCharDataAdapter* Adapter = GfMenuCharDataAdapter::CreateFromPartyBlade(MainLayAcc[IMG_face$(i)], GfMenuCharDataAdapterMode_Img_FaceIcon, 0, i, true, false, true))
		{
			Adapter->SetDispAlphaMode(true);
		}

		AddNumberEventCondition(MainLayAcc, MainLayAcc[IMG_face$(i)], COND_ID_BLADE_CHANGE, i);

		if (GfMenuCharDataAdapter* Adapter = GfMenuCharDataAdapter::CreateFromPartyBlade(MainLayAcc[TXT_info_name$(i)], GfMenuCharDataAdapterMode_Text_Name, 0, i, true, false, true))
		{
			Adapter->SetDispAlphaMode(true);

			GfMenuObjUtil::CreateSyncPlugin(MainLayAcc[LAY_info$(i)], MainLayAcc[TXT_info_name$(i)], ui::ObjSyncFlag_Alpha);
			GfMenuObjUtil::CreateFitPlugin(MainLayAcc[IMG_info_bg$(i)], MainLayAcc[LAY_info_contents$(i)], ui::ObjFitFlag_KeepHeight, mm::Vec2i16(15, 0), mm::Vec2i16::Zero, mm::Vec2i16(12, 0));
		}

		GfMenuCharDataAdapter::CreateFromPartyBlade(MainLayAcc[IMG_info_wpn$(i)], GfMenuCharDataAdapterMode_Img_BladeWeaponIcon, 0, i, true, false, true);
		GfMenuObjUtil::CreateDockPlugin(MainLayAcc[IMG_info_wpn$(i)], MainLayAcc[TXT_info_name$(i)], ui::ObjDockMode_Right, ui::ObjDockOffsetMode_Center, mm::Vec2i16(4, 0));
		GfMenuCharDataAdapter::CreateFromPartyBlade(MainLayAcc[IMG_info_elem$(i)], GfMenuCharDataAdapterMode_Img_BladeAttrIcon, 0, i, true, false, true);
		GfMenuCharDataAdapter::CreateFromPartyBlade(MainLayAcc[IMG_face_mark$(i)], GfMenuCharDataAdapterMode_Img_FaceIcon, 0, i, true, false, true);
		GfMenuGameObjAdapter::CreateFromPartyBlade(MainLayAcc[LAY_face_mark$(i)], GfMenuGameObjAdapterMode_Disp_BladeComboReady, 0, i, true, true);

		AddDispEventCondition(MainLayAcc, MainLayAcc[LAY_face_mark$(i)], COND_ID_COMBO_READY, i);

		GfMenuGameObjAdapter::CreateFromPartyBlade(MainLayAcc[IMG_face_bg$(i)], GfMenuGameObjAdapterMode_Disp_BladeCurrent, 0, i, true, true);

		AddDispEventCondition(MainLayAcc, MainLayAcc[IMG_face_bg$(i)], COND_ID_CURRENT, i);

		ui::ObjAcc GaugeImgAcc = MainLayAcc[IMG_gauge$(i)];

		if (GfMenuGameObjAdapter* Adapter = GfMenuGameObjAdapter::CreateFromPartyBlade(GaugeImgAcc, GfMenuGameObjAdapterMode_Num_BladeChangeRecast, 0, i, true, true))
		{
			Adapter->SetNumberInterpolateMode(0.25f);

			GaugeImgAcc.StartAnimation("start", true);
		}

		AddNumberEventCondition(MainLayAcc, GaugeImgAcc, COND_ID_RECAST_READY, i, 1.0f);

		ui::ObjAcc PneumaGaugeImgAcc = MainLayAcc[IMG_gauge_homuri$(i)];

		if (GfMenuGameObjAdapter* Adapter = GfMenuGameObjAdapter::CreateFromPartyBlade(PneumaGaugeImgAcc, GfMenuGameObjAdapterMode_Num_BladeAwakeningRemaining, 0, i, true, true))
		{
			Adapter->SetNumberReverseMode(true);

			PneumaGaugeImgAcc.SetGaugeMode(ui::ImageGaugeMode_Up);
		}

		GfMenuObjUtil::CreateSyncPlugin(MainLayAcc[LAY_blade_gauge$(i)], MainLayAcc[LAY_blade$(i)], ui::ObjSyncFlag_PositionCenter);
	}

	CreateListener<DriverSoloListener>(this, RootAcc[LAY_dr_solo]);

	MainLayAcc.SetScaleAnchor(ui::ObjScaleAnchor_LeftBottom);
	RootAcc[LAY_dr_solo].SetScaleAnchor(ui::ObjScaleAnchor_LeftBottom);

	GfMenuObj::Initialize();
}

void GfMenuObjBladeChange::Update()
{
	RootAcc.SetAlpha(1.0f);

	if (GfGameManager::IsBattleChallengeInstalled())
	{
		Sequence.Update();
	}
}

void GfMenuObjBladeChange::UpdateFace(uint32 InIndex)
{
	ui::ObjAcc FaceImgAcc = RootAcc[IMG_face$(InIndex)];

	if (SlotFlags[InIndex].Test(GfMenuObjBladeChangeSlotFlag_RecastReady)
		or (not bChainAttack and SlotFlags[InIndex].Test(GfMenuObjBladeChangeSlotFlag_Current)))
	{
		FaceImgAcc.SetColorMul("select");
	}
	else
	{
		FaceImgAcc.SetColorMul("gray");
	}
}

void GfMenuObjBladeChange::BladeListener::ReceiveEvent(const ui::ObjEvent& InEvent, ui::ObjHandle InObjHandle)
{
	ui::ObjAcc MainLayAcc(InObjHandle);

	switch (InEvent.Type)
	{
		case ui::ObjEvent_Initialize::EventType:
		{
			bCanRally = false;

			break;
		}
		case ui::ObjEvent_ControlEnd::EventType:
		{
			const ui::ObjEvent_ControlEnd& Event = InEvent.As<ui::ObjEvent_ControlEnd>();

			if (Event.Param == GF_PARTY_ACTIVE_MAX)
			{
				TermCallContext(MainLayAcc);
			}

			break;
		}
		case ui::ObjEvent_Condition::EventType:
		{
			const ui::ObjEvent_Condition& Event = InEvent.As<ui::ObjEvent_Condition>();

			if (Event.Id == COND_ID_RECAST_READY)
			{
				ui::ObjAcc GaugeImgAcc = MainLayAcc[IMG_gauge$(Event.Index)];

				if (Event.Result == ui::EventConditionResult_NumberEqual)
				{
					GaugeImgAcc.SetAlpha(0.0f);

					This->SlotFlags[Event.Index].Set(GfMenuObjBladeChangeSlotFlag_RecastReady);

					GfMenuObjUtil::PlaySe(GfMenuSeId_BladeChangeReady);
				}
				else
				{
					GaugeImgAcc.SetAlpha(1.0f);

					This->SlotFlags[Event.Index].Clear(GfMenuObjBladeChangeSlotFlag_RecastReady);
				}

				This->UpdateFace(Event.Index);
			}
			else if (Event.Id == COND_ID_CURRENT)
			{
				ui::ObjAcc BladeLayAcc = MainLayAcc[LAY_blade$(Event.Index)];

				if (Event.Result == ui::EventConditionResult_DispOn)
				{
					This->SlotFlags[Event.Index].Set(GfMenuObjBladeChangeSlotFlag_Current);

					if (not This->bChainAttack)
					{
						BladeLayAcc.SetScale(mm::Vec2::One);

						StartControl(BladeLayAcc, GfMenuControlBuilder()
							.Duration(0.1f)
							.Scale(1.3f)
							.StartDefault());

						ui::ObjAcc FaceImgAcc = MainLayAcc[IMG_face$(Event.Index)];

						FaceImgAcc.SetColorAdd("black");

						StartControl(FaceImgAcc, GfMenuControlBuilder()
							.Duration(0.1f)
							.Curve(ui::CurveType_Triangle)
							.Brightness(1.0f));
					}
				}
				else
				{
					This->SlotFlags[Event.Index].Clear(GfMenuObjBladeChangeSlotFlag_Current);

					StartControl(BladeLayAcc, GfMenuControlBuilder()
						.Duration(0.1f)
						.Scale(1.0f));
				}

				This->UpdateFace(Event.Index);
			}
			else if (Event.Id == COND_ID_COMBO_READY)
			{
				if (Event.Result == ui::EventConditionResult_DispOn and not This->SlotFlags[Event.Index].Test(GfMenuObjBladeChangeSlotFlag_Current))
				{
					ui::ObjAcc FaceMarkImgAcc = MainLayAcc[LAY_face_mark$(Event.Index)];

					if (This->FaceMarkControlHandle)
					{
						SetControlDefault(This->FaceMarkControlHandle);
						StopControl(This->FaceMarkControlHandle);
					}

					FaceMarkImgAcc.SetColorAdd("cyan");

					This->FaceMarkControlHandle = StartControl(FaceMarkImgAcc, GfMenuControlBuilder()
						.Duration(1.0f)
						.ScaleAdd(0.5f)
						.FadeOut()
						.Loop());
				}
			}
			else if (Event.Id == COND_ID_BLADE_CHANGE)
			{
				if (Event.Result == ui::EventConditionResult_NumberChanged)
				{
					SendEvent(MainLayAcc, GfMenuObjEvent_BladeChangeChainAttackChangeBlade(Event.Index), ml::FrameToTime(2.0f));
				}
			}

			break;
		}
		case GfMenuObjEvent_Open::EventType:
		{
			This->OpenControlHandle = StartPresetControl(MainLayAcc, GfMenuPresetControlBuilder()
				.Left()
				.In()
				.EndKeepSlot()
				.Slot(This->OpenControlHandle));

			uint32 GroupCount = 0;

			for (uint32 i = 0; i < GF_PARTY_ACTIVE_MAX; ++i)
			{
				if (GfGameParty::GetDriverId(i))
				{
					GroupCount++;
				}
			}

			bCanRally = GroupCount > 1;

			MainLayAcc[LAY_group_up].SetDisp(bCanRally);
			MainLayAcc[LAY_btl_mode].SetDisp(GfGameManager::IsBattleChallengeInstalled() and GfGameManager::IsEnableAutoBattle());

			if (GfGameManager::IsBattleChallengeInstalled())
			{
				MainLayAcc[TXT_btl_mode$(0)].SetDisp(false);
				MainLayAcc[TXT_btl_mode$(1)].SetDisp(false);

				RefreshBattleMode();
			}

			This->bOpen = true;

			break;
		}
		case GfMenuObjEvent_Close::EventType:
		{
			This->OpenControlHandle = StartPresetControl(MainLayAcc, GfMenuPresetControlBuilder()
				.Left()
				.Out()
				.EndKeepSlot()
				.Slot(This->OpenControlHandle));
			This->bOpen = false;

			break;
		}
		case GfMenuObjEvent_BladeChangePushRally::EventType:
		{
			if (bCanRally)
			{
				StartControl(MainLayAcc[LAY_group_up], GfMenuControlBuilder()
					.Duration(0.4f)
					.Curve(ui::CurveType_Sin180)
					.Scale(1.2f)
					.Brightness(1.0f)
					.StartDefault());
			}

			break;
		}
		case GfMenuObjEvent_BladeChangePush::EventType:
		{
			if (This->bOpen)
			{
				GfMenuObjUtil::PlaySe(GfMenuSeId_BladeChangeExec);
			}

			break;
		}
		case GfMenuObjEvent_BladeChangeSetChainAttack::EventType:
		{
			const GfMenuObjEvent_BladeChangeSetChainAttack& Event = InEvent.As<GfMenuObjEvent_BladeChangeSetChainAttack>();
			float Duration = GfMenuObjUtil::GetMenuParams()->ChainAttackStartTime;

			MainLayAcc.SetScaleAnchor(Event.bEnable ? ui::ObjScaleAnchor_RightBottom : ui::ObjScaleAnchor_LeftBottom);

			if (Event.bEnable)
			{
				for (uint32 i = 0; i < GF_PARTY_ACTIVE_MAX; ++i)
				{
					ui::ObjAcc BladeLayAcc = MainLayAcc[LAY_blade$(i)];

					if (BladeLayAcc.IsDisp())
					{
						MainLayAcc.SetLayout(BladeLayAcc, mm::Str32::Format("chain%02d", i + 1));
					}

					MainLayAcc[IMG_face_bg$(i)].SetAlpha(0.0f);

					StartControl(BladeLayAcc, GfMenuControlBuilder()
						.Duration(Duration)
						.Motion("sample", "fadein")
						.Delay(Duration * i)
						.EventObj(MainLayAcc)
						.EventParam(i + 1));

					BladeLayAcc.SetAlpha(0.0f);

					ui::ObjAcc InfoLayAcc = MainLayAcc[LAY_info$(i)];

					if (InfoLayAcc.IsDisp())
					{
						mm::Recti16 InfoRect = InfoLayAcc.GetRect(false, true);
						mm::Vec2i16 BladePos = BladeLayAcc.GetPosition();

						StartControl(InfoLayAcc, GfMenuControlBuilder()
							.Duration(Duration)
							.Curve(ui::CurveType_Sin90)
							.Pos(BladePos.X - 24 - InfoRect.Size.X, InfoRect.Pos.Y)
							.EndKeepSlot()
							.Delay(Duration * i));
					}
				}

				StartControl(MainLayAcc[LAY_group_up], GfMenuControlBuilder()
					.Duration(Duration)
					.FadeOut());
				StartControl(MainLayAcc[IMG_bg], GfMenuControlBuilder()
					.Duration(Duration)
					.FadeOut());

				This->bChainAttack = true;
			}
			else
			{
				This->bChainAttack = false;

				for (uint32 i = 0; i < GF_PARTY_ACTIVE_MAX; ++i)
				{
					ui::ObjAcc BladeLayAcc = MainLayAcc[LAY_blade$(i)];

					if (BladeLayAcc.IsDisp())
					{
						MainLayAcc.SetLayout(BladeLayAcc, mm::Str32::Format("gauge%02d", i + 1));
					}

					MainLayAcc[IMG_face_bg$(i)].SetAlpha(1.0f);

					This->UpdateFace(i);

					BladeLayAcc.SetScale(mm::Vec2(0.0f, 1.0f));

					float Scale;

					if (This->SlotFlags[i].Test(GfMenuObjBladeChangeSlotFlag_Current))
					{
						Scale = 1.3f;
					}
					else
					{
						Scale = 1.0f;
					}

					StartControl(BladeLayAcc, GfMenuControlBuilder()
						.Duration(Duration)
						.Scale2D(Scale, Scale));

					ui::ObjAcc InfoLayAcc = MainLayAcc[LAY_info$(i)];

					if (InfoLayAcc.IsDisp())
					{
						if (ui::ControlHandle InfoControlHandle = GetControlHandle(InfoLayAcc))
						{
							StartControl(InfoLayAcc, GfMenuControlBuilder()
								.Duration(Duration)
								.Curve(ui::CurveType_Sin90)
								.Undo()
								.Slot(InfoControlHandle));
						}
					}
				}

				StartControl(MainLayAcc[LAY_group_up], GfMenuControlBuilder()
					.Duration(Duration)
					.FadeIn());
				StartControl(MainLayAcc[IMG_bg], GfMenuControlBuilder()
					.Duration(Duration)
					.FadeIn());
			}

			break;
		}
		case GfMenuObjEvent_BladeChangeRefreshBattleMode::EventType:
		{
			ui::ObjAcc BattleModeLayAcc = MainLayAcc[LAY_btl_mode];

			if (BattleModeLayAcc.IsDisp())
			{
				bool bAutoBattle = GfMenuReference::IsAutoBattleMode();
				ui::ObjAcc InTxtAcc = BattleModeLayAcc[TXT_btl_mode$(bAutoBattle ? 1 : 0)];
				ui::ObjAcc OutTxtAcc = BattleModeLayAcc[TXT_btl_mode$(bAutoBattle ? 0 : 1)];

				InTxtAcc.SetDisp(true);

				StartControl(InTxtAcc, GfMenuControlBuilder()
					.Motion("cmn_fade_motion_lr", "fade_in_l")
					.StartDefault()
					.EndDefault());

				if (InTxtAcc.IsDisp())
				{
					OutTxtAcc.SetDisp(true);

					StartControl(OutTxtAcc, GfMenuControlBuilder()
						.Motion("cmn_fade_motion_lr", "fade_out_r")
						.StartDefault()
						.EndDefault()
						.EndHide());
				}

				ui::ObjHandle BaseImgHandle = BattleModeLayAcc[IMG_btl_mode_base];

				This->Sequence.Clear();

				if (bAutoBattle)
				{
					This->Sequence.Animate(BaseImgHandle, "push_auto");
					This->Sequence.Animate(BaseImgHandle, "auto_loop");
				}
				else
				{
					This->Sequence.Animate(BaseImgHandle, "push_manual");
					This->Sequence.Animate(BaseImgHandle, "manual");
				}
			}

			break;
		}
		case GfMenuObjEvent_BladeChangeChainAttackChangeBlade::EventType:
		{
			const GfMenuObjEvent_BladeChangeChainAttackChangeBlade& Event = InEvent.As<GfMenuObjEvent_BladeChangeChainAttackChangeBlade>();

			if (This->bChainAttack)
			{
				ui::ObjAcc BladeLayAcc = MainLayAcc[LAY_blade$(Event.Index)];
				ui::ObjAcc InfoLayAcc = MainLayAcc[LAY_info$(Event.Index)];
				mm::Recti16 InfoRect = InfoLayAcc.GetRect(false, true);
				mm::Vec2i16 BladePos = BladeLayAcc.GetPosition();

				InfoLayAcc.SetPositionX(BladePos.X - 24 - InfoRect.Size.X);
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

void GfMenuObjBladeChange::DriverSoloListener::ReceiveEvent(const ui::ObjEvent& InEvent, ui::ObjHandle InObjHandle)
{
	ui::ObjAcc DriverSoloLayAcc(InObjHandle);

	switch (InEvent.Type)
	{
		case ui::ObjEvent_Initialize::EventType:
		{
			DriverSoloLayAcc.SetDisp(false);

			ControlHandle = ui::ControlHandle();

			break;
		}
		case GfMenuObjEvent_Open::EventType:
		{
			DriverSoloLayAcc.SetDisp(GfGameManager::IsBattleChallengeInstalled() and GfGameManager::IsEnableAutoBattle());

			if (GfGameManager::IsBattleChallengeInstalled())
			{
				DriverSoloLayAcc[TXT_btl_mode_solo$(0)].SetDisp(false);
				DriverSoloLayAcc[TXT_btl_mode_solo$(1)].SetDisp(false);

				RefreshBattleMode();
			}

			ControlHandle = StartPresetControl(DriverSoloLayAcc[LAY_btl_mode_solo], GfMenuPresetControlBuilder()
				.Left()
				.In()
				.EndKeepSlot()
				.Slot(ControlHandle));

			break;
		}
		case GfMenuObjEvent_Close::EventType:
		{
			ControlHandle = StartPresetControl(DriverSoloLayAcc[LAY_btl_mode_solo], GfMenuPresetControlBuilder()
				.Left()
				.Out()
				.EndKeepSlot()
				.Slot(ControlHandle));

			break;
		}
		case GfMenuObjEvent_BladeChangeRefreshBattleMode::EventType:
		{
			bool bAutoBattle = GfMenuReference::IsAutoBattleMode();
			ui::ObjAcc InTxtAcc = DriverSoloLayAcc[TXT_btl_mode_solo$(bAutoBattle ? 1 : 0)];
			ui::ObjAcc OutTxtAcc = DriverSoloLayAcc[TXT_btl_mode_solo$(bAutoBattle ? 0 : 1)];

			InTxtAcc.SetDisp(true);

			StartControl(InTxtAcc, GfMenuControlBuilder()
				.Motion("cmn_fade_motion_lr", "fade_in_l")
				.StartDefault()
				.EndDefault());

			if (InTxtAcc.IsDisp())
			{
				OutTxtAcc.SetDisp(true);

				StartControl(OutTxtAcc, GfMenuControlBuilder()
					.Motion("cmn_fade_motion_lr", "fade_out_r")
					.StartDefault()
					.EndDefault()
					.EndHide());
			}

			ui::ObjHandle BaseImgHandle = DriverSoloLayAcc[IMG_btl_mode_base_solo];

			This->Sequence.Clear();

			if (bAutoBattle)
			{
				This->Sequence.Animate(BaseImgHandle, "push_auto");
				This->Sequence.Animate(BaseImgHandle, "auto_loop");
			}
			else
			{
				This->Sequence.Animate(BaseImgHandle, "push_manual");
				This->Sequence.Animate(BaseImgHandle, "manual");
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
