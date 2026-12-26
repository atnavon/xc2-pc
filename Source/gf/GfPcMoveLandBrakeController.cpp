#include "GfPcMoveLandBrakeController.h"

#include "GfPcCommon.h"

void GfPcMoveLandBrakeController::Update(GfPcMoveLandBrakePacket& InPacket, const fw::UpdateInfo& InUpdateInfo)
{
	float Speed = mm::Vec3::Length(InPacket.Velocity);
	float TargetSpeed = mm::Math::Lerp(InPacket.Params->SpeedMin, InPacket.Params->SpeedMax, mm::Math::Max(mm::Vec3::Dot(InPacket.FrontDir, InPacket.InputVec), 0.0f));

	InPacket.Velocity = InPacket.FrontDir * mm::Math::Min(Speed, TargetSpeed);
}
