#pragma once

#include "gf.h"

MM_NAMESPACE(gf)

class GfDataMob : public mm::NoInstance
{
public:
	static ui::Str GetName(uint32 InMobId);
	static const char* GetModelResourceName(uint32 InMobId);
	static const char* GetMotionResourceName(uint32 InMobId);
	static const char* GetAddMotionResourceName(uint32 InMobId);
	static const char* GetEffectResourceName(uint32 InMobId);
	static GfRace GetRace(uint32 InMobId);
	static GfFootstepType GetFootstepType(uint32 InMobId);
	static uint32 GetFootstepEffectId(uint32 InMobId);
	static uint32 GetMenuOffsetId(uint32 InMobId);
	static bool IsExtraPart(uint32 InMobId, uint32 InIndex);
};

MM_NAMESPACE_END()
