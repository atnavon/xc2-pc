#pragma once

#include "gf.h"

MM_NAMESPACE(gf)

struct GfPcMoveJumpBackPacket
{
	mm::Vec3 Velocity = mm::Vec3::Zero;
	mm::Vec3 FrontDir = mm::Vec3::Zero;
	float InputStrength = 0.0f;
	const GfPcFieldJumpBackParams* Params = nullptr;
};

class GfPcMoveJumpBackController : public mm::NoInstance
{
public:
	static void Update(GfPcMoveJumpBackPacket& InPacket, const fw::UpdateInfo& InUpdateInfo);
};

MM_NAMESPACE_END()
