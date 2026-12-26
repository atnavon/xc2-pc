#pragma once

#include "gf.h"

MM_NAMESPACE(gf)

class GfDataBladeSkill : public mm::NoInstance
{
public:
	static ui::Str GetName(uint32 InSkillId);
	static uint32 GetEnhance(uint32 InSkillId, uint32 InLevel);
	static ui::Str GetEnhanceCaption(uint32 InSkillId, uint32 InLevel);
};

MM_NAMESPACE_END()
