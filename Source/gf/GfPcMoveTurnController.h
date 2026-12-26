#pragma once

#include "gf.h"

MM_NAMESPACE(gf)

struct GfPcMoveTurnPacket
{
	mm::Vec3 InputDir = mm::Vec3::Zero;
	mm::Vec3 FrontDir = mm::Vec3::Zero;
	float AngularVelocity = 0.0f;
	float Alpha = 0.0f;
	float SpeedFactor = 1.0f;
	float AddMaxSpeed = 0.0f;
	const GfPcFieldTurnParams* Params = nullptr;
};

class GfPcMoveTurnController : public mm::NoInstance
{
public:
	static void Update(GfPcMoveTurnPacket& InPacket, const fw::UpdateInfo& InUpdateInfo);
};

MM_NAMESPACE_END()
