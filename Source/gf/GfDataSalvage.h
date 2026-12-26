#pragma once

#include "gf.h"

MM_NAMESPACE(gf)

class GfDataSalvage : public mm::NoInstance
{
public:
	static bool GetSalvageSkillBlades(GfBladeIdList& OutBladeIds);
	static uint8 GetSalvageSkillLevel(uint32 InBladeId);
};

MM_NAMESPACE_END()
