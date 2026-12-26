#include "GfMenuObjMainMenuBackground.h"

#include "GfFieldTime.h"
#include "GfMenuObjUtil.h"
#include "GfMenuObjWorldMap.h"
#include "UIO_mnu077_main_menu_bg.h"

#include "ui/ObjAcc.h"
#include "ui/SelectObjList.h"

struct GfMainMenuBackgroundDecoration
{
	ui::Name ObjName;
	uint32 MapId;
};

static constexpr GfMainMenuBackgroundDecoration Decorations[] =
{
	{ IMG_bg_far, 0 },
	{ IMG_bg_symbol$01, 0 },
	{ IMG_bg_symbol$02, GfMapId_Liberalitas },
	{ IMG_bg_symbol$03, GfMapId_Arcadia },
	{ IMG_bg_symbol$04, GfMapId_Arcadia },
	{ IMG_bg_symbol$06, GfMapId_Invidia },
	{ IMG_bg_symbol$07, GfMapId_Superbia },
	{ IMG_bg_cloud$12, 0 },
	{ IMG_bg_symbol$08, GfMapId_Luxuria },
	{ IMG_bg_symbol$09, GfMapId_Gula },
	{ IMG_bg_symbol$10, GfMapId_Avaritia },
	{ IMG_bg_symbol$11, 0 },
	{ IMG_bg_cloud$11, 0 },
};

void GfMenuObjMainMenuBackground::Move(ui::ObjHandle InObjHandle, const GfMainMenuBackgroundMoveParams& InParams)
{
	ui::ObjAcc MainLayAcc(GetAttachedObj(GfMenuCallContextType_MainMenuBackground));

	if (MainLayAcc.IsTerm())
	{
		return;
	}

	SendEvent(MainLayAcc, GfMenuObjEvent_MainMenuBackgroundMove(InParams.Index, InParams.Count, InParams.Time, InObjHandle));
}

GfMenuObjMainMenuBackground::GfMenuObjMainMenuBackground(ui::ObjHandle InRootHandle)
	: GfMenuObj(InRootHandle)
{
}

GfMenuObjMainMenuBackground::~GfMenuObjMainMenuBackground()
{
}

void GfMenuObjMainMenuBackground::Initialize()
{
	ui::ObjAcc MainLayAcc = RootAcc[LAY_main];

	CreateListener<MainListener>(this, MainLayAcc);
	AttachExternalCall(GfMenuCallContextType_MainMenuBackground, MainLayAcc);

	GfMenuObj::Initialize();

	ItemLayObjList <<= ui::SelectObjList::Create(MM_TAG_CALL(), GfMem_Program);
	ItemLayObjList->PickupObj(RootAcc[LAY_bg2], LAY_bg2$);

	ItemImgObjList <<= ui::SelectObjList::Create(MM_TAG_CALL(), GfMem_Program);

	for (const GfMainMenuBackgroundDecoration& Decoration : Decorations)
	{
		ItemImgObjList->AddObj(RootAcc[Decoration.ObjName]);
	}

	UpdateTheme();
}

void GfMenuObjMainMenuBackground::Update()
{
	UpdateTheme();

	for (uint32 i = 0; i < ItemImgObjList->GetSize(); ++i)
	{
		ui::ObjAcc DecorationImgAcc(ItemImgObjList->GetObj(i));

		if (not DecorationImgAcc.IsStreaming())
		{
			DecorationImgAcc.SetAlpha(1.0f);
			DecorationImgAcc.StartAnimationIndex(1);

			ItemImgObjList->RemoveObj(DecorationImgAcc);

			--i;
		}
	}
}

void GfMenuObjMainMenuBackground::UpdateTheme()
{
	uint32 NewThemeIndex;

	switch (GfFieldTime::GetTimeRange())
	{
		case GfTimeRange_Dawn:
		case GfTimeRange_Morning:
		case GfTimeRange_Noontime:
			NewThemeIndex = 1;
			break;
		case GfTimeRange_Afternoon:
		case GfTimeRange_Evening:
			NewThemeIndex = 2;
			break;
		default:
			NewThemeIndex = 3;
			break;
	}

	if (ThemeIndex != NewThemeIndex)
	{
		ThemeIndex = NewThemeIndex;

		for (uint32 i = 0; i < ItemImgObjList->GetSize(); ++i)
		{
			ui::ObjAcc ItemImgAcc(ItemImgObjList->GetObj(i));

			if (Decorations[i].MapId)
			{
				ItemImgAcc.SetDisp(GfMenuObjWorldMap::IsDisplayMap(Decorations[i].MapId));
			}

			ItemImgAcc.SetImageIndex(ThemeIndex);
		}
	}
}

void GfMenuObjMainMenuBackground::MainListener::ReceiveEvent(const ui::ObjEvent& InEvent, ui::ObjHandle InObjHandle)
{
	ui::ObjAcc MainLayAcc(InObjHandle);

	switch (InEvent.Type)
	{
		case ui::ObjEvent_Initialize::EventType:
		{
			MainLayAcc.SetDisp(true);

			break;
		}
		case ui::ObjEvent_ControlEnd::EventType:
		{
			const ui::ObjEvent_ControlEnd& Event = InEvent.As<ui::ObjEvent_ControlEnd>();

			if (Event.Param == 1)
			{
				if (This->MoveCallObjHandle)
				{
					AddResultCallContext(This->MoveCallObjHandle, 1);

					This->MoveCallObjHandle = ui::ObjHandle();
				}
			}

			break;
		}
		case GfMenuObjEvent_Open::EventType:
		{
			MainLayAcc.SetDisp(true);

			break;
		}
		case GfMenuObjEvent_Close::EventType:
		{
			MainLayAcc.SetDisp(false);

			break;
		}
		case GfMenuObjEvent_MainMenuBackgroundMove::EventType:
		{
			const GfMenuObjEvent_MainMenuBackgroundMove& Event = InEvent.As<GfMenuObjEvent_MainMenuBackgroundMove>();

			This->MoveCallObjHandle = Event.ObjHandle;

			int16 ScreenWidth = ui::Util::GetScreenSize().X;

			for (uint32 i = 0; i < This->ItemLayObjList->GetSize(); ++i)
			{
				ui::ObjAcc ItemLayAcc(This->ItemLayObjList->GetObj(i));
				mm::Vec2i16 ItemSize = ItemLayAcc.GetSize(true);

				GfMenuControlBuilder ControlBuilder;

				ControlBuilder.Pos(-((ItemSize.X - ScreenWidth) / (Event.Count - 1) * Event.Index), 0);
				ControlBuilder.Duration(Event.Time);
				ControlBuilder.Curve(ui::CurveType_Sin90);

				if (i == 0)
				{
					ControlBuilder.EventObj(MainLayAcc);
					ControlBuilder.EventParam(1);
				}

				StartControl(ItemLayAcc, ControlBuilder);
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
