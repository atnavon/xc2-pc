#include "ControlCursorSelect.h"

#include "ObjAcc.h"
#include "ObjEventListener.h"
#include "SelectObjList.h"

ui::ControlCursorSelect* ui::ControlCursorSelect::Create(const mm::CallInfo& InCallInfo, ui::ObjHandle InObjHandle, const ui::ControlCursorSelectParams& InParams, ui::SelectObjList* InObjList)
{
	if (not InObjList)
	{
		return nullptr;
	}

	ui::ControlCursorSelect* Cursor = mm::New<ui::ControlCursorSelect>(mm::AllocHandle(ui::Mem_Proc, InCallInfo), InObjHandle);

	if (not Cursor)
	{
		return nullptr;
	}

	Cursor->SelectObjList = InObjList;
	Cursor->Params = InParams;
	Cursor->SelectIndex = InObjList->GetIndex();
	Cursor->UpdateSelect(false);

	if (InParams.IdleAnimationName)
	{
		ui::ObjAcc ControlObjAcc(InObjHandle);

		ControlObjAcc.StartAnimation(InParams.IdleAnimationName);
	}

	return Cursor;
}

ui::ControlCursorSelect::ControlCursorSelect(ui::ObjHandle InObjHandle)
	: ui::ControlObj(InObjHandle)
{
}

ui::ControlCursorSelect::~ControlCursorSelect()
{
}

void ui::ControlCursorSelect::Update(float InDeltaTime)
{
	if (SelectObjList->GetSize() == 0)
	{
		return;
	}

	ui::ObjAcc CursorObjAcc(ObjHandle);
	uint32 ListIndex = SelectObjList->GetIndex();

	if (SelectIndex != ListIndex)
	{
		UpdateSelect(true);

		SendEvent(ui::ObjEvent_ControlCursorSelectMoveStart(EventControlId, ListIndex, SelectIndex));
		SelectIndex = ListIndex;

		if (Params.MoveDuration == 0.0f)
		{
			SendEvent(ui::ObjEvent_ControlCursorSelectMoveEnd(EventControlId, ListIndex));
		}
		else
		{
			if (Params.MoveAnimationName)
			{
				CursorObjAcc.StartAnimation(Params.MoveAnimationName);
			}
		}
	}

	if (CursorPosControl.IsBusy())
	{
		CursorPosControl.Update(InDeltaTime);
		CursorPos.X = mm::Math::Trunc(CursorPosControl.GetValue(0));
		CursorPos.Y = mm::Math::Trunc(CursorPosControl.GetValue(1));

		if (not CursorPosControl.IsBusy())
		{
			SendEvent(ui::ObjEvent_ControlCursorSelectMoveEnd(EventControlId, ListIndex));

			if (Params.IdleAnimationName)
			{
				CursorObjAcc.StartAnimation(Params.IdleAnimationName);
			}
		}
	}

	CursorObjAcc.SetPosition(CursorPos);

	ui::ObjAcc SelectObjAcc(SelectObjList->GetObj(SelectObjList->GetIndex()));

	if (SelectObjAcc)
	{
		UpdateSelect(false);

		if (Params.Type == ui::ControlCursorSelectType_Fit)
		{
			UpdateFit(CursorObjAcc, SelectObjAcc);
		}
	}
}

bool ui::ControlCursorSelect::InputChange(int32 InIndex)
{
	ui::ObjAcc CursorObjAcc(ObjHandle);

	if (not CursorObjAcc)
	{
		return false;
	}

	if (InIndex == NO_INDEX or not SelectObjList->GetSize())
	{
		CursorObjAcc.SetDisp(false);

		return false;
	}

	SelectObjList->SetIndex(InIndex);

	if (bDisp)
	{
		CursorObjAcc.SetDisp(true);
	}

	return true;
}

void ui::ControlCursorSelect::Open(int32 InIndex)
{
	SelectIndex = InIndex;
	SelectObjList->SetIndex(InIndex);

	UpdateSelect(false);
}

void ui::ControlCursorSelect::SetIndex(int32 InIndex)
{
	SelectObjList->SetIndex(InIndex);
}

void ui::ControlCursorSelect::UpdateSelect(bool bInMove)
{
	if (not ObjHandle)
	{
		return;
	}

	if (not SelectObjList->GetSize())
	{
		return;
	}

	ui::ObjAcc CursorObjAcc(ObjHandle);
	ui::ObjAcc SelectObjAcc(SelectObjList->GetObj(SelectObjList->GetIndex()));
	mm::Vec2i16 PrevCursorPos = CursorObjAcc.GetPosition();
	mm::Vec2i16 TargetCursorPos;

	if (Params.Type == ui::ControlCursorSelectType_Fit)
	{
		UpdateFit(CursorObjAcc, SelectObjAcc);

		ui::Util::DockObj(CursorObjAcc, SelectObjAcc, ui::DockMode_Center, Params.bDockAbsolute);

		TargetCursorPos = CursorObjAcc.GetPosition();
	}
	else
	{
		ui::DockMode DockMode = ui::DockMode_Center;

		switch (Params.Type)
		{
			case ui::ControlCursorSelectType_Center:
				DockMode = ui::DockMode_Center;
				break;
			case ui::ControlCursorSelectType_Left:
				DockMode = ui::DockMode_Left;
				break;
			case ui::ControlCursorSelectType_Right:
				DockMode = ui::DockMode_Right;
				break;
			case ui::ControlCursorSelectType_Bottom:
				DockMode = ui::DockMode_Bottom;
				break;
			case ui::ControlCursorSelectType_Top:
				DockMode = ui::DockMode_Top;
				break;
		}

		ui::Util::DockObj(CursorObjAcc, SelectObjAcc, DockMode, Params.bDockAbsolute);

		TargetCursorPos = CursorObjAcc.GetPosition();
		TargetCursorPos += Params.Offset;
	}

	CursorObjAcc.SetPosition(PrevCursorPos);

	if (Params.bNoMoveX)
	{
		TargetCursorPos.X = PrevCursorPos.X;
	}

	if (Params.bNoMoveY)
	{
		TargetCursorPos.Y = PrevCursorPos.Y;
	}

	if (bInMove and Params.MoveDuration != 0.0f)
	{
		CursorPosControl.SetRange(0, CursorPos.X, TargetCursorPos.X);
		CursorPosControl.SetRange(1, CursorPos.Y, TargetCursorPos.Y);
		CursorPosControl.Start(Params.MoveDuration, 1.0f, false, Params.MoveCurveType);
	}
	else
	{
		CursorPos = TargetCursorPos;
	}
}

void ui::ControlCursorSelect::UpdateFit(ui::ObjAcc InCursorObjAcc, ui::ObjAcc InSelectObjAcc)
{
	mm::Vec2i16 CursorSize = InCursorObjAcc.GetSize(false);
	mm::Vec2i16 SelectSize = InSelectObjAcc.GetSize(true);

	InCursorObjAcc.SetScale(mm::Vec2(SelectSize + (Params.Offset * 2)) / CursorSize);
}

void ui::ControlCursorSelect::SetDisp(bool bInEnable)
{
	ui::ObjAcc CursorObjAcc(ObjHandle);

	if (not CursorObjAcc)
	{
		return;
	}

	CursorObjAcc.SetDisp(bInEnable);

	bDisp = bInEnable;
}

void ui::ControlCursorSelect::SetAlpha(float InAlpha)
{
	ui::ObjAcc CursorObjAcc(ObjHandle);

	if (not CursorObjAcc)
	{
		return;
	}

	CursorObjAcc.SetAlpha(InAlpha);
}

ui::SelectObjList* ui::ControlCursorSelect::GetSelectObjList()
{
	return SelectObjList;
}
