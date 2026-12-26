#include "ControlCursorColor.h"

#include "ObjAcc.h"
#include "SelectObjList.h"

ui::ControlCursorColor* ui::ControlCursorColor::Create(const mm::CallInfo& InCallInfo, ui::ObjHandle InObjHandle, const ui::ControlCursorColorParams& InParams, ui::SelectObjList* InObjList)
{
	if (not InObjList)
	{
		return nullptr;
	}

	ui::ControlCursorColor* Cursor = mm::New<ui::ControlCursorColor>(mm::AllocHandle(ui::Mem_Proc, InCallInfo), InObjHandle);

	if (not Cursor)
	{
		return nullptr;
	}

	Cursor->SelectObjList = InObjList;
	Cursor->Params = InParams;
	Cursor->SelectIndex = InObjList->GetIndex();

	return Cursor;
}

ui::ControlCursorColor::ControlCursorColor(ui::ObjHandle InObjHandle)
	: ui::ControlObj(InObjHandle)
{
}

ui::ControlCursorColor::~ControlCursorColor()
{
}

void ui::ControlCursorColor::Update(float InDeltaTime)
{
	if (not SelectObjList->GetSize())
	{
		return;
	}

	uint32 ListIndex = SelectObjList->GetIndex();

	if (SelectIndex != ListIndex)
	{
		SelectIndex = ListIndex;
	}
}

bool ui::ControlCursorColor::InputChange(int32 InIndex)
{
	if (InIndex == NO_INDEX or not SelectObjList->GetSize())
	{
		return false;
	}

	SelectObjList->SetIndex(InIndex);

	for (uint32 i = 0; i < SelectObjList->GetSize(); ++i)
	{
		ui::ObjAcc ObjAcc(SelectObjList->GetObj(i));

		if (Params.DispObjNameList)
		{
			ui::ObjAcc DispObjAcc = ObjAcc[Params.DispObjNameList(i)];

			DispObjAcc.SetDisp(i == InIndex);
		}

		if (Params.ColorObjNameList)
		{
			ui::ObjAcc ColorObjAcc = ObjAcc[Params.ColorObjNameList(i)];

			ColorObjAcc.SetColor(i == InIndex ? Params.SelectColorName : Params.UnselectColorName);
		}
	}

	return true;
}

void ui::ControlCursorColor::Open(int32 InIndex)
{
	SelectIndex = InIndex;
	SelectObjList->SetIndex(InIndex);
}

void ui::ControlCursorColor::SetIndex(int32 InIndex)
{
	SelectObjList->SetIndex(InIndex);
}

void ui::ControlCursorColor::SetDisp(bool bInEnable)
{
	uint32 NewIndex;

	if (bInEnable)
	{
		NewIndex = SelectObjList->GetIndex();
	}
	else
	{
		NewIndex = SelectObjList->GetSize() + 1;
	}

	InputChange(NewIndex);
}

ui::SelectObjList* ui::ControlCursorColor::GetSelectObjList()
{
	return SelectObjList;
}
