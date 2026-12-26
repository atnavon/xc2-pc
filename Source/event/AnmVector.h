#pragma once

#include "event.h"

#include "AnmBase.h"

MM_NAMESPACE(event)

class AnmVector : public event::AnmBase
{
public:
	void Clear();
	void Update(float InDeltaTime);
	void Append(float InTime, const mm::Vec3& InValue, event::Curve InCurve);
	void SetValue(uint32 InIndex, const mm::Vec3& InValue);
	void SetCurve(uint32 InIndex, event::Curve InCurve);
	const mm::Vec3& GetValue() const;
	const mm::Vec3& GetValue(uint32 InIndex) const;
	event::Curve GetCurve(uint32 InIndex) const;

private:
	mm::InlineVector<mm::Vec3, 16> KeyFrameValues;
	mm::InlineVector<event::Curve, 16> KeyFrameCurves;
	mm::Vec3 Value = mm::Vec3::Zero;
};

MM_NAMESPACE_END()
