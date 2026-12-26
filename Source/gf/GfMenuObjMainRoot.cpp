#include "GfMenuObjMainRoot.h"

#include "GfMenuFullscreen.h"
#include "UIO_mnu010_mainroot.h"

#include "ui/ObjAcc.h"

void GfMenuObjMainRoot::SetFsMenuId(uint32 InFsMenuId)
{
	RegisterFSLayerParam(GfMenuFullscreen::GetScreenLayerId(GfMenuFullscreenType_MainRoot), InFsMenuId);
}

GfMenuObjMainRoot::GfMenuObjMainRoot(ui::ObjHandle InRootHandle)
	: GfMenuObj(InRootHandle)
{
}

GfMenuObjMainRoot::~GfMenuObjMainRoot()
{
}

void GfMenuObjMainRoot::Initialize()
{
	ui::ObjAcc MainLayAcc = RootAcc[LAY_main];

	CreateListener<MainListener>(this, MainLayAcc);

	uint32 FsMenuId = GfFSMenuId_Default;

	PopFSLayerParam(LayerId, FsMenuId);
	ChangeFSLayer(MainLayAcc, 1, GetFSMenuLayerId(FsMenuId), true);

	MainLayAcc[IMG_bg_black].SetDisp(true);

	SetFSShadowLayer(LayerId, true);
	DisableInput(MainLayAcc);

	GfMenuObj::Initialize();
}

void GfMenuObjMainRoot::MainListener::ReceiveEvent(const ui::ObjEvent& InEvent, ui::ObjHandle InObjHandle)
{
	ui::ObjAcc MainLayAcc(InObjHandle);

	switch (InEvent.Type)
	{
		case ui::ObjEvent_InputAction::EventType:
		{
			const ui::ObjEvent_InputAction& Event = InEvent.As<ui::ObjEvent_InputAction>();

			if (Event.Action == ui::InputActionType_Close)
			{
				CloseFSLayer(MainLayAcc, true, true);
			}

			break;
		}
		case GfMenuObjEvent_FullscreenSubLayerClosed::EventType:
		{
			CloseFSLayer(MainLayAcc, true, true);

			break;
		}
		default:
		{
			GfMenuObjListener::ReceiveEvent(InEvent, InObjHandle);

			break;
		}
	}
}
