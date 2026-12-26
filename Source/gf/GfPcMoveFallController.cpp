#include "GfPcMoveFallController.h"

#include "GfPcCommon.h"

void GfPcMoveFallController::Update(GfPcMoveFallPacket& InPacket, const fw::UpdateInfo& InUpdateInfo)
{
	float TargetSpeed = InPacket.Speed - (InPacket.Params->Acceleration * InUpdateInfo.ElapsedGameTime);

	TargetSpeed = mm::Math::Max(TargetSpeed, -InPacket.Params->SpeedMax);

	InPacket.Speed = TargetSpeed;
}
