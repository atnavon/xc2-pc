#include "GfMenuObjElementalEffect.h"

#include "GfInfo.h"
#include "GfMenuObjUtil.h"
#include "UIO_mnu030_elem_eff.h"

#include "ui/Str.h"

void GfMenuObjElementalEffect::Start(GfMenuCallContext* InCallContext, uint32 InElementalComboId)
{
	if (CheckCallContextStart(InCallContext))
	{
		ui::ObjAcc MainLayAcc(GetAttachedObj(GfMenuCallContextType_ElementalEffect));

		if (MainLayAcc.IsTerm())
		{
			return;
		}

		SendEvent(MainLayAcc, GfMenuObjEvent_ElementalEffectOpen(InElementalComboId));
		StartCallContext(InCallContext, GfMenuCallContextType_ElementalEffect, MainLayAcc);
	}
}

void GfMenuObjElementalEffect::Cancel(GfMenuCallContext* InCallContext)
{
	if (CheckCallContextNext(InCallContext, GfMenuCallContextType_ElementalEffect))
	{
		ui::ObjAcc MainLayAcc(GetAttachedObj(GfMenuCallContextType_ElementalEffect));

		if (MainLayAcc.IsTerm())
		{
			return;
		}

		SendEvent(MainLayAcc, GfMenuObjEvent_Close());
	}
}

GfMenuObjElementalEffect::GfMenuObjElementalEffect(ui::ObjHandle InRootHandle)
	: GfMenuObj(InRootHandle)
	, Sequence(this)
{
}

GfMenuObjElementalEffect::~GfMenuObjElementalEffect()
{
}

void GfMenuObjElementalEffect::Initialize()
{
	ui::ObjAcc MainLayAcc = RootAcc[LAY_main];

	AttachExternalCall(GfMenuCallContextType_ElementalEffect, MainLayAcc);
	CreateListener<MainListener>(this, MainLayAcc);

	MainLayAcc[LAY_combo_name].SetScaleAnchor(ui::ObjScaleAnchor_LeftTop);
	MainLayAcc[LAY_combo_name_eff].SetScaleAnchor(ui::ObjScaleAnchor_LeftTop);

	GfMenuObj::Initialize();
}

void GfMenuObjElementalEffect::Update()
{
	Sequence.Update();
}

bool GfMenuObjElementalEffect::SeqInit()
{
	ui::ObjAcc TopImgAcc = RootAcc[IMG_top];
	ui::ObjAcc BottomImgAcc = RootAcc[IMG_bottom];

	CloseControlHandle = ui::ControlHandle();
	ComboNameRemaining = 0.0f;

	if (TopImgAcc.IsPlayingAnimation())
	{
		TopImgAcc.StopAnimation();
	}

	if (BottomImgAcc.IsPlayingAnimation())
	{
		BottomImgAcc.StopAnimation();
	}

	return true;
}

bool GfMenuObjElementalEffect::SeqOpen()
{
	GfAttribute ComboAttribute = GfMenuObjUtil::GetElementalComboAttribute(ElementalComboId);
	ui::Str ComboName = GfMenuObjUtil::GetElementalComboName(ElementalComboId);
	mm::Str32 ColorName = mm::Str32::Format("elemental%02d", ComboAttribute);

	ui::ObjAcc TopImgAcc = RootAcc[IMG_top];
	ui::ObjAcc BottomImgAcc = RootAcc[IMG_bottom];

	TopImgAcc.SetDisp(true);
	TopImgAcc.StartAnimation("start");
	TopImgAcc.SetColorMul(ColorName);
	BottomImgAcc.SetDisp(true);
	BottomImgAcc.StartAnimation("start");
	BottomImgAcc.SetColorAdd(ColorName);

	ui::ObjAcc ComboNameLayAcc = RootAcc[LAY_combo_name];

	ComboNameLayAcc[TXT_combo_name].SetText(ComboName);
	ComboNameLayAcc[TXT_combo_name_shadow].SetText(ComboName);
	ComboNameLayAcc.SetDisp(true);

	ui::ObjAcc ComboNameEffLayAcc = RootAcc[LAY_combo_name_eff];

	ComboNameEffLayAcc[TXT_combo_name_eff].SetText(ComboName);
	ComboNameEffLayAcc[TXT_combo_name_eff_shadow].SetText(ComboName);
	ComboNameEffLayAcc.SetDisp(false);

	StartControl(ComboNameLayAcc, GfMenuControlBuilder()
		.Motion("cmn_fade_motion_lr", "fade_in_l")
		.EndDefault());

	GfMenuObjUtil::PlaySe(GfMenuSeId_ElementalCombo);

	ComboNameRemaining = 0.0f;

	return true;
}

bool GfMenuObjElementalEffect::SeqComboName()
{
	if (ComboNameRemaining == 0.0f)
	{
		ComboNameRemaining = 37.0f;

		return false;
	}

	ComboNameRemaining -= ml::TimeToFrame(GfInfo::GetFrameTime());

	if (ComboNameRemaining > 0.0f)
	{
		return false;
	}

	StartControl(RootAcc[LAY_combo_name_eff], GfMenuControlBuilder()
		.Motion("cmn_fade_motion_zoom", "fade_out")
		.EndDefault()
		.EndHide());

	return true;
}

bool GfMenuObjElementalEffect::SeqLoop()
{
	ui::ObjAcc TopImgAcc = RootAcc[IMG_top];
	ui::ObjAcc BottomImgAcc = RootAcc[IMG_bottom];

	if (TopImgAcc.IsPlayingAnimation())
	{
		return false;
	}

	if (BottomImgAcc.IsPlayingAnimation())
	{
		return false;
	}

	TopImgAcc.StartAnimation("loop");
	BottomImgAcc.StartAnimation("loop");

	CloseControlHandle = ui::ControlHandle();

	return true;
}

bool GfMenuObjElementalEffect::SeqClose()
{
	ui::ObjAcc TopImgAcc = RootAcc[IMG_top];
	ui::ObjAcc BottomImgAcc = RootAcc[IMG_bottom];

	if (not CloseControlHandle)
	{
		TopImgAcc.SetDisp(true);
		TopImgAcc.StartAnimation("end");
		BottomImgAcc.SetDisp(true);
		BottomImgAcc.StartAnimation("end");

		CloseControlHandle = StartControl(RootAcc[LAY_combo_name], GfMenuControlBuilder()
			.Motion("cmn_fade_motion_lr", "fade_out_l")
			.EndDefault()
			.EndHide());

		return false;
	}

	if (TopImgAcc.IsPlayingAnimation())
	{
		return false;
	}

	if (BottomImgAcc.IsPlayingAnimation())
	{
		return false;
	}

	if (IsControlBusy(CloseControlHandle))
	{
		return false;
	}

	CloseControlHandle = ui::ControlHandle();

	TopImgAcc.SetDisp(false);
	BottomImgAcc.SetDisp(false);

	TermCallContext(RootAcc[LAY_main]);

	return true;
}

void GfMenuObjElementalEffect::MainListener::ReceiveEvent(const ui::ObjEvent& InEvent, ui::ObjHandle InObjHandle)
{
	ui::ObjAcc MainLayAcc(InObjHandle);

	switch (InEvent.Type)
	{
		case ui::ObjEvent_Initialize::EventType:
		{
			MainLayAcc.SetDisp(false);

			break;
		}
		case GfMenuObjEvent_ElementalEffectOpen::EventType:
		{
			const GfMenuObjEvent_ElementalEffectOpen& Event = InEvent.As<GfMenuObjEvent_ElementalEffectOpen>();

			MainLayAcc.SetDisp(true);

			This->ElementalComboId = Event.ElementalComboId;

			This->Sequence.Clear();
			This->Sequence.Call(&GfMenuObjElementalEffect::SeqInit);
			This->Sequence.Call(&GfMenuObjElementalEffect::SeqOpen);
			This->Sequence.Call(&GfMenuObjElementalEffect::SeqComboName);
			This->Sequence.Call(&GfMenuObjElementalEffect::SeqLoop);

			break;
		}
		case GfMenuObjEvent_Close::EventType:
		{
			This->Sequence.Clear();
			This->Sequence.Call(&GfMenuObjElementalEffect::SeqClose);

			break;
		}
		default:
		{
			GfMenuObjListener::ReceiveEvent(InEvent, InObjHandle);

			break;
		}
	}
}
