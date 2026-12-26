#pragma once

#include "ui.h"

MM_NAMESPACE(ui)

class ControlCurve : public mm::NoCopy
{
public:
	explicit ControlCurve() = default;
	virtual ~ControlCurve() = default;
	virtual float Calc(float InElapsed, float InMin, float InMax, float InDuration) const = 0;
};

MM_NAMESPACE_END()
