#include "GfMenuObjOpeningTelop.h"

#include "GfMenuManager.h"
#include "UIO_mnu101_opening_telop.h"

#include "ui/ObjAcc.h"
#include "ui/SelectObjList.h"

static constexpr ui::Name LayNames[] =
{
	LAY_center,
	LAY_left,
	LAY_right,
};

static constexpr ui::NameList ImgNameLists[] =
{
	IMG_center$,
	IMG_left$,
	IMG_right$,
};

void GfMenuObjOpeningTelop::OpenCenter(uint32 InImageIndex)
{
	if (GfMenuManager::IsTheaterNoTelop())
	{
		return;
	}

	ui::ObjAcc MainLayAcc(GetAttachedObj(GfMenuCallContextType_OpeningTelop));

	if (MainLayAcc.IsTerm())
	{
		return;
	}

	SendEvent(MainLayAcc, GfMenuObjEvent_OpeningTelopOpen(GfOpeningTelopSide_Center, InImageIndex));
}

void GfMenuObjOpeningTelop::OpenLeft(uint32 InImageIndex)
{
	if (GfMenuManager::IsTheaterNoTelop())
	{
		return;
	}

	ui::ObjAcc MainLayAcc(GetAttachedObj(GfMenuCallContextType_OpeningTelop));

	if (MainLayAcc.IsTerm())
	{
		return;
	}

	SendEvent(MainLayAcc, GfMenuObjEvent_OpeningTelopOpen(GfOpeningTelopSide_Left, InImageIndex));
}

void GfMenuObjOpeningTelop::OpenRight(uint32 InImageIndex)
{
	if (GfMenuManager::IsTheaterNoTelop())
	{
		return;
	}

	ui::ObjAcc MainLayAcc(GetAttachedObj(GfMenuCallContextType_OpeningTelop));

	if (MainLayAcc.IsTerm())
	{
		return;
	}

	SendEvent(MainLayAcc, GfMenuObjEvent_OpeningTelopOpen(GfOpeningTelopSide_Right, InImageIndex));
}

void GfMenuObjOpeningTelop::CloseCenter()
{
	if (GfMenuManager::IsTheaterNoTelop())
	{
		return;
	}

	ui::ObjAcc MainLayAcc(GetAttachedObj(GfMenuCallContextType_OpeningTelop));

	if (MainLayAcc.IsTerm())
	{
		return;
	}

	SendEvent(MainLayAcc, GfMenuObjEvent_OpeningTelopClose(GfOpeningTelopSide_Center));
}

void GfMenuObjOpeningTelop::CloseLeft()
{
	if (GfMenuManager::IsTheaterNoTelop())
	{
		return;
	}

	ui::ObjAcc MainLayAcc(GetAttachedObj(GfMenuCallContextType_OpeningTelop));

	if (MainLayAcc.IsTerm())
	{
		return;
	}

	SendEvent(MainLayAcc, GfMenuObjEvent_OpeningTelopClose(GfOpeningTelopSide_Left));
}

void GfMenuObjOpeningTelop::CloseRight()
{
	if (GfMenuManager::IsTheaterNoTelop())
	{
		return;
	}

	ui::ObjAcc MainLayAcc(GetAttachedObj(GfMenuCallContextType_OpeningTelop));

	if (MainLayAcc.IsTerm())
	{
		return;
	}

	SendEvent(MainLayAcc, GfMenuObjEvent_OpeningTelopClose(GfOpeningTelopSide_Right));
}

GfMenuObjOpeningTelop::GfMenuObjOpeningTelop(ui::ObjHandle InRootHandle)
	: GfMenuObj(InRootHandle)
{
	StreamingObjList <<= ui::SelectObjList::Create(MM_TAG_CALL(), GfMem_Program);
}

GfMenuObjOpeningTelop::~GfMenuObjOpeningTelop()
{
}

void GfMenuObjOpeningTelop::Initialize()
{
	ui::ObjAcc MainLayAcc = RootAcc[LAY_main];

	CreateListener<MainListener>(this, MainLayAcc);
	AttachExternalCall(GfMenuCallContextType_OpeningTelop, MainLayAcc);

	GfMenuObj::Initialize();
}

void GfMenuObjOpeningTelop::Update()
{
	for (uint32 i = 0; i < StreamingObjList->GetSize(); ++i)
	{
		ui::ObjAcc ImgAcc(StreamingObjList->GetObj(i));

		if (not ImgAcc.IsStreaming())
		{
			StartControl(ImgAcc, GfMenuControlBuilder()
				.FadeIn()
				.Duration(0.5f));

			StreamingObjList->RemoveContents(i);

			i--;
		}
	}
}

void GfMenuObjOpeningTelop::MainListener::ReceiveEvent(const ui::ObjEvent& InEvent, ui::ObjHandle InObjHandle)
{
	ui::ObjAcc MainLayAcc(InObjHandle);

	switch (InEvent.Type)
	{
		case ui::ObjEvent_Terminate::EventType:
		{
			MainLayAcc.SetDisp(false);
			MainLayAcc.SetTerm();

			break;
		}
		case ui::ObjEvent_ControlEnd::EventType:
		{
			const ui::ObjEvent_ControlEnd& Event = InEvent.As<ui::ObjEvent_ControlEnd>();

			if (Event.Param != 0)
			{
				uint32 Side = Event.Param - 1;

				for (uint32 i = 0; i < This->LineCounts[Side]; ++i)
				{
					ui::ObjAcc ImgAcc = MainLayAcc[ImgNameLists[Side](i)];

					ImgAcc.SetImageIndex(0);
					ImgAcc.SetDisp(false);
				}

				This->LineCounts[Side] = 0;
			}

			break;
		}
		case GfMenuObjEvent_OpeningTelopOpen::EventType:
		{
			const GfMenuObjEvent_OpeningTelopOpen& Event = InEvent.As<GfMenuObjEvent_OpeningTelopOpen>();
			ui::ObjAcc LayAcc = MainLayAcc[LayNames[Event.Side]];

			StopControl(LayAcc);

			LayAcc.SetDisp(true);
			LayAcc.SetAlpha(1.0f);

			ui::ObjAcc ImgAcc = MainLayAcc[ImgNameLists[Event.Side](This->LineCounts[Event.Side])];

			ImgAcc.SetImageIndex(Event.ImageIndex);

			if (ImgAcc.IsStreaming())
			{
				This->StreamingObjList->AddObj(ImgAcc);
			}

			This->LineCounts[Event.Side]++;

			break;
		}
		case GfMenuObjEvent_OpeningTelopClose::EventType:
		{
			const GfMenuObjEvent_OpeningTelopClose& Event = InEvent.As<GfMenuObjEvent_OpeningTelopClose>();
			ui::ObjAcc LayAcc = MainLayAcc[LayNames[Event.Side]];

			StartControl(LayAcc, GfMenuControlBuilder()
				.FadeOut()
				.Duration(0.5f)
				.EventObj(MainLayAcc)
				.EventParam(Event.Side + 1));

			break;
		}
		default:
		{
			GfMenuObjListener::ReceiveEvent(InEvent, InObjHandle);

			break;
		}
	}
}
