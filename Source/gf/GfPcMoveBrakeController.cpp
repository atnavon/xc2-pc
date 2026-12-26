#include "GfPcMoveBrakeController.h"

#include "GfPcCommon.h"

void GfPcMoveBrakeController::Update(GfPcMoveBrakePacket& InPacket, const fw::UpdateInfo& InUpdateInfo)
{
	float Speed = mm::Vec3::Length(InPacket.Velocity);
	float TargetSpeed = mm::Math::Max(Speed - (InPacket.Params->Brake * InUpdateInfo.ElapsedGameTime), 0.0f);

	if (not mm::Vec3::IsNearlyZero(InPacket.Velocity))
	{
		InPacket.Velocity = mm::Vec3::Normalize(InPacket.Velocity);
	}

	InPacket.Velocity *= TargetSpeed;
}
