#include "ControlCurveSin180.h"

float ui::ControlCurveSin180::Calc(float InElapsed, float InMin, float InMax, float InDuration) const
{
	return mm::Math::Lerp(InMin, InMax, mm::Math::Sin(mm::Math::DegToRad((InElapsed / InDuration) * 180.0f)));
}
