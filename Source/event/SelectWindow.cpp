#include "SelectWindow.h"

#include "SelectManager.h"
#include "TextManager.h"

#include "gf/GfDataMenu.h"
#include "gf/GfDataObjAcc.h"
#include "gf/GfMenuCallContext.h"
#include "gf/GfMenuObjBalloon.h"

event::SelectWindow::SelectWindow()
{
}

event::SelectWindow::~SelectWindow()
{
}

void event::SelectWindow::Clear()
{
	if (CallContext)
	{
		GfMenuObjBalloon::Close(CallContext, true);

		mm::SafeRelease(CallContext);
	}

	Flags.Clear();
}

void event::SelectWindow::Update()
{
	if (Flags.Test(event::SelectWindowFlag_Active))
	{
		GfMenuCallContextResult CallResult;

		if (CallContext->PopResult(CallResult) and CallResult.Value1 == 2)
		{
			Close();

			Result = CallResult.Value2 + 1;
		}
	}
}

void event::SelectWindow::Close()
{
	Clear();
}

int32 event::SelectWindow::GetResult() const
{
	if (Flags.Test(event::SelectWindowFlag_Active))
	{
		return 0;
	}
	else
	{
		return Result;
	}
}

void event::SelectWindow::Open(event::SelectType InType, uint32 InTextId, const uint32* InItemTextIds, uint32 InItemCount, const bdat::Sheet* InTextSheet, GfObjHandle InTalkerGameObjHandle)
{
	if (not InTextId)
	{
		Result = 1;

		return;
	}

	CallContext = GfMenuCallContext::Create(MM_TAG_CALL());

	if (InType == event::SelectType_Normal)
	{
		GfMenuBalloonEventSelectParams Params;

		Params.Text = ui::Str(InTextSheet, InTextId);
		Params.TalkerObjHandle = InTalkerGameObjHandle;
		Params.TalkerOffset = GfDataMenu::GetMenuOffset(1);

		for (uint32 i = 0; i < InItemCount; ++i)
		{
			Params.ItemTexts.Add(ui::Str(InTextSheet, InItemTextIds[i]));
		}

		Params.TalkerName = GfDataObjAcc(InTalkerGameObjHandle).GetName();

		GfMenuObjBalloon::OpenEventSelect(CallContext, Params);
	}
	else if (InType == event::SelectType_Box)
	{
		GfMenuBalloonEventSelectBoxParams Params;

		Params.Text = ui::Str(InTextSheet, InTextId);

		for (uint32 i = 0; i < InItemCount; ++i)
		{
			Params.ItemTexts.Add(ui::Str(InTextSheet, InItemTextIds[i]));
		}

		GfMenuObjBalloon::OpenEventSelectBox(CallContext, Params);
	}

	Flags.Set(event::SelectWindowFlag_Active);
}
