#pragma once

#include "gf.h"

MM_NAMESPACE(gf)

struct GfPcMoveLandBrakePacket
{
	mm::Vec3 Velocity = mm::Vec3::Zero;
	mm::Vec3 InputVec = mm::Vec3::Zero;
	mm::Vec3 FrontDir = mm::Vec3::Zero;
	const GfPcFieldRunParams* Params = nullptr;
};

class GfPcMoveLandBrakeController : public mm::NoInstance
{
public:
	static void Update(GfPcMoveLandBrakePacket& InPacket, const fw::UpdateInfo& InUpdateInfo);
};

MM_NAMESPACE_END()
