#pragma once

#include "gf.h"

MM_NAMESPACE(gf)

struct GfPcMoveBrakePacket
{
	mm::Vec3 Velocity = mm::Vec3::Zero;
	const GfPcFieldBrakeParams* Params = nullptr;
};

class GfPcMoveBrakeController : public mm::NoInstance
{
public:
	static void Update(GfPcMoveBrakePacket& InPacket, const fw::UpdateInfo& InUpdateInfo);
};

MM_NAMESPACE_END()
