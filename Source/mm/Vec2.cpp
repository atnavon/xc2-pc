#include "Vec2.h"

const mm::Vec2 mm::Vec2::Zero = mm::Vec2(0.0f);
const mm::Vec2 mm::Vec2::One = mm::Vec2(1.0f);
const mm::Vec2 mm::Vec2::Unit = mm::Vec2::Normalize(mm::Vec2(1.0f));
const mm::Vec2 mm::Vec2::UnitX = mm::Vec2(1.0f, 0.0f);
const mm::Vec2 mm::Vec2::UnitY = mm::Vec2(0.0f, 1.0f);

mm::Vec2::Vec2(const mm::Vec3& InVec)
	: X(InVec.X)
	, Y(InVec.Z)
{
}
