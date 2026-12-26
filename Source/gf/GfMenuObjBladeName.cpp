#include "GfMenuObjBladeName.h"

#include "GfDataBlade.h"
#include "GfMenuCharDataAdapter.h"
#include "GfMenuObjUtil.h"
#include "GfMenuReference.h"
#include "UIO_mnu055_blade_name.h"

#include "ui/ObjAcc.h"

void GfMenuObjBladeName::Open(GfMenuCallContext* InCallContext)
{
	if (CheckCallContextStart(InCallContext))
	{
		ui::ObjAcc MainLayAcc(GetAttachedObj(GfMenuCallContextType_BladeName));

		if (MainLayAcc.IsTerm())
		{
			return;
		}

		SendEvent(MainLayAcc, GfMenuObjEvent_Open());
		StartCallContext(InCallContext, GfMenuCallContextType_BladeName, MainLayAcc);
	}
}

void GfMenuObjBladeName::Close()
{
	ui::ObjAcc MainLayAcc(GetAttachedObj(GfMenuCallContextType_BladeName));

	if (MainLayAcc.IsTerm())
	{
		return;
	}

	SendEvent(MainLayAcc, GfMenuObjEvent_Close());
}

GfMenuObjBladeName::GfMenuObjBladeName(ui::ObjHandle InRootHandle)
	: GfMenuObj(InRootHandle)
	, Sequence(this)
{
}

GfMenuObjBladeName::~GfMenuObjBladeName()
{
}

void GfMenuObjBladeName::Initialize()
{
	ui::ObjAcc MainLayAcc = RootAcc[LAY_main];

	AttachExternalCall(GfMenuCallContextType_BladeName, MainLayAcc);
	CreateListener<MainListener>(this, MainLayAcc);

	GfMenuCharDataAdapter::CreateFromReferenceBlade(MainLayAcc[TXT_bl_name], GfMenuCharDataAdapterMode_Text_Name, 0, false);
	GfMenuCharDataAdapter::CreateFromReferenceBlade(MainLayAcc[TXT_bl_name_shadow], GfMenuCharDataAdapterMode_Text_Name, 0, false);

	GfMenuObj::Initialize();
}

void GfMenuObjBladeName::Update()
{
	Sequence.Update();
}

bool GfMenuObjBladeName::SeqStart()
{
	ui::ObjAcc MainLayAcc = RootAcc[LAY_main];
	uint32 BladeId = GfMenuReference::GetBlade(0);

	if (not BladeId)
	{
		TermCallContext(MainLayAcc);

		return true;
	}

	if (GfDataBlade::IsRareBlade(BladeId))
	{
		Sequence.Call(&GfMenuObjBladeName::SeqAppearRare);
		Sequence.Wait(25);
	}
	else
	{
		Sequence.Call(&GfMenuObjBladeName::SeqAppearNormal);
	}

	Sequence.Call(&GfMenuObjBladeName::SeqAppearWait);

	MainLayAcc.SetDisp(true);

	return true;
}

bool GfMenuObjBladeName::SeqAppearRare()
{
	ui::ObjAcc NameImgAcc = RootAcc[IMG_bl_name_base];

	NameImgAcc.SetDisp(true);
	NameImgAcc.StartAnimation("rare");

	StartControl(RootAcc[TXT_bl_name], GfMenuControlBuilder()
		.Motion("cmn_fade_motion_zoom", "fade_in")
		.EndDefault()
		.EndHide());
	StartControl(RootAcc[TXT_bl_name_shadow], GfMenuControlBuilder()
		.Motion("cmn_fade_motion_zoom", "fade_in")
		.EndDefault()
		.EndHide());

	return true;
}

bool GfMenuObjBladeName::SeqAppearNormal()
{
	ui::ObjAcc NameImgAcc = RootAcc[IMG_bl_name_base];

	NameImgAcc.SetDisp(true);
	NameImgAcc.StartAnimation("common");

	return true;
}

bool GfMenuObjBladeName::SeqAppearWait()
{
	ui::ObjAcc NameImgAcc = RootAcc[IMG_bl_name_base];

	if (NameImgAcc.IsPlayingAnimation())
	{
		return false;
	}

	Sequence.Wait(30);
	Sequence.Call(&GfMenuObjBladeName::SeqLeave);

	return true;
}

bool GfMenuObjBladeName::SeqLeave()
{
	ui::ObjAcc MainLayAcc = RootAcc[LAY_main];

	if (bLeaving)
	{
		if (IsControlBusy(MainLayAcc))
		{
			return false;
		}

		bLeaving = false;

		RootAcc[IMG_bl_name_base].SetDisp(false);
		MainLayAcc.SetDisp(false);

		TermCallContext(MainLayAcc);

		return true;
	}
	else
	{
		StartControl(RootAcc, GfMenuControlBuilder()
			.Duration(0.2f)
			.FadeOut()
			.EndDefault()
			.EndHide());

		bLeaving = true;

		return false;
	}
}

void GfMenuObjBladeName::MainListener::ReceiveEvent(const ui::ObjEvent& InEvent, ui::ObjHandle InObjHandle)
{
	ui::ObjAcc MainLayAcc(InObjHandle);

	switch (InEvent.Type)
	{
		case ui::ObjEvent_Initialize::EventType:
		{
			MainLayAcc.SetDisp(false);

			break;
		}
		case GfMenuObjEvent_Open::EventType:
		{
			This->Sequence.Clear();
			This->Sequence.Call(&GfMenuObjBladeName::SeqStart);

			break;
		}
		case GfMenuObjEvent_Close::EventType:
		{
			This->Sequence.Clear();

			ui::ObjAcc NameImgAcc = MainLayAcc[IMG_bl_name_base];

			NameImgAcc.StopAnimation();
			NameImgAcc.SetDisp(false);

			ui::ObjAcc NameTxtAcc = MainLayAcc[TXT_bl_name];
			ui::ObjAcc NameShadowTxtAcc = MainLayAcc[TXT_bl_name_shadow];

			StopControl(NameTxtAcc);
			StopControl(NameShadowTxtAcc);

			NameTxtAcc.SetDisp(false);
			NameShadowTxtAcc.SetDisp(false);

			StopControl(MainLayAcc);

			MainLayAcc.SetDisp(false);

			break;
		}
		default:
		{
			GfMenuObjListener::ReceiveEvent(InEvent, InObjHandle);

			break;
		}
	}
}
