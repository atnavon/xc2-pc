#include "ControlCurveTriangle.h"

float ui::ControlCurveTriangle::Calc(float InElapsed, float InMin, float InMax, float InDuration) const
{
	float Value = InElapsed / (InDuration * 0.5f);

	if (Value >= 1.0f)
	{
		Value = 2.0f - Value;
	}

	return Value;
}
