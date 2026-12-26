#pragma once

#include "gf.h"

MM_NAMESPACE(gf)

struct GfPcMoveJumpPacket
{
	mm::Vec3 Velocity = mm::Vec3::Zero;
	mm::Vec3 InputDir = mm::Vec3::Zero;
	mm::Vec3 FrontDir = mm::Vec3::Zero;
	float AngularVelocity = 0.0f;
	float InputStrength = 0.0f;
	const GfPcFieldJumpParams* Params = nullptr;
};

class GfPcMoveJumpController : public mm::NoInstance
{
public:
	static void Update(GfPcMoveJumpPacket& InPacket, const fw::UpdateInfo& InUpdateInfo);
	static void CalcVelocity(GfPcMoveJumpPacket& InPacket, float InDeltaTime);
	static void CalcAngularVelocity(GfPcMoveJumpPacket& InPacket, float InDeltaTime);
};

MM_NAMESPACE_END()
