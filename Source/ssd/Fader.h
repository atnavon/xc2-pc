#pragma once

#include "ssd.h"

MM_NAMESPACE(ssd)

class Fader : public mm::NoCopy
{
public:
	Fader();
	Fader(float InValue);
	void SetValue(float InValue, float InDuration = 0.0f);
	void Update(float InDeltaTime);
	float GetValue() const;

private:
	float Value = 0.0f;
	float StartValue = 0.0f;
	float EndValue = 0.0f;
	float Elapsed = 0.0f;
	float Duration = 0.0f;
};

MM_NAMESPACE_END()
