#pragma once

#include "gf.h"

MM_NAMESPACE(gf)

class GfDataDriverArts : public mm::NoInstance
{
public:
	static ui::Str GetName(uint32 InArtsId);
	static ui::Str GetCaption(uint32 InArtsId);
	static GfArtsType GetArtsType(uint32 InArtsId);
	static uint32 GetWeaponTypeId(uint32 InArtsId);
	static uint32 GetLevelMax(uint32 InArtsId);
	static uint32 GetReleaseLevel(uint32 InArtsId, uint32 InLevel);
	static uint32 GetDamage(uint32 InArtsId, uint32 InLevel);
	static uint32 GetRecast(uint32 InArtsId, uint32 InLevel);
	static uint32 GetEnhance(uint32 InArtsId, uint32 InLevel);
	static ui::Str GetEnhanceCaption(uint32 InArtsId, uint32 InLevel);
	static uint32 GetLevelupWeaponPoint(uint32 InArtsId, uint32 InLevel);
	static bool GetEnableArts(mm::InlineArray<uint32, GF_WEAPON_TYPE_ARTS_MAX>& OutArtsIds, uint32 InDriverId, uint32 InWeaponTypeId);
};

MM_NAMESPACE_END()
