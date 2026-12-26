#include "ControlCurveSin180Rev.h"

float ui::ControlCurveSin180Rev::Calc(float InElapsed, float InMin, float InMax, float InDuration) const
{
	return mm::Math::Lerp(InMin, InMax, 1.0f - mm::Math::Abs(mm::Math::Sin(mm::Math::DegToRad((InElapsed / InDuration) * 180.0f + 90.0f))));
}
