#pragma once

#include "btl.h"

#include "ShakeCameraElement.h"

MM_NAMESPACE(btl)

struct ShakeCameraRandomParams : ShakeCameraParams
{
	float FadeInDuration = 0.0f;
	float Duration = -1.0f;
	float FadeOutDuration = 0.0f;
	bool bUpDown = false;
};

class ShakeCameraElementRandom : public ShakeCameraElement
{
public:
	explicit ShakeCameraElementRandom(const btl::ShakeCameraRandomParams& InParams);
	virtual ~ShakeCameraElementRandom() override;
	virtual bool Update(float InDeltaTime) override;
	virtual void CalcShift(const mm::Vec3& InEye, const mm::Vec3& InAt, mm::Vec3& OutEyeShift, mm::Vec3& OutAtShift) override;
	virtual void StopEternalShake() override;

private:
	float Elapsed = 0.0f;
	float FadeInDuration = 0.0f;
	float Duration = 0.0f;
	float FadeOutDuration = 0.0f;
	uint8 FadeState = 0;
	bool bReady = false;
	bool bUpDown = false;
	mm::Vec3 StartDir = mm::Vec3::Zero;
	mm::Vec3 EndDir = mm::Vec3::Zero;
};

MM_NAMESPACE_END()
