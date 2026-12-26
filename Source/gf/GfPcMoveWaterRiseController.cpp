#include "GfPcMoveWaterRiseController.h"

#include "GfPcCommon.h"

void GfPcMoveWaterRiseController::Update(GfPcMoveWaterRisePacket& InPacket, const fw::UpdateInfo& InUpdateInfo)
{
	if (InPacket.bBrake)
	{
		float Sign = mm::Math::Sign(InPacket.Speed);
		float TargetSpeed = (InPacket.Speed * Sign) - (InUpdateInfo.ElapsedGameTime * InPacket.Params->Brake);

		InPacket.Speed = mm::Math::Max(TargetSpeed, InPacket.Params->SpeedMin) * Sign;
	}
	else
	{
		float TargetSpeed = InPacket.Speed + (InUpdateInfo.ElapsedGameTime * InPacket.Params->Acceleration);

		InPacket.Speed = mm::Math::Min(TargetSpeed, InPacket.Params->SpeedMax);
	}
}
