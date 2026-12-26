#include "ControlCurveSin90.h"

float ui::ControlCurveSin90::Calc(float InElapsed, float InMin, float InMax, float InDuration) const
{
	return mm::Math::Lerp(InMin, InMax, mm::Math::Sin(mm::Math::DegToRad((InElapsed / InDuration) * 90.0f)));
}
