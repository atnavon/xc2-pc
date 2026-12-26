#pragma once

#include "gf.h"

MM_NAMESPACE(gf)

struct GfPcMoveRunPacket
{
	mm::Vec3 Velocity = mm::Vec3::Zero;
	mm::Vec3 InputDir = mm::Vec3::Zero;
	mm::Vec3 FrontDir = mm::Vec3::Zero;
	float AngularVelocity = 0.0f;
	float InputStrength = 0.0f;
	float SpeedFactor = 1.0f;
	float AddMaxSpeed = 0.0f;
	const GfPcFieldRunParams* Params = nullptr;
};

class GfPcMoveRunController : public mm::NoInstance
{
public:
	static void Enter(GfPcMoveRunPacket& InPacket, bool bInKeepVelocity);
	static void Update(GfPcMoveRunPacket& InPacket, const fw::UpdateInfo& InUpdateInfo);
	static void CalcVelocity(GfPcMoveRunPacket& InPacket, float InDeltaTime);
	static void CalcAngularVelocity(GfPcMoveRunPacket& InPacket, float InDeltaTime);
};

MM_NAMESPACE_END()
