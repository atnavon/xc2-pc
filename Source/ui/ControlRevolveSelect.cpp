#include "ControlRevolveSelect.h"

#include "ObjAcc.h"
#include "ObjEventListener.h"
#include "SelectObjList.h"

ui::ControlRevolveSelect* ui::ControlRevolveSelect::Create(const mm::CallInfo& InCallInfo, ui::ObjHandle InObjHandle, const ui::ControlRevolveSelectParams& InParams, ui::SelectObjList* InObjList)
{
	if (not InObjList)
	{
		return nullptr;
	}

	ui::ControlRevolveSelect* Control = mm::New<ui::ControlRevolveSelect>(mm::AllocHandle(ui::Mem_Proc, InCallInfo), InObjHandle);

	if (not Control)
	{
		return nullptr;
	}

	Control->SelectObjList = InObjList;
	Control->Params = InParams;

	Control->Reset();

	if (mm::OneOf(InParams.Type, ui::ControlRevolveSelectType_Vertical, ui::ControlRevolveSelectType_Horizontal))
	{
		Control->StartAngle = 90;
	}
	else if (InParams.Type == ui::ControlRevolveSelectType_Circular)
	{
		Control->StartAngle = InParams.StartAngle;
	}

	return Control;
}

ui::ControlRevolveSelect::ControlRevolveSelect(ui::ObjHandle InObjHandle)
	: ui::ControlObj(InObjHandle)
{
}

ui::ControlRevolveSelect::~ControlRevolveSelect()
{
}

void ui::ControlRevolveSelect::Update(float InDeltaTime)
{
	if (not SelectObjList)
	{
		return;
	}

	int32 Index = SelectObjList->GetIndex();

	if (Index != SelectIndex)
	{
		SetIndex(Index, true);
	}
	else if (AngleControl.IsBusy())
	{
		AngleControl.Update(InDeltaTime);

		if (not AngleControl.IsBusy())
		{
			SendEvent(ui::ObjEvent_ControlRevolveSelectRollEnd(EventControlId));
		}

		Angle = AngleControl.GetValue(0);
	}

	if (CenterControl.IsBusy())
	{
		CenterControl.Update(InDeltaTime);

		if (not CenterControl.IsBusy())
		{
			SendEvent(ui::ObjEvent_ControlRevolveSelectMoveEnd(EventControlId));
		}

		CenterOffset.X = CenterControl.GetValue(0);
		CenterOffset.Y = CenterControl.GetValue(1);
	}

	UpdateObject(Angle, CenterOffset);

	if (Params.Type == ui::ControlRevolveSelectType_Circular)
	{
		ui::ObjAcc RotateObjAcc(RotateObjHandle);

		if (RotateObjAcc)
		{
			RotateObjAcc.SetRotation(mm::Math::DegToRad(Angle));
			RotateObjAcc.SetPositionCenter(CenterOffset + Params.CenterPos);
		}
	}
}

void ui::ControlRevolveSelect::Reset()
{
	int32 Index = SelectObjList->GetIndex();

	if (not SelectObjList->GetSize())
	{
		return;
	}

	if (Index >= 0)
	{
		TargetAngle = -Index * GetAngleStep();
		Angle = TargetAngle;
	}

	SelectIndex = Index;
}

void ui::ControlRevolveSelect::SetIndex(int32 InIndex, bool bInAnimate)
{
	if (not SelectObjList->GetSize())
	{
		return;
	}

	float AngleStep = GetAngleStep();

	if (InIndex >= 0)
	{
		if (bInAnimate and Params.MoveDuration > 0.0f)
		{
			float PrevAngle = Angle;
			float AngleDelta = mm::Math::Fmod(-InIndex * AngleStep - PrevAngle, 360.0f);

			if (AngleDelta > 180.0f)
			{
				AngleDelta -= 360.0f;
			}
			else if (AngleDelta < -180.0f)
			{
				AngleDelta += 360.0f;
			}

			float NextAngle = PrevAngle + AngleDelta;

			TargetAngle = NextAngle;
			AngleControl.SetRange(0, PrevAngle, NextAngle);
			AngleControl.Start(Params.MoveDuration, 1.0f, false, Params.MoveCurveType);

			SendEvent(ui::ObjEvent_ControlRevolveSelectRollStart(EventControlId, Params.MoveDuration, NextAngle, NextAngle - Angle));
		}
		else
		{
			TargetAngle = -InIndex * AngleStep;
			Angle = TargetAngle;
		}
	}

	SelectIndex = InIndex;
}

void ui::ControlRevolveSelect::ResetAngleRange(uint16 InAngleRange)
{
	Params.AngleRange = InAngleRange;
}

void ui::ControlRevolveSelect::MoveCenterOffset(const mm::Vec2i16& InOffset, bool bInAnimate)
{
	if (bInAnimate)
	{
		CenterControl.SetRange(0, CenterOffset.X, InOffset.X);
		CenterControl.SetRange(1, CenterOffset.Y, InOffset.Y);
		CenterControl.Start(Params.CenterMoveDuration, 1.0f, false, Params.CenterMoveCurveType);

		SendEvent(ui::ObjEvent_ControlRevolveSelectMoveStart(EventControlId, Params.CenterMoveDuration, CenterOffset + Params.CenterPos, InOffset + Params.CenterPos));
	}
	else
	{
		CenterOffset = InOffset;
	}
}

bool ui::ControlRevolveSelect::IsMoving() const
{
	return CenterControl.IsBusy();
}

void ui::ControlRevolveSelect::UpdateObject(float InAngle, const mm::Vec2i16& InCenterOffset)
{
	if (not SelectObjList->GetSize())
	{
		return;
	}

	float AngleStep = GetAngleStep();
	float ObjectAngle = StartAngle + InAngle;

	for (uint32 i = 0; i < SelectObjList->GetSize(); ++i)
	{
		ui::ObjAcc ObjAcc(SelectObjList->GetObj(i));

		if (not ObjAcc)
		{
			continue;
		}

		mm::Vec2 Scale = ObjAcc.GetScale();
		float PositionX = InCenterOffset.X + Params.CenterPos.X;
		float PositionY = InCenterOffset.Y + Params.CenterPos.Y;
		float Brightness = 1.0f;

		if (mm::OneOf(Params.Type, ui::ControlRevolveSelectType_Vertical, ui::ControlRevolveSelectType_Horizontal))
		{
			float Sin = mm::Math::Sin(mm::Math::DegToRad(ObjectAngle));
			float Cos = mm::Math::Cos(mm::Math::DegToRad(ObjectAngle));

			if (Params.Type == ui::ControlRevolveSelectType_Horizontal)
			{
				PositionX -= Cos * Params.Radius;
				PositionY += Sin * Params.DepthOffset;
			}
			else
			{
				PositionY -= Cos * Params.Radius;
				PositionX += Sin * Params.DepthOffset;
			}

			float AngleRatio = Params.AngleRange / 360.0f;
			float PriorityRange = SelectObjList->GetSize() / (AngleRatio + AngleRatio) + Params.PriorityOffset;

			ObjAcc.SetPriority(PriorityRange + Sin * PriorityRange);

			float DepthRatio = (1.0f - Sin) * 0.5f;

			Scale.X = 1.0f - DepthRatio * Params.ScaleRatio;
			Scale.Y = Scale.X;

			Brightness -= DepthRatio * Params.Brightness;
		}
		else if (Params.Type == ui::ControlRevolveSelectType_Circular)
		{
			PositionX += mm::Math::Cos(mm::Math::DegToRad(ObjectAngle)) * Params.Radius;
			PositionY -= mm::Math::Sin(mm::Math::DegToRad(ObjectAngle)) * Params.Radius;

			if (ObjAcc.GetHandle() == SelectObjList->GetSelectObj())
			{
				Brightness -= Params.Brightness;
			}
		}

		ObjAcc.SetPositionCenter(mm::Vec2i16(mm::Math::Trunc(PositionX), mm::Math::Trunc(PositionY)));
		ObjAcc.SetScale(Scale);
		ObjAcc.SetColorMul(mm::Col3(Brightness));
		ObjAcc.SetDisp(true);

		ObjectAngle += AngleStep;
	}
}

float ui::ControlRevolveSelect::GetAngleStep() const
{
	float AngleStep = Params.AngleRange;
	uint32 Count = SelectObjList->GetSize();

	if (Count > 1)
	{
		AngleStep /= Params.AngleRange == 360 ? Count : Count - 1;
	}

	return Params.bClockwise ? AngleStep : -AngleStep;
}
