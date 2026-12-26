#pragma once

#include "wnd.h"

#include "mm/BinaryArray.h"

MM_NAMESPACE(wnd)

struct ResCompoundWindComponent
{
	float AmplitudeMin;
	float AmplitudeMax;
	float Period;
	float Phase;
};

struct ResCompoundWind
{
	wnd::ResCompoundWindComponent Components[5];
};

struct ResShape
{
	wnd::ShapeType Type;
	float Radius;
	mm::Vec3 Size;
};

struct ResAreaWind
{
	uint32 GlobalWindIndex;
	wnd::Transform Transform;
	wnd::ResShape* ResShape;
	float BlendDuration;
};

struct ResWind
{
	wnd::AABB AABB;
	mm::BinaryArray<wnd::ResAreaWind> AreaWinds;
};

MM_NAMESPACE_END()
