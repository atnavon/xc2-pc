#include "GfPcMoveWaterSinkController.h"

#include "GfPcCommon.h"

void GfPcMoveWaterSinkController::Update(GfPcMoveWaterSinkPacket& InPacket, const fw::UpdateInfo& InUpdateInfo)
{
	float Sign = mm::Math::Sign(InPacket.Speed);
	float TargetSpeed = (InPacket.Speed * Sign) - (InUpdateInfo.ElapsedGameTime * InPacket.Params->Brake);

	InPacket.Speed = mm::Math::Max(TargetSpeed, InPacket.Params->SpeedMin) * Sign;
}
