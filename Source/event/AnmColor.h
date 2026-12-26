#pragma once

#include "event.h"

#include "AnmBase.h"

MM_NAMESPACE(event)

class AnmColor : public event::AnmBase
{
public:
	void Clear();
	void Update(float InDeltaTime);
	void Append(float InTime, const mm::Col4& InValue, event::Curve InCurve);
	void SetValue(uint32 InIndex, const mm::Col4& InValue);
	void SetCurve(uint32 InIndex, event::Curve InCurve);
	const mm::Col4& GetValue() const;
	const mm::Col4& GetValue(uint32 InIndex) const;
	event::Curve GetCurve(uint32 InIndex) const;

private:
	mm::InlineVector<mm::Col4, 16> KeyFrameValues;
	mm::InlineVector<event::Curve, 16> KeyFrameCurves;
	mm::Col4 Value = mm::Col4::Black;
};

MM_NAMESPACE_END()
