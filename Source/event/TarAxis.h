#pragma once

#include "event.h"

MM_NAMESPACE(event)

enum TarAxisType : uint32
{
	TarAxisType_None,
	TarAxisType_Pos,
	TarAxisType_PosG,
	TarAxisType_Say,
	TarAxisType_Angle,
	TarAxisType_AngleG,
	TarAxisType_CharaStart,
};

class TarAxis
{
public:
	TarAxis();
	explicit TarAxis(event::TarAxisType InType, const mm::Vec3& InTarget);
	explicit TarAxis(event::TarAxisType InType, float InX, float InY, float InZ);
	mm::Vec3 CalcTar(const mm::Vec3& InPosition) const;
	event::TarAxisType GetType() const;
	mm::Vec3 GetValue() const;

private:
	event::TarAxisType Type = event::TarAxisType_Pos;
	mm::Vec3 Value = mm::Vec3::Zero;
};

MM_NAMESPACE_END()
