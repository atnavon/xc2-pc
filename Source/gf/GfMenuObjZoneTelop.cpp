#include "GfMenuObjZoneTelop.h"

#include "GfBdat_MSG_menu_zone_telop_ms.h"
#include "GfMenuTelopOrder.h"
#include "UIO_mnu092_zone_telop.h"

#include "ui/Str.h"

void GfMenuObjZoneTelop::Open(GfMenuCallContext* InCallContext, uint32 InTextId)
{
	ui::ObjAcc MainLayAcc(GetAttachedObj(GfMenuCallContextType_ZoneTelop));

	if (MainLayAcc.IsTerm())
	{
		return;
	}

	if (InCallContext)
	{
		StartCallContext(InCallContext, GfMenuCallContextType_ZoneTelop, MainLayAcc);
	}

	GfMenuTelopOrder::Start(GfTelopOrderType_Zone, MainLayAcc, GfMenuObjEvent_ZoneTelopOpen(InTextId));
}

void GfMenuObjZoneTelop::Close(float InFadeDuration)
{
	ui::ObjAcc MainLayAcc(GetAttachedObj(GfMenuCallContextType_ZoneTelop));

	if (MainLayAcc.IsTerm())
	{
		return;
	}

	SendEvent(MainLayAcc, GfMenuObjEvent_ZoneTelopClose(InFadeDuration));
}

GfMenuObjZoneTelop::GfMenuObjZoneTelop(ui::ObjHandle InRootHandle)
	: GfMenuObj(InRootHandle)
	, Sequence(this)
{
}

GfMenuObjZoneTelop::~GfMenuObjZoneTelop()
{
}

void GfMenuObjZoneTelop::Initialize()
{
	ui::ObjAcc MainLayAcc = RootAcc[LAY_main];

	AttachExternalCall(GfMenuCallContextType_ZoneTelop, MainLayAcc);
	CreateListener<MainListener>(this, MainLayAcc);

	GfMenuObj::Initialize();
}

void GfMenuObjZoneTelop::Update()
{
	Sequence.Update();
}

bool GfMenuObjZoneTelop::SeqFadeIn(uint32& InOutState)
{
	ui::ObjAcc MainLayAcc = RootAcc[LAY_main];

	if (InOutState == 0)
	{
		StartControl(MainLayAcc, GfMenuControlBuilder()
			.Duration(FadeDuration)
			.FadeIn());

		InOutState++;

		return false;
	}

	if (IsControlBusy(MainLayAcc))
	{
		return false;
	}

	return true;
}

bool GfMenuObjZoneTelop::SeqFadeOut(uint32& InOutState)
{
	ui::ObjAcc MainLayAcc = RootAcc[LAY_main];

	if (InOutState == 0)
	{
		StartControl(MainLayAcc, GfMenuControlBuilder()
			.Duration(FadeDuration)
			.FadeOut());

		InOutState++;

		return false;
	}

	if (IsControlBusy(MainLayAcc))
	{
		return false;
	}

	TermCallContext(MainLayAcc);

	GfMenuTelopOrder::Finish(GfTelopOrderType_Zone);

	return true;
}

void GfMenuObjZoneTelop::MainListener::ReceiveEvent(const ui::ObjEvent& InEvent, ui::ObjHandle InObjHandle)
{
	ui::ObjAcc MainLayAcc(InObjHandle);

	switch (InEvent.Type)
	{
		case ui::ObjEvent_Initialize::EventType:
		{
			MainLayAcc.SetDisp(false);

			break;
		}
		case ui::ObjEvent_Terminate::EventType:
		{
			TermCallContext(MainLayAcc);

			MainLayAcc.SetTerm();

			break;
		}
		case GfMenuObjEvent_ZoneTelopOpen::EventType:
		{
			const GfMenuObjEvent_ZoneTelopOpen& Event = InEvent.As<GfMenuObjEvent_ZoneTelopOpen>();

			MainLayAcc[TXT_title].SetText(ui::Str(menu_zone_telop_ms, Event.TextId));

			This->FadeDuration = 0.5f;
			This->Sequence.Clear();
			This->Sequence.Call(&GfMenuObjZoneTelop::SeqFadeIn);
			This->Sequence.Wait(120);
			This->Sequence.Call(&GfMenuObjZoneTelop::SeqFadeOut);

			break;
		}
		case GfMenuObjEvent_ZoneTelopClose::EventType:
		{
			const GfMenuObjEvent_ZoneTelopClose& Event = InEvent.As<GfMenuObjEvent_ZoneTelopClose>();

			This->Sequence.Clear();

			if (Event.FadeDuration == 0.0f)
			{
				MainLayAcc.SetDisp(false);

				TermCallContext(MainLayAcc);

				GfMenuTelopOrder::Finish(GfTelopOrderType_Zone);
			}
			else
			{
				This->FadeDuration = Event.FadeDuration;

				This->Sequence.Call(&GfMenuObjZoneTelop::SeqFadeOut);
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
