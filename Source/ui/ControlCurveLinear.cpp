#include "ControlCurveLinear.h"

float ui::ControlCurveLinear::Calc(float InElapsed, float InMin, float InMax, float InDuration) const
{
	return InElapsed / InDuration;
}
