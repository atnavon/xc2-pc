#pragma once

#include "gf.h"

MM_NAMESPACE(gf)

struct GfFormationParams
{
	mm::Vec2 PlayerOffsets[5];
};

struct GfRandomTalkWarpParams
{
	float Height;
	float Distance;
};

class GfUtil : public mm::NoInstance
{
public:
	static bool ExecEndSchedule(GfObj* InObj);
	static bool GetScreenPosition(mm::Vec2& OutScreenPosition, const mm::Vec3& InWorldPosition, bool bInClosestEdge = false);
	static const GfFormationParams* GetFormationParams(uint32 InIndex);
	static const GfRandomTalkWarpParams* GetRandomTalkWarpParams();
};

MM_NAMESPACE_END()
