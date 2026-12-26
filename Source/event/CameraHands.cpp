#include "CameraHands.h"

#include "DataManager.h"
#include "FrameManager.h"
#include "PosAxis.h"
#include "SkipManager.h"
#include "TarAxis.h"

event::CameraHands::CameraHands(bool bInFocal)
	: event::CameraBase(bInFocal)
{
}

event::CameraHands::~CameraHands()
{
}

void event::CameraHands::Update(const event::FrameInfo& InFrameInfo)
{
	if (Flags.Test(event::CameraHandsFlag_FollowPos))
	{
		CalcFollowPosition();
	}

	if (PositionAnim.IsActive())
	{
		PositionAnim.Update(InFrameInfo.RenderDeltaFrame);
		Position = PositionAnim.GetValue();
	}

	if (Flags.Test(event::CameraHandsFlag_FollowTarget) or Flags.Test(event::CameraHandsFlag_AngleTarget))
	{
		CalcFollowTarget();
	}

	if (TargetAnim.IsActive())
	{
		TargetAnim.Update(InFrameInfo.RenderDeltaFrame);
		Target = TargetAnim.GetValue();
	}

	if (RollAnim.IsActive())
	{
		RollAnim.Update(InFrameInfo.RenderDeltaFrame);
		Roll = RollAnim.GetValue();
	}

	if (FovAnim.IsActive())
	{
		FovAnim.Update(InFrameInfo.RenderDeltaFrame);
		Fov = FovAnim.GetValue();
	}
}

void event::CameraHands::SetPosition(const event::PosAxis& InPosAxis, event::Curve InCurve)
{
	if (event::SkipManager::Get().IsSkipFast())
	{
		return;
	}

	Position = InPosAxis.CalcPos();

	PositionAnim.Clear();
	PositionAnim.Append(0.0f, Position, event::Curve_LinearClamp);
	PositionAnim.SetTimeCurve(InCurve);

	MovePositions.Clear();
	MovePositions.Add(InPosAxis);
}

void event::CameraHands::MovePosition(const event::PosAxis& InPosAxis, float InDuration, event::Curve InCurve)
{
	if (event::SkipManager::Get().IsSkipFast())
	{
		return;
	}

	PositionAnim.Append(InDuration, InPosAxis.CalcPos(), InCurve);

	MovePositions.Add(InPosAxis);
}

void event::CameraHands::SetFollowPosition(bool bInEnable)
{
	if (bInEnable)
	{
		Flags.Set(event::CameraHandsFlag_FollowPos);
	}
	else
	{
		Flags.Clear(event::CameraHandsFlag_FollowPos);
	}
}

void event::CameraHands::CalcFollowPosition()
{
	for (uint32 i = 0; i < MovePositions.GetSize(); ++i)
	{
		mm::Vec3 Position = event::DataManager::Get().AxisToPosition(MovePositions[i].GetType(), MovePositions[i].GetValue());

		PositionAnim.SetValue(i, Position);
	}
}

void event::CameraHands::SetTarget(const event::TarAxis& InTarAxis, event::Curve InCurve)
{
	if (event::SkipManager::Get().IsSkipFast())
	{
		return;
	}

	Target = InTarAxis.CalcTar(Position);

	TargetAnim.Clear();
	TargetAnim.Append(0.0f, Target, event::Curve_LinearClamp);
	TargetAnim.SetTimeCurve(InCurve);

	MoveTargets.Clear();
	MoveTargets.Add(InTarAxis);

	if (mm::OneOf(InTarAxis.GetType(), event::TarAxisType_Angle, event::TarAxisType_AngleG))
	{
		Flags.Set(event::CameraHandsFlag_AngleTarget);
	}
	else
	{
		Flags.Clear(event::CameraHandsFlag_AngleTarget);
	}
}

void event::CameraHands::MoveTarget(const event::TarAxis& InTarAxis, float InDuration, event::Curve InCurve)
{
	if (event::SkipManager::Get().IsSkipFast())
	{
		return;
	}

	TargetAnim.Append(InDuration, InTarAxis.CalcTar(Position), InCurve);

	MoveTargets.Add(InTarAxis);

	if (mm::OneOf(InTarAxis.GetType(), event::TarAxisType_Angle, event::TarAxisType_AngleG))
	{
		Flags.Set(event::CameraHandsFlag_AngleTarget);
	}
	else
	{
		Flags.Clear(event::CameraHandsFlag_AngleTarget);
	}
}

void event::CameraHands::SetFollowTarget(bool bInEnable)
{
	if (bInEnable)
	{
		Flags.Set(event::CameraHandsFlag_FollowTarget);
	}
	else
	{
		Flags.Clear(event::CameraHandsFlag_FollowTarget);
	}
}

void event::CameraHands::CalcFollowTarget()
{
	for (uint32 i = 0; i < MoveTargets.GetSize(); ++i)
	{
		mm::Vec3 FollowTarget = event::DataManager::Get().AxisToTarget(MoveTargets[i].GetType(), MoveTargets[i].GetValue(), Position);

		TargetAnim.SetValue(i, FollowTarget);
	}
}

void event::CameraHands::SetRoll(float InRoll, event::Curve InCurve)
{
	if (event::SkipManager::Get().IsSkipFast())
	{
		return;
	}

	Roll = InRoll;

	RollAnim.Clear();
	RollAnim.Append(0.0f, Roll, event::Curve_LinearClamp);
	RollAnim.SetTimeCurve(InCurve);

	MoveRolls.Clear();
	MoveRolls.Add(Roll);
}

void event::CameraHands::MoveRoll(float InRoll, float InDuration, event::Curve InCurve)
{
	if (event::SkipManager::Get().IsSkipFast())
	{
		return;
	}

	RollAnim.Append(InDuration, InRoll, InCurve);

	MoveRolls.Add(InRoll);
}

void event::CameraHands::SetFov(float InFov, event::Curve InCurve)
{
	if (event::SkipManager::Get().IsSkipFast())
	{
		return;
	}

	Fov = InFov;

	FovAnim.Clear();
	FovAnim.Append(0.0f, Fov, event::Curve_LinearClamp);
	FovAnim.SetTimeCurve(InCurve);

	MoveFovs.Clear();
	MoveFovs.Add(Fov);
}

void event::CameraHands::MoveFov(float InFov, float InDuration, event::Curve InCurve)
{
	if (event::SkipManager::Get().IsSkipFast())
	{
		return;
	}

	FovAnim.Append(InDuration, InFov, InCurve);

	MoveFovs.Add(InFov);
}
