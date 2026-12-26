#pragma once

#include "btl.h"

MM_NAMESPACE(btl)

enum ShakeCameraType : uint8
{
	ShakeCameraType_Translation,
	ShakeCameraType_Rotation,
};

struct ShakeCameraParams
{
	btl::ShakeCameraType ShakeType = btl::ShakeCameraType_Rotation;
	float ShakeStrength = 1.0f;
	float ShakeDuration = 1.0f;
	bool bRealTime = true;
};

class ShakeCameraElement : public mm::NoCopy
{
public:
	explicit ShakeCameraElement(const btl::ShakeCameraParams& InParams);
	virtual ~ShakeCameraElement();
	virtual bool Update(float InDeltaTime) = 0;
	virtual void CalcShift(const mm::Vec3& InEye, const mm::Vec3& InAt, mm::Vec3& OutEyeShift, mm::Vec3& OutAtShift) = 0;
	virtual void StopEternalShake();
	bool ProgressShakeCounter(float InDeltaTime);
	bool IsRealTime() const;

protected:
	btl::ShakeCameraType Type = btl::ShakeCameraType_Translation;
	float ShakeElapsed = 0.0f;
	float ShakeDuration = 0.0f;
	float ShakeStrength = 0.0f;
	bool bRealTime = false;
};

MM_NAMESPACE_END()
