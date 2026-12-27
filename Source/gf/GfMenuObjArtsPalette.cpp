#include "GfMenuObjArtsPalette.h"

#include "GfMenuAdapter.h"
#include "GfMenuBattleAdapter.h"
#include "GfMenuCharDataAdapter.h"
#include "GfMenuManager.h"
#include "GfMenuObjBladeArtsGauge.h"
#include "GfMenuObjBladeChange.h"
#include "GfMenuObjUtil.h"
#include "GfMenuReference.h"
#include "UIO_mnu004_palette.h"

#include "ui/EventCondition.h"
#include "ui/ObjAcc.h"
#include "ui/ObjPluginColor.h"
#include "ui/ObjPluginFit.h"

static constexpr uint32 COND_ID_RECAST_TIME = 0;
static constexpr uint32 COND_ID_RECAST_DISP = 1;
static constexpr uint32 COND_ID_ELEM_RANGE = 2;

void GfMenuObjArtsPalette::Open()
{
	ui::ObjAcc MainLayAcc(GetAttachedObj(GfMenuCallContextType_ArtsPalette));

	if (MainLayAcc.IsTerm())
	{
		return;
	}

	SendEvent(MainLayAcc, GfMenuObjEvent_ArtsPaletteOpen());
}

void GfMenuObjArtsPalette::Close()
{
	ui::ObjAcc MainLayAcc(GetAttachedObj(GfMenuCallContextType_ArtsPalette));

	if (MainLayAcc.IsTerm())
	{
		return;
	}

	SendEvent(MainLayAcc, GfMenuObjEvent_ArtsPaletteClose());
}

void GfMenuObjArtsPalette::Push(uint32 InIndex)
{
	ui::ObjAcc MainLayAcc(GetAttachedObj(GfMenuCallContextType_ArtsPalette));

	if (MainLayAcc.IsTerm())
	{
		return;
	}

	SendEvent(MainLayAcc, GfMenuObjEvent_ArtsPalettePush(InIndex));
}

void GfMenuObjArtsPalette::PushReverse(uint32 InIndex)
{
	ui::ObjAcc MainLayAcc(GetAttachedObj(GfMenuCallContextType_ArtsPalette));

	if (MainLayAcc.IsTerm())
	{
		return;
	}

	SendEvent(MainLayAcc, GfMenuObjEvent_ArtsPalettePushReverse(InIndex));
}

void GfMenuObjArtsPalette::Reverse(bool bInEnable)
{
	ui::ObjAcc MainLayAcc(GetAttachedObj(GfMenuCallContextType_ArtsPalette));

	if (MainLayAcc.IsTerm())
	{
		return;
	}

	SendEvent(MainLayAcc, GfMenuObjEvent_ArtsPaletteReverse(bInEnable));
}

void GfMenuObjArtsPalette::DispInfo(bool bInEnable)
{
	ui::ObjAcc MainLayAcc(GetAttachedObj(GfMenuCallContextType_ArtsPalette));

	if (MainLayAcc.IsTerm())
	{
		return;
	}

	MainLayAcc[LAY_arts_info].SetDisp(bInEnable);

	GfMenuObjBladeChange::DispInfo(bInEnable);
}

void GfMenuObjArtsPalette::StartChainAttack()
{
	ui::ObjAcc MainLayAcc(GetAttachedObj(GfMenuCallContextType_ArtsPalette));

	if (MainLayAcc.IsTerm())
	{
		return;
	}

	SendEvent(MainLayAcc, GfMenuObjEvent_ArtsPaletteSetChainAttack(true));
}

void GfMenuObjArtsPalette::ExitChainAttack()
{
	ui::ObjAcc MainLayAcc(GetAttachedObj(GfMenuCallContextType_ArtsPalette));

	if (MainLayAcc.IsTerm())
	{
		return;
	}

	SendEvent(MainLayAcc, GfMenuObjEvent_ArtsPaletteSetChainAttack(false));
}

GfMenuObjArtsPalette::GfMenuObjArtsPalette(ui::ObjHandle InRootHandle)
	: GfMenuObj(InRootHandle)
	, Sequence(this)
	, SlotSequence0(this)
	, SlotSequence1(this)
	, SlotSequence2(this)
{
	SlotSequences[0] = &SlotSequence0;
	SlotSequences[1] = &SlotSequence1;
	SlotSequences[2] = &SlotSequence2;
}

GfMenuObjArtsPalette::~GfMenuObjArtsPalette()
{
}

void GfMenuObjArtsPalette::Initialize()
{
	ui::ObjAcc MainLayAcc = RootAcc[LAY_main];

	AttachExternalCall(GfMenuCallContextType_ArtsPalette, MainLayAcc);
	CreateListener<MainListener>(this, MainLayAcc);

	if (GfMenuCharDataAdapter* Adapter = GfMenuCharDataAdapter::CreateFromPartyBlade(MainLayAcc[IMG_elem_icon], GfMenuCharDataAdapterMode_Img_BladeAttrIcon, 0, NO_INDEX, true, false, false))
	{
		Adapter->SetLinkDispObjHandle(MainLayAcc[IMG_elem_eff]);
	}

	GfMenuCharDataAdapter::CreateFromPartyBlade(MainLayAcc[IMG_elem_range_icon], GfMenuCharDataAdapterMode_Img_BladeAttrIcon, 0, NO_INDEX, true, false, false);
	GfMenuBattleAdapter::Create(MainLayAcc[LAY_elem_range_icon], GfMenuBattleAdapterMode_Disp_ArtsRange);

	AddDispEventCondition(MainLayAcc, MainLayAcc[LAY_elem_range_icon], COND_ID_ELEM_RANGE, 0);

	if (GfMenuCharDataAdapter* Adapter = GfMenuCharDataAdapter::CreateFromPartyBlade(MainLayAcc[IMG_elem_eff], GfMenuCharDataAdapterMode_Col_BladeAttrColor, 0, NO_INDEX, true, false, false))
	{
		Adapter->SetColorMode(ui::ObjColorMode_Mul);
		Adapter->SetLinkDispObjHandle(MainLayAcc[LAY_elem_range]);
	}

	if (GfMenuCharDataAdapter* Adapter = GfMenuCharDataAdapter::CreateFromPartyBlade(MainLayAcc[IMG_elem_range], GfMenuCharDataAdapterMode_Col_BladeAttrColor, 0, NO_INDEX, true, false, false))
	{
		Adapter->SetColorMode(ui::ObjColorMode_Add);
	}

	StartControl(MainLayAcc[IMG_elem_eff], GfMenuControlBuilder()
		.Duration(1.5f)
		.Curve(ui::CurveType_Triangle)
		.Scale(0.8f)
		.Loop());

	for (uint32 i = 0; i < GF_DRIVER_ARTS_MAX; ++i)
	{
		ui::ObjAcc RecastImgAcc = MainLayAcc[IMG_recast$(i)];

		if (GfMenuBattleAdapter* Adapter = GfMenuBattleAdapter::Create(RecastImgAcc, GfMenuBattleAdapterMode_Num_ArtsSlotRecast))
		{
			Adapter->SetIndex(i);
			Adapter->SetNumberInterpolateMode(0.25f);

			RecastImgAcc.StartAnimation("start", true);

			AddNumberEventCondition(MainLayAcc, RecastImgAcc, COND_ID_RECAST_TIME, i, 1.0f);
		}

		if (GfMenuBattleAdapter* Adapter = GfMenuBattleAdapter::Create(MainLayAcc[IMG_icon_type$(i)], GfMenuBattleAdapterMode_Img_ArtsSlotIconType))
		{
			Adapter->SetIndex(i);
		}

		if (GfMenuBattleAdapter* Adapter = GfMenuBattleAdapter::Create(MainLayAcc[IMG_icon_enhance$(i)], GfMenuBattleAdapterMode_Img_ArtsSlotIconEnhance))
		{
			Adapter->SetIndex(i);
		}

		if (GfMenuBattleAdapter* Adapter = GfMenuBattleAdapter::Create(MainLayAcc[IMG_icon_react$(i)], GfMenuBattleAdapterMode_Img_ArtsSlotIconReaction))
		{
			Adapter->SetIndex(i);
		}

		if (GfMenuBattleAdapter* Adapter = GfMenuBattleAdapter::Create(MainLayAcc[IMG_icon_range$(i)], GfMenuBattleAdapterMode_Img_ArtsSlotIconRange))
		{
			Adapter->SetIndex(i);
		}

		ui::ObjAcc DisableImgAcc = MainLayAcc[IMG_icon_disable$(i)];

		if (GfMenuBattleAdapter* Adapter = GfMenuBattleAdapter::Create(DisableImgAcc, GfMenuBattleAdapterMode_Disp_ArtsSlotEnable))
		{
			Adapter->SetIndex(i);
			Adapter->SetDispReverseMode(true);

			DisableImgAcc.SetAlpha(0.0f);

			AddDispEventCondition(MainLayAcc, DisableImgAcc, COND_ID_RECAST_DISP, i);
		}

		ui::ObjAcc ArtsInfoLayAcc = MainLayAcc[LAY_arts_info$(i)];

		if (GfMenuBattleAdapter* Adapter = GfMenuBattleAdapter::Create(MainLayAcc[TXT_arts_name$(i)], GfMenuBattleAdapterMode_Text_ArtsSlotName))
		{
			Adapter->SetIndex(i);
			Adapter->SetLinkDispObjHandle(ArtsInfoLayAcc);
		}

		if (GfMenuBattleAdapter* Adapter = GfMenuBattleAdapter::Create(MainLayAcc[TXT_arts_info$(i)], GfMenuBattleAdapterMode_Text_ArtsSlotInfo))
		{
			Adapter->SetIndex(i);
		}

		GfMenuObjUtil::CreateFitPlugin(MainLayAcc[IMG_arts_info_bg$(i)], MainLayAcc[LAY_arts_info_text$(i)], ui::ObjFitFlag_KeepHeight, mm::Vec2i16(48, 0));
	}

	CreateListener<ReverseListener>(this, MainLayAcc[LAY_reverse]);

	MainLayAcc.SetScaleAnchor(ui::ObjScaleAnchor_RightBottom);

	GfMenuObj::Initialize();
}

void GfMenuObjArtsPalette::Update()
{
	for (uint32 i = 0; i < GF_DRIVER_ARTS_MAX; ++i)
	{
		SlotSequences[i]->Update();
	}

	Sequence.Update();
}

ui::ControlHandle GfMenuObjArtsPalette::ControlPaletteDisp(bool bInHide, float InDuration)
{
	ui::ObjAcc PaletteLayAcc = RootAcc[LAY_palette];
	ui::ControlHandle ControlHandle;

	if (bInHide)
	{
		for (uint32 i = 0; i < GF_DRIVER_ARTS_MAX; ++i)
		{
			ControlHandle = StartControl(PaletteLayAcc[LAY_arts_icon$(i)], GfMenuControlBuilder()
				.Duration(InDuration)
				.Scale2D(0.0f, 1.0f)
				.EventParam(8));

			PaletteLayAcc[LAY_arts_st$(i)].SetDisp(false);

			StartControl(PaletteLayAcc[LAY_arts_info$(i)], GfMenuControlBuilder()
				.Duration(InDuration)
				.FadeOut());
		}

		StartControl(PaletteLayAcc[LAY_elem_eff], GfMenuControlBuilder()
			.Duration(InDuration)
			.FadeOut());
		StartControl(PaletteLayAcc[IMG_elem_icon], GfMenuControlBuilder()
			.Duration(InDuration)
			.FadeOut());
		StartControl(PaletteLayAcc[LAY_elem_range], GfMenuControlBuilder()
			.Duration(InDuration)
			.FadeOut());
	}
	else
	{
		for (uint32 i = 0; i < GF_DRIVER_ARTS_MAX; ++i)
		{
			ControlHandle = StartControl(PaletteLayAcc[LAY_arts_icon$(i)], GfMenuControlBuilder()
				.Duration(InDuration)
				.Scale2D(1.0f, 1.0f)
				.EventParam(9));

			PaletteLayAcc[LAY_arts_st$(i)].SetDisp(true);

			StartControl(PaletteLayAcc[LAY_arts_info$(i)], GfMenuControlBuilder()
				.Duration(InDuration)
				.FadeIn());
		}

		StartControl(PaletteLayAcc[LAY_elem_eff], GfMenuControlBuilder()
			.Duration(InDuration)
			.FadeIn());
		StartControl(PaletteLayAcc[IMG_elem_icon], GfMenuControlBuilder()
			.Duration(InDuration)
			.FadeIn());
		StartControl(PaletteLayAcc[LAY_elem_range], GfMenuControlBuilder()
			.Duration(InDuration)
			.FadeIn());
	}

	return ControlHandle;
}

void GfMenuObjArtsPalette::MainListener::ReceiveEvent(const ui::ObjEvent& InEvent, ui::ObjHandle InObjHandle)
{
	ui::ObjAcc MainLayAcc(InObjHandle);

	switch (InEvent.Type)
	{
		case ui::ObjEvent_Initialize::EventType:
		{
			MainLayAcc.SetDisp(false);

			ControlHandle = ui::ControlHandle();
			bOpen = false;
			bDispInfo = true;

			DisableInput(MainLayAcc);

			break;
		}
		case ui::ObjEvent_ControlEnd::EventType:
		{
			const ui::ObjEvent_ControlEnd& Event = InEvent.As<ui::ObjEvent_ControlEnd>();

			if (Event.Param == 1)
			{
				StartControl(MainLayAcc[IMG_elem_range_icon], GfMenuControlBuilder()
					.Motion("mnu004_range_anim_elem", "loop")
					.Loop()
					.StartDefault()
					.EndDefault()
					.EventParam(1)
					.EndDefault());
			}
			else if (Event.Param == 8)
			{
				MainLayAcc[IMG_frame].SetDisp(false);
			}
			else if (Event.Param == 10)
			{
				if (not GfMenuManager::IsBattleState(GfMenuBattleState_Battle))
				{
					for (uint32 i = 0; i < GF_DRIVER_ARTS_MAX; ++i)
					{
						This->SlotFlags[i].Clear(GfMenuArtsPaletteSlotFlag_Select);
					}
				}
			}

			break;
		}
		case ui::ObjEvent_InputAction::EventType:
		{
			const ui::ObjEvent_InputAction& Event = InEvent.As<ui::ObjEvent_InputAction>();

			if (Event.Action == ui::InputActionType_Action1)
			{
				bDispInfo = not bDispInfo;

				GfMenuObjArtsPalette::DispInfo(bDispInfo);
			}

			break;
		}
		case ui::ObjEvent_Condition::EventType:
		{
			const ui::ObjEvent_Condition& Event = InEvent.As<ui::ObjEvent_Condition>();

			if (Event.Id == COND_ID_RECAST_TIME)
			{
				ui::ObjAcc RecastLayAcc = MainLayAcc[LAY_recast$(Event.Index)];
				ui::ObjAcc EffImgAcc = MainLayAcc[IMG_arts_eff$(Event.Index)];

				if (Event.Result == ui::EventConditionResult_NumberEqual)
				{
					GfMenuObjUtil::PlaySe(GfMenuSeId_ArtsReady);

					RecastLayAcc.SetDisp(false);
					EffImgAcc.SetDisp(true);

					This->SlotSequences[Event.Index]->Clear();
					This->SlotSequences[Event.Index]->Animate(EffImgAcc, "standbye");
					This->SlotFlags[Event.Index].Set(GfMenuArtsPaletteSlotFlag_Ready);
				}
				else
				{
					if (This->SlotFlags[Event.Index].Test(GfMenuArtsPaletteSlotFlag_Select))
					{
						EffImgAcc.StartAnimation("select");

						This->SlotFlags[Event.Index].Clear(GfMenuArtsPaletteSlotFlag_Select);
					}
					else
					{
						EffImgAcc.SetDisp(false);
					}

					RecastLayAcc.SetDisp(true);

					This->SlotSequences[Event.Index]->Clear();
					This->SlotFlags[Event.Index].Clear(GfMenuArtsPaletteSlotFlag_Ready);
				}

				ui::ObjAcc IconLayAcc = MainLayAcc[LAY_arts_icon$(Event.Index)];

				if (This->SlotFlags[Event.Index].Test(GfMenuArtsPaletteSlotFlag_Ready) and This->SlotFlags[Event.Index].Test(GfMenuArtsPaletteSlotFlag_Disp))
				{
					IconLayAcc.SetColorMul("white");
				}
				else
				{
					IconLayAcc.SetColorMul("gray");
				}
			}
			else if (Event.Id == COND_ID_RECAST_DISP)
			{
				This->SlotFlags[Event.Index].Set(GfMenuArtsPaletteSlotFlag_Disp, Event.Result == ui::EventConditionResult_DispOn);

				ui::ObjAcc IconLayAcc = MainLayAcc[LAY_arts_icon$(Event.Index)];

				if (This->SlotFlags[Event.Index].Test(GfMenuArtsPaletteSlotFlag_Ready) and This->SlotFlags[Event.Index].Test(GfMenuArtsPaletteSlotFlag_Disp))
				{
					IconLayAcc.SetColorMul("white");
				}
				else
				{
					IconLayAcc.SetColorMul("gray");
				}
			}
			else if (Event.Id == COND_ID_ELEM_RANGE)
			{
				if (Event.Result == ui::EventConditionResult_DispOn)
				{
					This->Sequence.Animate(MainLayAcc[IMG_elem_range], "start");
					This->Sequence.Animate(MainLayAcc[IMG_elem_range], "loop");

					StartControl(MainLayAcc[IMG_elem_range_icon], GfMenuControlBuilder()
						.Motion("mnu004_range_anim_elem", "start")
						.StartDefault()
						.EndDefault()
						.EndKeepSlot()
						.EventObj(MainLayAcc)
						.EventParam(1));
				}
				else
				{
					MainLayAcc[IMG_elem_range].StartAnimation("loop");

					This->Sequence.Clear();

					StopControl(MainLayAcc[IMG_elem_range_icon]);
				}
			}

			break;
		}
		case GfMenuObjEvent_ArtsPaletteOpen::EventType:
		{
			if (GfMenuManager::IsBattleState(GfMenuBattleState_PlayerBattle))
			{
				if (not bOpen)
				{
					ControlHandle = StartPresetControl(MainLayAcc, GfMenuPresetControlBuilder()
						.Right()
						.In()
						.EndKeepSlot()
						.Slot(ControlHandle));
					bOpen = true;

					EnableInput(MainLayAcc);
				}

				ui::ObjAcc ElemRangeImgAcc = MainLayAcc[IMG_elem_range];

				ElemRangeImgAcc.StartAnimation("loop");
				ElemRangeImgAcc.SetDisp(true);

				This->Sequence.Clear();
			}

			break;
		}
		case GfMenuObjEvent_ArtsPaletteClose::EventType:
		{
			if (bOpen)
			{
				ControlHandle = StartPresetControl(MainLayAcc, GfMenuPresetControlBuilder()
					.Right()
					.Out()
					.EndKeepSlot()
					.EventParam(10)
					.Slot(ControlHandle));
				bOpen = false;

				DisableInput(MainLayAcc);

				ui::ObjAcc ElemRangeImgAcc = MainLayAcc[IMG_elem_range];

				ElemRangeImgAcc.StopAnimation();
				ElemRangeImgAcc.SetDisp(false);

				This->Sequence.Clear();
			}

			break;
		}
		case GfMenuObjEvent_ArtsPalettePush::EventType:
		{
			const GfMenuObjEvent_ArtsPalettePush& Event = InEvent.As<GfMenuObjEvent_ArtsPalettePush>();

			if (bOpen)
			{
				if (GfMenuReference::IsArtsPaletteEnable(Event.Index) and GfMenuReference::GetArtsPaletteSlotInfo(Event.Index).RecastRate == 1.0f)
				{
					GfMenuObjUtil::PlaySe(GfMenuSeId_ArtsExec);

					This->SlotFlags[Event.Index].Set(GfMenuArtsPaletteSlotFlag_Select);
				}
				else
				{
					GfMenuObjUtil::PlaySe(GfMenuSeId_ArtsExecFail);
				}
			}

			break;
		}
		case GfMenuObjEvent_ArtsPaletteSetChainAttack::EventType:
		{
			const GfMenuObjEvent_ArtsPaletteSetChainAttack& Event = InEvent.As<GfMenuObjEvent_ArtsPaletteSetChainAttack>();

			This->ControlPaletteDisp(Event.Enable, GfMenuObjUtil::GetMenuParams()->ChainAttackStartTime);

			break;
		}
		case GfMenuObjEvent_ArtsPaletteReverse::EventType:
		{
			const GfMenuObjEvent_ArtsPaletteReverse& Event = InEvent.As<GfMenuObjEvent_ArtsPaletteReverse>();

			HookControlEvent(MainLayAcc, This->ControlPaletteDisp(Event.Enable, 0.1f));

			if (Event.Enable)
			{
				SendEvent(MainLayAcc[LAY_reverse], GfMenuObjEvent_Open());
			}
			else
			{
				MainLayAcc[IMG_frame].SetDisp(true);

				SendEvent(MainLayAcc[LAY_reverse], GfMenuObjEvent_Close());
			}

			GfMenuObjBladeArtsGauge::Reverse(Event.Enable);

			break;
		}
		case GfMenuObjEvent_ArtsPalettePushReverse::EventType:
		{
			SendEvent(MainLayAcc[LAY_reverse], InEvent);

			break;
		}
		default:
		{
			GfMenuObjListener::ReceiveEvent(InEvent, InObjHandle);

			break;
		}
	}
}

void GfMenuObjArtsPalette::ReverseListener::ReceiveEvent(const ui::ObjEvent& InEvent, ui::ObjHandle InObjHandle)
{
	ui::ObjAcc ReverseLayAcc(InObjHandle);

	switch (InEvent.Type)
	{
		case ui::ObjEvent_Initialize::EventType:
		{
			ReverseLayAcc.SetDisp(false);

			ItemCount = ReverseLayAcc.CountChildren(LAY_reverse_icon$);

			for (uint32 i = 0; i < ItemCount; ++i)
			{
				if (GfMenuBattleAdapter* Adapter = GfMenuBattleAdapter::Create(ReverseLayAcc[LAY_reverse_icon$(i)], GfMenuBattleAdapterMode_Col_ReverseIconCol))
				{
					Adapter->SetIndex(i);
				}

				ReverseLayAcc[LAY_reverse_icon$(i)].SetScale(mm::Vec2(0.0f, 1.0f));
			}

			ReverseLayAcc[IMG_reverse_frame].SetColorMul(mm::Col3(0.78f, 1.0f, 0.78f));

			break;
		}
		case ui::ObjEvent_ControlEnd::EventType:
		{
			const ui::ObjEvent_ControlEnd& Event = InEvent.As<ui::ObjEvent_ControlEnd>();

			if (Event.Param == 1)
			{
				ReverseLayAcc[IMG_reverse_frame].SetDisp(true);
			}
			else if (Event.Param == 2)
			{
				ReverseLayAcc.SetDisp(false);
			}

			break;
		}
		case GfMenuObjEvent_Open::EventType:
		{
			ReverseLayAcc.SetDisp(true);

			for (uint32 i = 0; i < ItemCount; ++i)
			{
				StartControl(ReverseLayAcc[LAY_reverse_icon$(i)], GfMenuControlBuilder()
					.Duration(0.1f)
					.Scale2D(1.0f, 1.0f)
					.StartDefault()
					.EventObj(ReverseLayAcc)
					.EventParam(1));
			}

			break;
		}
		case GfMenuObjEvent_Close::EventType:
		{
			for (uint32 i = 0; i < ItemCount; ++i)
			{
				StartControl(ReverseLayAcc[LAY_reverse_icon$(i)], GfMenuControlBuilder()
					.Duration(0.1f)
					.Scale2D(0.0f, 1.0f)
					.EventObj(ReverseLayAcc)
					.EventParam(2));
			}

			ReverseLayAcc[IMG_reverse_frame].SetDisp(false);

			break;
		}
		case GfMenuObjEvent_ArtsPalettePushReverse::EventType:
		{
			const GfMenuObjEvent_ArtsPalettePushReverse& Event = InEvent.As<GfMenuObjEvent_ArtsPalettePushReverse>();

			if (GfMenuReference::IsShiftPaletteEnable(Event.Index))
			{
				ReverseLayAcc[IMG_reverse_icon$(Event.Index)].SetColorAdd("black");

				StartControl(ReverseLayAcc[IMG_reverse_icon$(Event.Index)], GfMenuControlBuilder()
					.Duration(0.15f)
					.Curve(ui::CurveType_Sin180)
					.ScaleAdd(0.1f)
					.Brightness(1.0f)
					.StartDefault());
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
