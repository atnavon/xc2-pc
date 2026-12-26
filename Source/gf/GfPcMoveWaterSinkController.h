#pragma once

#include "gf.h"

MM_NAMESPACE(gf)

struct GfPcMoveWaterSinkPacket
{
	float Speed = 0.0f;
	const GfPcFieldWaterSinkParams* Params = nullptr;
};

class GfPcMoveWaterSinkController : public mm::NoInstance
{
public:
	static void Update(GfPcMoveWaterSinkPacket& InPacket, const fw::UpdateInfo& InUpdateInfo);
};

MM_NAMESPACE_END()
