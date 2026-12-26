#include "GfPcMoveSlideController.h"

#include "GfPcCommon.h"

void GfPcMoveSlideController::Update(GfPcMoveSlidePacket& InPacket, const fw::UpdateInfo& InUpdateInfo)
{
	mm::Vec3 SideSlideDir = mm::Vec3::Normalize(mm::Vec3::Cross(InPacket.SlideDir, mm::Vec3::UnitY));
	mm::Vec3 ForwardSlideDir = mm::Vec3::Normalize(mm::Vec3::Cross(mm::Vec3::UnitY, SideSlideDir));

	CalcAngularVelocity(InPacket, InUpdateInfo.ElapsedGameTime, ForwardSlideDir);
	CalcVelocity(InPacket, InUpdateInfo.ElapsedGameTime, SideSlideDir);
}

void GfPcMoveSlideController::CalcVelocity(GfPcMoveSlidePacket& InPacket, float InDeltaTime, const mm::Vec3& InSideSlideDir)
{
	InPacket.Velocity = InSideSlideDir * (InPacket.Params->SideSpeed * mm::Vec3::Dot(InSideSlideDir, InPacket.InputDir * InPacket.InputStrength));
}

void GfPcMoveSlideController::CalcAngularVelocity(GfPcMoveSlidePacket& InPacket, float InDeltaTime, const mm::Vec3& InForwardSlideDir)
{
	float Angle = mm::Vec3::Angle(InForwardSlideDir, InPacket.FrontDir);
	float Speed = mm::Math::Abs(Angle / InDeltaTime);
	float TargetSpeed = mm::Math::Lerp(InPacket.Params->AngularVelocityMin, InPacket.Params->AngularVelocityMax, Angle / MM_PI);
	float Sign = -mm::Math::Sign(mm::Vec3::Dot(mm::Vec3::Cross(InForwardSlideDir, InPacket.FrontDir), mm::Vec3::UnitY));

	InPacket.AngularVelocity = mm::Math::Min(TargetSpeed, Speed) * Sign;
}
