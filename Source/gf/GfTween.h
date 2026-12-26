#pragma once

#include "gf.h"

MM_NAMESPACE(gf)

class GfTween : public mm::NoCopy
{
public:
	void Setup(float InStart, float InEnd, float InDuration);
	void Clear();
	void Update(float InDeltaTime);
	float GetValue() const;

private:
	float Start = 0.0f;
	float End = 0.0f;
	float Duration = 0.5f;
	float Elapsed = 0.0f;
};

MM_NAMESPACE_END()
