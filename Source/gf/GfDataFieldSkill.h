#pragma once

#include "gf.h"

MM_NAMESPACE(gf)

class GfDataFieldSkill : public mm::NoInstance
{
public:
	static ui::Str GetName(uint32 InFieldSkillId);
	static ui::Str GetCaption(uint32 InFieldSkillId);
	static uint32 GetGmkFieldSkillSetting(gmk::Obj* InGmkObj);
	static void SetSettingAccessed(uint32 InSettingId);
	static void SetSettingComplete(uint32 InSettingId);
	static bool IsSettingAccessed(uint32 InSettingId);
	static bool IsSettingComplete(uint32 InSettingId);
};

MM_NAMESPACE_END()
