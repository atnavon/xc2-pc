#include "ControlCurveSin90Rev.h"

float ui::ControlCurveSin90Rev::Calc(float InElapsed, float InMin, float InMax, float InDuration) const
{
	return mm::Math::Lerp(InMin, InMax, 1.0f - mm::Math::Sin(mm::Math::DegToRad((InElapsed / InDuration) * 90.0f + 90.0f)));
}
