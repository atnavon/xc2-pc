#pragma once

#include "event.h"

MM_NAMESPACE(event)

class CharaTargetUtil : public mm::NoInstance
{
public:
	static const char* GetMotionStateName(uint32 InMotionId);
	static mm::Vec3 GetDefaultEyeVector(GfObjHandle InGameObjHandle);
	static mm::Vec3 GetEyePosition(GfObjHandle InGameObjHandle);
	static float GetEyeYaw(GfObjHandle InGameObjHandle);
	static mm::Vec2 CalcLensTarget(const mm::Vec3& InEyeVector, const mm::Vec3& InTargetVector);
	static mm::Vec3 CalcWaistTarget(const mm::Vec3& InWaistVector, const mm::Vec3& InTargetVector, const mm::Vec3& InTargetPosition, const mm::Vec3& InEyePosition);
	static mm::Vec3 CalcTarget(const mm::Vec3& InCurPosition, const mm::Vec3& InTargetPosition, float InAlpha, const mm::Vec3& InEyePosition, float InEyeYaw);
	static mm::Vec2 CalcMotionWeight(const mm::Vec3& InTargetPosition, const mm::Vec3& InEyePosition, float InEyeYaw);
};

MM_NAMESPACE_END()
