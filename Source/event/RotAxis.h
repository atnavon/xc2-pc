#pragma once

#include "event.h"

MM_NAMESPACE(event)

enum RotAxisType : uint32
{
	RotAxisType_None,
	RotAxisType_Angle,
	RotAxisType_AngleG,
	RotAxisType_Say,
	RotAxisType_CharaStart,
};

class RotAxis
{
public:
	RotAxis();
	explicit RotAxis(event::RotAxisType InType, const mm::Vec3& InRotation);
	explicit RotAxis(event::RotAxisType InType, float InX, float InY, float InZ);
	mm::Vec3 CalcRot(const mm::Vec3& InPosition) const;
	event::RotAxisType GetType() const;
	mm::Vec3 GetValue() const;

private:
	event::RotAxisType Type = event::RotAxisType_Angle;
	mm::Vec3 Value = mm::Vec3::Zero;
};

MM_NAMESPACE_END()
