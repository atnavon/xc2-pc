#pragma once

#include "event.h"

MM_NAMESPACE(event)

enum PosAxisType : uint32
{
	PosAxisType_None,
	PosAxisType_Pos,
	PosAxisType_PosG,
	PosAxisType_Say,
	PosAxisType_CharaStart,
};

class PosAxis
{
public:
	PosAxis();
	explicit PosAxis(event::PosAxisType InType, const mm::Vec3& InPosition);
	explicit PosAxis(event::PosAxisType InType, float InX, float InY, float InZ);
	mm::Vec3 CalcPos() const;
	event::PosAxisType GetType() const;
	mm::Vec3 GetValue() const;

private:
	event::PosAxisType Type = event::PosAxisType_Pos;
	mm::Vec3 Value = mm::Vec3::Zero;
};

MM_NAMESPACE_END()
