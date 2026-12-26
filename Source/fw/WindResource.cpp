#include "WindResource.h"

fw::WindResource::WindResource(mm::MemHandle InMemHandle)
	: mm::RefObj(InMemHandle)
{
	ResWind.AreaWinds.Clear();
}

fw::WindResource::~WindResource()
{
}

void fw::WindResource::SetAABB(const mm::Vec3& InMin, const mm::Vec3& InMax)
{
	ResWind.AABB.Min = InMin;
	ResWind.AABB.Max = InMax;
}

const wnd::ResWind* fw::WindResource::GetResWind() const
{
	return &ResWind;
}
