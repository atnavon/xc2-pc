#pragma once

#include "event.h"

#include "AnmBase.h"

MM_NAMESPACE(event)

class AnmScalar : public event::AnmBase
{
public:
	void Clear();
	void Update(float InDeltaTime);
	void Append(float InTime, float InValue, event::Curve InCurve);
	void SetValue(uint32 InIndex, float InValue);
	void SetCurve(uint32 InIndex, event::Curve InCurve);
	float GetValue() const;
	float GetValue(uint32 InIndex) const;
	event::Curve GetCurve(uint32 InIndex) const;

private:
	mm::InlineVector<float, 16> KeyFrameValues;
	mm::InlineVector<event::Curve, 16> KeyFrameCurves;
	float Value = 0.0f;
};

MM_NAMESPACE_END()
