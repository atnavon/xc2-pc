#include "BoxShape.h"

wnd::BoxShape::BoxShape(mm::MemHandle InMemHandle, const mm::Vec3& InSize)
	: wnd::Shape(InMemHandle, wnd::ShapeType_Box)
{
	Size = InSize;
}

wnd::BoxShape::~BoxShape()
{
}

void wnd::BoxShape::CalcAABB(const wnd::Transform& InTransform, wnd::AABB& OutAABB)
{
	mm::Vec3 VectorX = mm::Quat::Rotate(InTransform.Rotation, mm::Vec3::UnitX);
	mm::Vec3 VectorY = mm::Quat::Rotate(InTransform.Rotation, mm::Vec3::UnitY);
	mm::Vec3 VectorZ = mm::Quat::Rotate(InTransform.Rotation, mm::Vec3::UnitZ);

	float RotatedSizeX = mm::Vec3::Dot(mm::Vec3::Abs(VectorX), Size);
	float RotatedSizeY = mm::Vec3::Dot(mm::Vec3::Abs(VectorY), Size);
	float RotatedSizeZ = mm::Vec3::Dot(mm::Vec3::Abs(VectorZ), Size);
	mm::Vec3 RotatedSize(RotatedSizeX, RotatedSizeY, RotatedSizeZ);

	OutAABB.Min = InTransform.Position - RotatedSize;
	OutAABB.Max = InTransform.Position + RotatedSize;
}

const mm::Vec3& wnd::BoxShape::GetSize() const
{
	return Size;
}
