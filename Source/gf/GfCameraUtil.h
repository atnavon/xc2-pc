#pragma once

#include "gf.h"

MM_NAMESPACE(gf)

class GfCameraUtil : public mm::NoInstance
{
public:
	static bool UpdateCollision(const fw::ColiQueryParams& InQueryParams, mm::Vec3& InOutEye, const mm::Vec3& InAt, float InFov, float InNearClip);
	static mm::Vec3 GetLookBonePosition(GfObjHandle InObjHandle);
	static float FastOut(float InAlpha);
	static float SlowOut(float InAlpha);
	static float FastInFastOut(float InAlpha);
	static float SlowInSlowOut(float InAlpha);
};

MM_NAMESPACE_END()
