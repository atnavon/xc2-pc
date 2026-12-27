#include "GfMenuObjActionWindow.h"

#include "GfBdat_MSG_fld_actionwindow.h"
#include "GfDataMenu.h"
#include "GfGameUtil.h"
#include "GfMenuGameAdapter.h"
#include "GfMenuObjUtil.h"
#include "UIO_mnu030_actionwindow.h"

#include "ui/ObjAcc.h"
#include "ui/Str.h"

void GfMenuObjActionWindow::Open(GfObjHandle InObjHandle, ml::PadButton InButton)
{
	ui::ObjAcc MainLayAcc(GetAttachedObj(GfMenuCallContextType_ActionWindow));

	if (MainLayAcc.IsTerm())
	{
		return;
	}

	GfMenuStrHandle TextStrHandle = RegisterString(GfGameUtil::GetActionWindowText(InObjHandle));
	uint32 IconId = GfMenuObjUtil::GetButtonIconId(InButton);

	SendEvent(MainLayAcc, GfMenuObjEvent_ActionWindowOpen(TextStrHandle, GfDataMenu::GetIconImageIndex(IconId)));
}

void GfMenuObjActionWindow::OpenRescue(ml::PadButton InButton)
{
	ui::ObjAcc MainLayAcc(GetAttachedObj(GfMenuCallContextType_ActionWindow));

	if (MainLayAcc.IsTerm())
	{
		return;
	}

	GfMenuStrHandle TextStrHandle = RegisterString(ui::Str(fld_actionwindow, 5));
	uint32 IconId = GfMenuObjUtil::GetButtonIconId(InButton);

	SendEvent(MainLayAcc, GfMenuObjEvent_ActionWindowOpen(TextStrHandle, GfDataMenu::GetIconImageIndex(IconId)));
}

void GfMenuObjActionWindow::Close()
{
	ui::ObjAcc MainLayAcc(GetAttachedObj(GfMenuCallContextType_ActionWindow));

	if (MainLayAcc.IsTerm())
	{
		return;
	}

	SendEvent(MainLayAcc, GfMenuObjEvent_ActionWindowClose());
}

void GfMenuObjActionWindow::Disp(bool bInEnable)
{
	ui::ObjAcc RootLayAcc(GetAttachedObj(GfMenuCallContextType_ActionWindowRoot));

	if (RootLayAcc.IsTerm())
	{
		return;
	}

	RootLayAcc.SetDisp(bInEnable);
}

GfMenuObjActionWindow::GfMenuObjActionWindow(ui::ObjHandle InRootHandle)
	: GfMenuObj(InRootHandle)
{
}

GfMenuObjActionWindow::~GfMenuObjActionWindow()
{
}

void GfMenuObjActionWindow::Initialize()
{
	AttachExternalCall(GfMenuCallContextType_ActionWindowRoot, RootAcc);

	if (ui::ObjAcc MainLayAcc = RootAcc[LAY_main])
	{
		AttachExternalCall(GfMenuCallContextType_ActionWindow, MainLayAcc);
		CreateListener<MainListener>(this, MainLayAcc);
	}

	GfMenuGameAdapter::Create(RootAcc[LAY_contents], GfMenuGameAdapterMode_Disp_Access, true);

	RootAcc[LAY_main].SetScaleAnchor(ui::ObjScaleAnchor_Bottom);

	GfMenuObj::Initialize();
}

void GfMenuObjActionWindow::MainListener::ReceiveEvent(const ui::ObjEvent& InEvent, ui::ObjHandle InObjHandle)
{
	ui::ObjAcc MainLayAcc(InObjHandle);

	switch (InEvent.Type)
	{
		case ui::ObjEvent_Initialize::EventType:
		{
			MainLayAcc.SetDisp(false);

			break;
		}
		case GfMenuObjEvent_ActionWindowOpen::EventType:
		{
			const GfMenuObjEvent_ActionWindowOpen& Event = InEvent.As<GfMenuObjEvent_ActionWindowOpen>();

			SetText(MainLayAcc[TXT_content], Event.StrHandle);

			if (Event.ImageIndex != NO_INDEX)
			{
				ui::ObjAcc ButtonImgAcc = MainLayAcc[IMG_btn];

				ButtonImgAcc.SetImageIndex(Event.ImageIndex);
				ButtonImgAcc.SetDisp(true);
			}

			MainLayAcc.SetDisp(true);

			break;
		}
		case GfMenuObjEvent_ActionWindowClose::EventType:
		{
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
