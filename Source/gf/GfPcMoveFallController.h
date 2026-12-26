#pragma once

#include "gf.h"

MM_NAMESPACE(gf)

struct GfPcMoveFallPacket
{
	float Speed = 0.0f;
	const GfPcFieldFallDownParams* Params = nullptr;
};

class GfPcMoveFallController : public mm::NoInstance
{
public:
	static void Update(GfPcMoveFallPacket& InPacket, const fw::UpdateInfo& InUpdateInfo);
};

MM_NAMESPACE_END()
