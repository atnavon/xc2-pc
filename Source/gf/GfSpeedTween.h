#pragma once

#include "gf.h"

MM_NAMESPACE(gf)

class GfSpeedTween : public mm::NoCopy
{
public:
	void Setup(float InStart, float InEnd, float InAcceleration);
	void Update(float InDeltaTime);
	float GetValue() const;

private:
	float Start = 0.0f;
	float End = 1.0f;
	float Acceleration = 0.5f;
	float Value = 0.0f;
};

MM_NAMESPACE_END()
