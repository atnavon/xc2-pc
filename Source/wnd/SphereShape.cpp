#include "SphereShape.h"

wnd::SphereShape::SphereShape(mm::MemHandle InMemHandle, float InRadius)
	: wnd::Shape(InMemHandle, wnd::ShapeType_Sphere)
{
	Radius = InRadius;
}

wnd::SphereShape::~SphereShape()
{
}

void wnd::SphereShape::CalcAABB(const wnd::Transform& InTransform, wnd::AABB& OutAABB)
{
	OutAABB.Min = InTransform.Position - mm::Vec3(Radius);
	OutAABB.Max = InTransform.Position + mm::Vec3(Radius);
}

float wnd::SphereShape::GetRadius() const
{
	return Radius;
}
