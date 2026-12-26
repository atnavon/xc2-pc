#pragma once

#include "gf.h"

MM_NAMESPACE(gf)

struct GfPcMoveWaterRisePacket
{
	float Speed = 0.0f;
	bool bBrake = false;
	const GfPcFieldWaterRiseParams* Params = nullptr;
};

class GfPcMoveWaterRiseController : public mm::NoInstance
{
public:
	static void Update(GfPcMoveWaterRisePacket& InPacket, const fw::UpdateInfo& InUpdateInfo);
};

MM_NAMESPACE_END()
