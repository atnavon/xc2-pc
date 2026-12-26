#pragma once

#include "gf.h"

MM_NAMESPACE(gf)

class GfDataBladeArts : public mm::NoInstance
{
public:
	static ui::Str GetName(uint32 InArtsId);
	static ui::Str GetCaption(uint32 InArtsId);
	static ui::Str GetExName(uint32 InArtsId);
	static ui::Str GetExCaption(uint32 InArtsId);
	static uint32 GetEnhance(uint32 InArtsId, uint32 InLevel);
	static ui::Str GetEnhanceCaption(uint32 InArtsId, uint32 InLevel);
	static ui::Str GetSupportName(uint32 InArtsId);
	static ui::Str GetSupportCaption(uint32 InArtsId);
};

MM_NAMESPACE_END()
