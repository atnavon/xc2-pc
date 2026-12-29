#include "GfMenuObjLocationTelop.h"

#include "GfBdat_MSG_fld_landmark.h"
#include "GfMenuObjUtil.h"
#include "GfMenuTelopOrder.h"
#include "UIO_mnu035_locationtelop2.h"

#include "gmk/ObjLandmark.h"

#include "ui/ObjAcc.h"
#include "ui/Str.h"

static constexpr ui::Name BackgroundNames[] =
{
#ifdef SWITCH2_EDITION
	IMG_bg_landmark,
	IMG_bg_secret,
	IMG_bg_area,
#else
	IMG_bg,
	IMG_bg,
	IMG_bg,
#endif
};

void GfMenuObjLocationTelop::Open(uint32 InTextId, gmk::LandmarkCategory InCategory)
{
	ui::ObjAcc MainLayAcc(GetAttachedObj(GfMenuCallContextType_LocationTelop));

	if (MainLayAcc.IsTerm())
	{
		return;
	}

	GfMenuTelopOrder::Start(GfTelopOrderType_Location, MainLayAcc, GfMenuObjEvent_LocationTelopOpen(InTextId, InCategory));
}

void GfMenuObjLocationTelop::Close()
{
	ui::ObjAcc MainLayAcc(GetAttachedObj(GfMenuCallContextType_LocationTelop));

	if (MainLayAcc.IsTerm())
	{
		return;
	}

	SendEvent(MainLayAcc, GfMenuObjEvent_LocationTelopClose());
}

GfMenuObjLocationTelop::GfMenuObjLocationTelop(ui::ObjHandle InRootHandle)
	: GfMenuObj(InRootHandle)
{
}

GfMenuObjLocationTelop::~GfMenuObjLocationTelop()
{
}

void GfMenuObjLocationTelop::Initialize()
{
	ui::ObjAcc MainLayAcc = RootAcc[LAY_main];

	AttachExternalCall(GfMenuCallContextType_LocationTelop, MainLayAcc);
	CreateListener<MainListener>(this, MainLayAcc);

	GfMenuObj::Initialize();
}

void GfMenuObjLocationTelop::MainListener::ReceiveEvent(const ui::ObjEvent& InEvent, ui::ObjHandle InObjHandle)
{
	ui::ObjAcc MainLayAcc(InObjHandle);

	switch (InEvent.Type)
	{
		case ui::ObjEvent_Initialize::EventType:
		{
			MainLayAcc.SetDisp(false);

			bOpen = false;

			break;
		}
		case ui::ObjEvent_ControlEnd::EventType:
		{
			const ui::ObjEvent_ControlEnd& Event = InEvent.As<ui::ObjEvent_ControlEnd>();

			if (Event.Param == 2)
			{
				MainLayAcc.SetDisp(false);

				GfMenuTelopOrder::Finish(GfTelopOrderType_Location);
			}

			break;
		}
		case ui::ObjEvent_AnimationEnd::EventType:
		{
			StartControl(MainLayAcc, GfMenuControlBuilder()
				.Duration(1.0f)
				.FadeOut()
				.EventParam(2));

			break;
		}
		case GfMenuObjEvent_LocationTelopOpen::EventType:
		{
			const GfMenuObjEvent_LocationTelopOpen& Event = InEvent.As<GfMenuObjEvent_LocationTelopOpen>();

			MainLayAcc.SetDisp(true);

			ui::Str Text(fld_landmark, Event.TextId);

			if (Event.Category == gmk::LandmarkCategory_Area)
			{
				MainLayAcc[TXT_name_area].SetText(Text);
			}
			else
			{
				MainLayAcc[TXT_name_other].SetText(Text);
			}

			MainLayAcc[TXT_index_landmark].SetDisp(Event.Category == gmk::LandmarkCategory_Landmark);
			MainLayAcc[TXT_index_secret].SetDisp(Event.Category == gmk::LandmarkCategory_Secret);
			MainLayAcc[TXT_index_area].SetDisp(Event.Category == gmk::LandmarkCategory_Area);
			MainLayAcc[TXT_name_other].SetDisp(Event.Category != gmk::LandmarkCategory_Area);
			MainLayAcc[TXT_name_area].SetDisp(Event.Category == gmk::LandmarkCategory_Area);

			const char* AnimationName = nullptr;
			GfMenuBgmId JingleId = GfMenuBgmId_None;

			switch (Event.Category)
			{
				case gmk::LandmarkCategory_Landmark:
					AnimationName = "landmark";
					JingleId = GfMenuBgmId_JingleLandmark;
					break;
				case gmk::LandmarkCategory_Secret:
					AnimationName = "secret";
					JingleId = GfMenuBgmId_JingleSecret;
					break;
				case gmk::LandmarkCategory_Area:
					AnimationName = "area";
					JingleId = GfMenuBgmId_JingleArea;
					break;
			}

			for (const ui::Name& BackgroundName : BackgroundNames)
			{
				MainLayAcc[BackgroundName].SetDisp(false);
			}

			ui::ObjAcc BackgroundImgAcc = MainLayAcc[BackgroundNames[Event.Category]];

			BackgroundImgAcc.SetDisp(true);
			BackgroundImgAcc.StartAnimation(AnimationName);

			HookAnimationEvent(MainLayAcc, BackgroundImgAcc, 0);

			StartControl(MainLayAcc[LAY_index], GfMenuControlBuilder()
				.Motion("cmn_fade_motion_lr", "fade_in_r")
				.StartDefault()
				.EventParam(1));
			StartControl(MainLayAcc[LAY_name], GfMenuControlBuilder()
				.Motion("cmn_fade_motion_lr", "fade_in_l")
				.StartDefault()
				.EventParam(1));

			MainLayAcc.SetAlpha(1.0f);

			if (JingleId)
			{
				GfMenuObjUtil::PlayJingle(JingleId);
			}

			bOpen = true;

			break;
		}
		case GfMenuObjEvent_LocationTelopClose::EventType:
		{
			if (bOpen)
			{
				StartControl(MainLayAcc, GfMenuControlBuilder()
					.Duration(0.25f)
					.FadeOut()
					.EventParam(2));

				for (const ui::Name& BackgroundName : BackgroundNames)
				{
					MainLayAcc[BackgroundName].StopAnimation();
				}

				bOpen = false;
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
