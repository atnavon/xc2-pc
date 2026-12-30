#pragma once

#include "gf.h"

#include "GfItemCommon.h"

MM_NAMESPACE(gf)

enum GfEquipResult : uint8
{
	GfEquipResult_OK,
	GfEquipResult_InvalidType,
	GfEquipResult_DuplicateEnhanceCategory,
	GfEquipResult_DuplicateEnhanceEffect,
	GfEquipResult_InvalidDriver,
	GfEquipResult_NoItem,
};

class GfEquipUtil : public mm::NoInstance
{
public:
	static void EquipAccessory(uint32 InDriverId, uint32 InSlot, uint32 InItemId, GfItemHandle InItemHandle = GfItemHandle());
	static void EquipOrb(uint32 InBladeId, uint32 InSlot, uint32 InItemId, GfItemHandle InItemHandle = GfItemHandle());
	static void EquipWeaponChip(uint32 InBladeId, uint32 InItemId);
	static void EquipDriverOutfit(uint32 InDriverId, uint32 InItemId);
	static void EquipBladeOutfit(uint32 InBladeId, uint32 InItemId);
	static GfEquipResult GetEquipAccessoryResult(uint32 InDriverId, uint32 InSlot, uint32 InItemId);
	static GfEquipResult GetEquipOrbResult(uint32 InBladeId, uint32 InSlot, uint32 InItemId);
};

MM_NAMESPACE_END()
