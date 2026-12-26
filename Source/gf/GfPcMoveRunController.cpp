#include "GfPcMoveRunController.h"

#include "GfPcCommon.h"

void GfPcMoveRunController::Enter(GfPcMoveRunPacket& InPacket, bool bInKeepVelocity)
{
	float Speed;

	if (bInKeepVelocity)
	{
		Speed = mm::Math::Lerp(InPacket.Params->SpeedMin, InPacket.Params->SpeedMax * InPacket.SpeedFactor, InPacket.InputStrength);
	}
	else
	{
		Speed = InPacket.Params->SpeedMin;
	}

	InPacket.Velocity = InPacket.FrontDir * Speed;
}

void GfPcMoveRunController::Update(GfPcMoveRunPacket& InPacket, const fw::UpdateInfo& InUpdateInfo)
{
	CalcAngularVelocity(InPacket, InUpdateInfo.ElapsedGameTime);

	InPacket.FrontDir = mm::Quat::Rotate(mm::Quat::Yaw(InPacket.AngularVelocity * InUpdateInfo.ElapsedGameTime), InPacket.FrontDir);

	CalcVelocity(InPacket, InUpdateInfo.ElapsedGameTime);
}

void GfPcMoveRunController::CalcVelocity(GfPcMoveRunPacket& InPacket, float InDeltaTime)
{
	float Speed = mm::Vec3::Length(InPacket.Velocity);
	float TargetSpeed = mm::Math::Lerp(InPacket.Params->SpeedMin, (InPacket.Params->SpeedMax * InPacket.SpeedFactor) + InPacket.AddMaxSpeed, InPacket.InputStrength);

	if (Speed < TargetSpeed)
	{
		Speed = mm::Math::Min(Speed + InPacket.Params->Acceleration * InDeltaTime, TargetSpeed);
	}
	else if (Speed > TargetSpeed)
	{
		Speed = mm::Math::Max(Speed - InPacket.Params->Braking * InDeltaTime, TargetSpeed);
	}

	InPacket.Velocity = InPacket.FrontDir * Speed;
}

void GfPcMoveRunController::CalcAngularVelocity(GfPcMoveRunPacket& InPacket, float InDeltaTime)
{
	float Angle = mm::Vec3::Angle(InPacket.FrontDir, InPacket.InputDir);
	float Speed = mm::Math::Abs(Angle / InDeltaTime);
	float TargetSpeed = mm::Math::Lerp(InPacket.Params->AngularVelocityMin, InPacket.Params->AngularVelocityMax, Angle / MM_PI);
	float Sign = -mm::Math::Sign(mm::Vec3::Dot(mm::Vec3::Cross(InPacket.InputDir, InPacket.FrontDir), mm::Vec3::UnitY));

	InPacket.AngularVelocity = mm::Math::Min(TargetSpeed, Speed) * Sign;
}
