#include "event.h"

float event::EvalCurve(event::Curve InType, float InValue)
{
	switch (InType)
	{
		case event::Curve_LinearClamp:
			return mm::Math::Sat(InValue);
		case event::Curve_EaseInOutQuadratic:
			return mm::Math::HermiteSlope(0.0f, 1.0f, 0.0f, 0.0f, InValue);
		case event::Curve_EaseInCubic:
			return mm::Math::HermiteSlope(0.0f, 1.0f, 0.0f, 2.7f, InValue);
		case event::Curve_EaseOutCubic:
			return mm::Math::HermiteSlope(0.0f, 1.0f, 2.7f, 0.0f, InValue);
		case event::Curve_EaseInQuadratic:
			return mm::Math::HermiteSlope(0.0f, 1.0f, 0.0f, 1.0f, InValue);
		case event::Curve_EaseOutQuadratic:
			return mm::Math::HermiteSlope(0.0f, 1.0f, 1.0f, 0.0f, InValue);
	}

	return InValue;
}
