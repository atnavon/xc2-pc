#pragma once

#include "gf.h"

MM_NAMESPACE(gf)

class GfDataWeapon : public mm::NoInstance
{
public:
	static uint32 GetTypeId(uint32 InWeaponItemId);
	static uint32 GetEnhance(uint32 InWeaponItemId);
	static uint32 GetDamage(uint32 InWeaponItemId);
	static uint32 GetGuardRate(uint32 InWeaponItemId);
	static uint32 GetCriticalRate(uint32 InWeaponItemId);
	static uint32 GetStability(uint32 InWeaponItemId);
	static uint32 GetNewWeapon(uint32 InWeaponItemId, uint32 InChipItemId);
	static ui::Str GetName(uint32 InWeaponItemId);
	static ui::Str GetTypeName(uint32 InWeaponTypeId);
	static ui::Str GetTypeNameByItem(uint32 InWeaponItemId);
	static uint32 GetAsmWeaponTypeId(uint32 InWeaponTypeId);
	static uint32 GetEffectWeaponTypeId(uint32 InWeaponTypeId);
	static const char* GetModelResourceName(uint32 InResourceId);
	static const char* GetMotionResourceName(uint32 InResourceId);
};

MM_NAMESPACE_END()
