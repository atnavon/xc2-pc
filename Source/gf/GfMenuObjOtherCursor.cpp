#include "GfMenuObjOtherCursor.h"

#include "GfDataMenu.h"
#include "GfGameUtil.h"
#include "GfMenuCommon.h"
#include "GfMenuManager.h"
#include "GfMenuObjUtil.h"
#include "GfMenuPositionAdapter.h"
#include "GfObjAcc.h"
#include "GfObjCommon.h"
#include "UIO_mnu030_fieldtarget_cursor_other.h"

#include "gmk/Obj.h"
#include "gmk/Util.h"

#include "ui/ObjAcc.h"
#include "ui/ObjPluginPosition.h"

void GfMenuObjOtherCursor::Disp(bool bInEnable)
{
	ui::ObjAcc RootAcc(GetAttachedObj(GfMenuCallContextType_OtherCursor));

	if (RootAcc.IsTerm())
	{
		return;
	}

	RootAcc.SetDisp(bInEnable);
}

GfMenuObjOtherCursor::GfMenuObjOtherCursor(ui::ObjHandle InRootHandle)
	: GfMenuObj(InRootHandle)
{
}

GfMenuObjOtherCursor::~GfMenuObjOtherCursor()
{
}

void GfMenuObjOtherCursor::Initialize()
{
	ui::ObjAcc MainLayAcc = RootAcc[LAY_main];

	AttachExternalCall(GfMenuCallContextType_OtherCursor, RootAcc);
	CreateListener<MainListener>(this, MainLayAcc);

	PositionAdapter = GfMenuPositionAdapter::Create(MainLayAcc, GfObjHandle(), nullptr);

	PositionAdapter->SetFractional(true);
	PositionAdapter->SetPositionOffsetMode(ui::ObjPositionOffsetMode_Bottom);

	MainLayAcc.SetScaleAnchor(ui::ObjScaleAnchor_Position);

	GfMenuObj::Initialize();
}

void GfMenuObjOtherCursor::Update()
{
	ui::ObjAcc MainLayAcc = RootAcc[LAY_main];

	if (MainLayAcc.IsTerm())
	{
		return;
	}

	GfObjHandle NewAccessObjHandle = GfMenuManager::GetAccessObjHandle();

	if (AccessObjHandle != NewAccessObjHandle)
	{
		GfObjAcc NewAccessObjAcc(NewAccessObjHandle);

		if (NewAccessObjAcc and NewAccessObjAcc.GetType() != GfObjType_Enemy)
		{
			bool bSymbol = false;

			if (gmk::Obj* GmkObj = gmk::Util::GetBoundGameObj(NewAccessObjHandle))
			{
				switch (GmkObj->GetType())
				{
					case gmk::Type_Collection:
					case gmk::Type_Salvage:
					case gmk::Type_KizunaTalk:
						bSymbol = true;
						break;
				}
			}

			SendEvent(MainLayAcc, GfMenuObjEvent_OtherCursorOpen(bSymbol));

			AccessObjHandle = NewAccessObjHandle;

			GfMenuOffset Offset = GfDataMenu::GetMenuOffset(GfGameUtil::GetUIOffsetId(NewAccessObjHandle));

			PositionAdapter->ChangeReference(NewAccessObjHandle, &Offset);
		}
		else
		{
			SendEvent(MainLayAcc, GfMenuObjEvent_OtherCursorClose());

			AccessObjHandle = NewAccessObjHandle;
		}
	}
}

void GfMenuObjOtherCursor::MainListener::ReceiveEvent(const ui::ObjEvent& InEvent, ui::ObjHandle InObjHandle)
{
	ui::ObjAcc MainLayAcc(InObjHandle);

	switch (InEvent.Type)
	{
		case ui::ObjEvent_Initialize::EventType:
		{
			MainLayAcc.SetDisp(false);

			break;
		}
		case GfMenuObjEvent_OtherCursorOpen::EventType:
		{
			const GfMenuObjEvent_OtherCursorOpen& Event = InEvent.As<GfMenuObjEvent_OtherCursorOpen>();

			if (Event.bSymbol)
			{
				MainLayAcc[IMG_symbol_cursor].StartAnimation("focus_l");
			}
			else
			{
				MainLayAcc[IMG_other_cursor].StartAnimation("focus_s");
			}

			GfMenuObjUtil::PlaySe(GfMenuSeId_Target);

			MainLayAcc[LAY_other_cursor].SetDisp(not Event.bSymbol);
			MainLayAcc[LAY_symbol_cursor].SetDisp(Event.bSymbol);

			MainLayAcc.SetDisp(true);

			break;
		}
		case GfMenuObjEvent_OtherCursorClose::EventType:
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
