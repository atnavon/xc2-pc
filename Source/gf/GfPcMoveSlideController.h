#pragma once

#include "gf.h"

MM_NAMESPACE(gf)

struct GfPcMoveSlidePacket
{
	mm::Vec3 Velocity = mm::Vec3::Zero;
	mm::Vec3 InputDir = mm::Vec3::Zero;
	mm::Vec3 FrontDir = mm::Vec3::Zero;
	mm::Vec3 SlideDir = mm::Vec3::Zero;
	float AngularVelocity = 0.0f;
	float InputStrength = 0.0f;
	const GfPcFieldSlideMoveParams* Params = nullptr;
};

class GfPcMoveSlideController : public mm::NoInstance
{
public:
	static void Update(GfPcMoveSlidePacket& InPacket, const fw::UpdateInfo& InUpdateInfo);
	static void CalcVelocity(GfPcMoveSlidePacket& InPacket, float InDeltaTime, const mm::Vec3& InSideSlideDir);
	static void CalcAngularVelocity(GfPcMoveSlidePacket& InPacket, float InDeltaTime, const mm::Vec3& InForwardSlideDir);
};

MM_NAMESPACE_END()
