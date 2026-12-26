#include "GfPcMoveJumpBackController.h"

#include "GfPcCommon.h"

void GfPcMoveJumpBackController::Update(GfPcMoveJumpBackPacket& InPacket, const fw::UpdateInfo& InUpdateInfo)
{
	float Speed = mm::Vec3::Dot(InPacket.Velocity, InPacket.FrontDir);
	float TargetSpeed = -InPacket.Params->SpeedMax * InPacket.InputStrength;

	InPacket.Velocity = InPacket.FrontDir * mm::Math::Max(Speed - (InPacket.Params->Acceleration * InUpdateInfo.ElapsedGameTime), TargetSpeed);
}
