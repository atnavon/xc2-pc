#include "GfMenuObjEnvironmentInfo.h"

#include "GfMenuFlags.h"
#include "GfMenuGameAdapter.h"
#include "UIO_mnu040_environmentinfo.h"

#include "ui/ObjAcc.h"

void GfMenuObjEnvironmentInfo::Open()
{
	ui::ObjAcc MainLayAcc(GetAttachedObj(GfMenuCallContextType_EnvironmentInfo));

	if (MainLayAcc.IsTerm())
	{
		return;
	}

	SendEvent(MainLayAcc, GfMenuObjEvent_Open());
}

void GfMenuObjEnvironmentInfo::Close()
{
	ui::ObjAcc MainLayAcc(GetAttachedObj(GfMenuCallContextType_EnvironmentInfo));

	if (MainLayAcc.IsTerm())
	{
		return;
	}

	SendEvent(MainLayAcc, GfMenuObjEvent_Close());
}

void GfMenuObjEnvironmentInfo::Enable()
{
	ui::ObjAcc MainLayAcc(GetAttachedObj(GfMenuCallContextType_EnvironmentInfo));

	if (MainLayAcc.IsTerm())
	{
		return;
	}

	SendEvent(MainLayAcc, GfMenuObjEvent_EnvironmentInfoEnable());

	GfMenuFlags::Set(GfMenuFlag1_EnvironmentInfoDisable, false);
}

void GfMenuObjEnvironmentInfo::Disable()
{
	ui::ObjAcc MainLayAcc(GetAttachedObj(GfMenuCallContextType_EnvironmentInfo));

	if (MainLayAcc.IsTerm())
	{
		return;
	}

	SendEvent(MainLayAcc, GfMenuObjEvent_EnvironmentInfoDisable());

	GfMenuFlags::Set(GfMenuFlag1_EnvironmentInfoDisable, true);
}

void GfMenuObjEnvironmentInfo::SetupAdapters(ui::ObjAcc InMainLayAcc)
{
	CreateAdapter(InMainLayAcc[IMG_weather_icon], GfMenuGameAdapterMode_Img_WeatherIcon);
	CreateAdapter(InMainLayAcc[IMG_cloud], GfMenuGameAdapterMode_Img_CloudIcon);
	CreateAdapter(InMainLayAcc[TXT_time], GfMenuGameAdapterMode_Time_FieldTime);
	CreateAdapter(InMainLayAcc[TXT_location], GfMenuGameAdapterMode_Text_LocationName);
	CreateAdapter(InMainLayAcc[IMG_timezone], GfMenuGameAdapterMode_Img_TimeZoneIcon);
}

void GfMenuObjEnvironmentInfo::CreateAdapter(ui::ObjAcc InLayAcc, GfMenuGameAdapterMode InType)
{
	if (InLayAcc)
	{
		GfMenuGameAdapter* Adapter = GfMenuGameAdapter::Create(InLayAcc, InType, true);

		InLayAcc.SetDisp(Adapter != nullptr);
	}
}

GfMenuObjEnvironmentInfo::GfMenuObjEnvironmentInfo(ui::ObjHandle InRootHandle)
	: GfMenuObj(InRootHandle)
{
}

GfMenuObjEnvironmentInfo::~GfMenuObjEnvironmentInfo()
{
}

void GfMenuObjEnvironmentInfo::Initialize()
{
	ui::ObjAcc MainLayAcc = RootAcc[LAY_main];

	CreateListener<MainListener>(this, MainLayAcc);
	AttachExternalCall(GfMenuCallContextType_EnvironmentInfo, MainLayAcc);
	SetupAdapters(MainLayAcc);

	MainLayAcc.SetScaleAnchor(ui::ObjScaleAnchor_RightTop);

	GfMenuObj::Initialize();
}

void GfMenuObjEnvironmentInfo::MainListener::ReceiveEvent(const ui::ObjEvent& InEvent, ui::ObjHandle InObjHandle)
{
	ui::ObjAcc MainLayAcc(InObjHandle);

	switch (InEvent.Type)
	{
		case ui::ObjEvent_Initialize::EventType:
		{
			MainLayAcc.SetDisp(false);

			bOpen = false;
			bEnable = true;
			ControlHandle = ui::ControlHandle();

			break;
		}
		case GfMenuObjEvent_Open::EventType:
		{
			bEnable = not GfMenuFlags::Get(GfMenuFlag1_EnvironmentInfoDisable);

			if (bEnable and not bOpen)
			{
				ControlHandle = StartPresetControl(MainLayAcc, GfMenuPresetControlBuilder()
					.Right()
					.In()
					.EndKeepSlot()
					.Slot(ControlHandle));
				bOpen = true;
			}

			break;
		}
		case GfMenuObjEvent_Close::EventType:
		{
			if (bOpen)
			{
				ControlHandle = StartPresetControl(MainLayAcc, GfMenuPresetControlBuilder()
					.Right()
					.Out()
					.EndKeepSlot()
					.Slot(ControlHandle));
				bOpen = false;
			}

			break;
		}
		case GfMenuObjEvent_EnvironmentInfoEnable::EventType:
		{
			bEnable = true;

			break;
		}
		case GfMenuObjEvent_EnvironmentInfoDisable::EventType:
		{
			bEnable = false;

			break;
		}
		default:
		{
			GfMenuObjListener::ReceiveEvent(InEvent, InObjHandle);

			break;
		}
	}
}
