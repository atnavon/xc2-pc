#pragma once

#include "ui.h"

#include "ControlCurve.h"

MM_NAMESPACE(ui)

class ControlCurveLinear : public ui::ControlCurve
{
public:
	virtual float Calc(float InElapsed, float InMin, float InMax, float InDuration) const override;
};

MM_NAMESPACE_END()
