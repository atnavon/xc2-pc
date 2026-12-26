#pragma once

#include "wnd.h"

MM_NAMESPACE(wnd)

static constexpr uint32 WIND_CHANNEL_MAX = 12;

struct AABB
{
	mm::Vec3 Min = mm::Vec3::Zero;
	mm::Vec3 Max = mm::Vec3::Zero;
};

struct Transform
{
	mm::Vec3 Position = mm::Vec3::Zero;
	mm::Quat Rotation = mm::Quat::Identity;
};

enum ShapeType : uint32
{
	ShapeType_Sphere,
	ShapeType_Box,
	ShapeType_COUNT,
};

MM_NAMESPACE_END()
