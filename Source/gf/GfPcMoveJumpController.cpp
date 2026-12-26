#include "GfPcMoveJumpController.h"

#include "GfPcCommon.h"

void GfPcMoveJumpController::Update(GfPcMoveJumpPacket& InPacket, const fw::UpdateInfo& InUpdateInfo)
{
	CalcVelocity(InPacket, InUpdateInfo.ElapsedGameTime);
	CalcAngularVelocity(InPacket, InUpdateInfo.ElapsedGameTime);
}

void GfPcMoveJumpController::CalcVelocity(GfPcMoveJumpPacket& InPacket, float InDeltaTime)
{
	float Speed = mm::Vec3::Length(InPacket.Velocity);
	float TargetSpeed = InPacket.Params->SpeedMax * InPacket.InputStrength;

	if (Speed < TargetSpeed)
	{
		Speed = mm::Math::Min(Speed + InPacket.Params->Acceleration * InDeltaTime, TargetSpeed);
	}
	else if (Speed > TargetSpeed)
	{
		Speed = mm::Math::Max(Speed - InPacket.Params->Acceleration * InDeltaTime, TargetSpeed);
	}

	InPacket.Velocity = InPacket.FrontDir * Speed;
}

void GfPcMoveJumpController::CalcAngularVelocity(GfPcMoveJumpPacket& InPacket, float InDeltaTime)
{
	float Angle = mm::Vec3::Angle(InPacket.FrontDir, InPacket.InputDir);
	float Speed = InPacket.AngularVelocity;
	float TargetSpeed = mm::Math::Abs(Angle / InDeltaTime);

	if (mm::Vec3::Dot(mm::Vec3::Cross(InPacket.InputDir, InPacket.FrontDir), mm::Vec3::UnitY) >= 0.0f)
	{
		TargetSpeed = -TargetSpeed;
	}

	if (Speed < TargetSpeed)
	{
		Speed = Speed + InPacket.Params->AngularAcceleration * InDeltaTime;
	}
	else if (Speed > TargetSpeed)
	{
		Speed = Speed - InPacket.Params->AngularAcceleration * InDeltaTime;
	}

	Speed = mm::Math::Clamp(Speed, -Angle / InDeltaTime, Angle / InDeltaTime);
	Speed = mm::Math::Clamp(Speed, -InPacket.Params->AngularVelocityMax, InPacket.Params->AngularVelocityMax);

	InPacket.AngularVelocity = Speed;
}
