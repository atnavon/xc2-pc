#pragma once

#include "gf.h"

MM_NAMESPACE(gf)

class GfDataNpc : public mm::NoInstance
{
public:
	static bool IsValidId(uint32 InNpcId);
	static const bdat::Sheet* GetResourceSheet(uint32 InNpcId);
	static ui::Str GetName(uint32 InNpcId);
	static const char* GetModelResourceName(uint32 InNpcId);
	static const char* GetMotionResourceName(uint32 InNpcId);
	static const char* GetAddMotionResourceName(uint32 InNpcId);
	static const char* GetEffectResourceName(uint32 InNpcId);
	static GfRace GetRace(uint32 InNpcId);
	static GfGender GetGender(uint32 InNpcId);
	static float GetScale(uint32 InNpcId);
	static uint32 GetRoots(uint32 InNpcId);
	static GfEyeRotationType GetEyeRotationType(uint32 InNpcId);
	static uint32 GetCollisionId(uint32 InNpcId);
	static GfFootstepType GetFootstepType(uint32 InNpcId);
	static uint32 GetFootstepEffectId(uint32 InNpcId);
	static uint32 GetMenuOffsetId(uint32 InNpcId);
	static bool IsExtraPart(uint32 InNpcId, uint32 InIndex);
	static bool IsNeedEventResource(uint32 InNpcId);
	static bool IsEventRetarget(uint32 InNpcId);
};

MM_NAMESPACE_END()
