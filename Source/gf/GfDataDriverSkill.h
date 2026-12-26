#pragma once

#include "gf.h"

MM_NAMESPACE(gf)

class GfDataDriverSkill : public mm::NoInstance
{
public:
	static uint32 GetSkillId(uint32 InDriverId, uint32 InLine, uint32 InLevel, uint32 InRound);
	static uint32 GetSkillPointCost(uint32 InDriverId, uint32 InLine, uint32 InLevel, uint32 InRound);
	static ui::Str GetName(uint32 InSkillId);
	static uint32 GetEnhance(uint32 InSkillId);
	static ui::Str GetEnhanceCaption(uint32 InSkillId);
	static uint32 GetCategory(uint32 InSkillId);
};

MM_NAMESPACE_END()
