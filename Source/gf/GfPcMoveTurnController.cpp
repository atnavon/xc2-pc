#include "GfPcMoveTurnController.h"

#include "GfPcCommon.h"

void GfPcMoveTurnController::Update(GfPcMoveTurnPacket& InPacket, const fw::UpdateInfo& InUpdateInfo)
{
	float Angle = mm::Vec3::Angle(InPacket.FrontDir, InPacket.InputDir);
	float Speed = mm::Math::Abs(Angle / InUpdateInfo.ElapsedGameTime);
	float TargetSpeed = mm::Math::Lerp(InPacket.Params->AngularVelocityMin, InPacket.Params->AngularVelocityMax, Angle / MM_PI);
	float Sign = -mm::Math::Sign(mm::Vec3::Dot(mm::Vec3::Cross(InPacket.InputDir, InPacket.FrontDir), mm::Vec3::UnitY));

	InPacket.AngularVelocity = mm::Math::Min(TargetSpeed, Speed) * Sign;
}
