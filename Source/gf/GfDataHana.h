#pragma once

#include "gf.h"

MM_NAMESPACE(gf)

class GfDataHana : public mm::NoInstance
{
public:
	static bool IsValid(uint32 InBladeId);
	static GfHanaEquipData& GetHanaEquipData(uint32 InBladeId);
	static GfAttribute GetAttribute(uint32 InBladeId);
	static GfRole GetRole(uint32 InBladeId);
	static uint32 GetHpMaxRev(uint32 InBladeId);
	static uint32 GetStrengthRev(uint32 InBladeId);
	static uint32 GetEtherRev(uint32 InBladeId);
	static uint32 GetDexterityRev(uint32 InBladeId);
	static uint32 GetAgilityRev(uint32 InBladeId);
	static uint32 GetLuckRev(uint32 InBladeId);
	static uint32 GetPhysicalArmor(uint32 InBladeId);
	static uint32 GetEtherArmor(uint32 InBladeId);
	static uint32 GetSkillSlotCount(uint32 InBladeId);
	static uint32 GetSkillExSlotCount(uint32 InBladeId);
	static uint32 GetSkillEnhance(uint32 InBladeId, uint32 InSlot);
	static uint32 GetSkillExEnhance(uint32 InBladeId, uint32 InSlot);
	static bool IsOpenCircuit(uint32 InBladeId, uint32 InIndex);
	static bool IsOpenCircuit(const GfBladeData& InBladeData, uint32 InIndex);
	static void SetOpenCircuit(uint32 InBladeId, uint32 InIndex, bool bInOpen);
	static void SetOpenCircuit(GfBladeData& InBladeData, uint32 InIndex, bool bInOpen);
	static GfHanaEquipData& GetHanaEquipData(GfBladeData& InBladeData);
	static void SetEquipParts(uint32 InBladeId, const GfHanaEquipData& InEquipData);
	static uint32 GetCrystal();
	static void SetCrystal(uint32 InAmount);
	static uint32 GetSupportArtsSlotCount(uint32 InBladeId);
	static uint32 GetArtsEnhance(uint32 InBladeId, uint32 InSlot);
	static int32 GetAutoHate(uint32 InBladeId);
	static int32 GetArtsHate(uint32 InBladeId);
	static uint32 GetOpenCircuitCrystal(uint32 InBladeId, uint32 InIndex);
	static uint32 GetNeedArtsCrystal(uint32 InBladeId, uint32 InIndex);
	static uint32 GetNeedSkillExCircuitCrystal(uint32 InBladeId, uint32 InIndex);
	static uint32 GetNeedRolePartsCrystal(uint32 InItemId);
	static bool IsEquipRoleParts(uint32 InBladeId, uint32 InItemId);
	static uint32 GetNeedAttributePartsCrystal(uint32 InItemId);
	static bool IsEquipAttributeParts(uint32 InBladeId, uint32 InItemId);
	static uint32 GetNeedArtsEnhancePartsCrystal(uint32 InItemId);
	static bool IsEquipArtsEnhanceParts(uint32 InBladeId, uint32 InItemId);
	static uint32 GetNeedArtsCardPartsCrystal(uint32 InItemId);
	static bool IsEquipSupportArtsParts(uint32 InBladeId, uint32 InItemId);
	static uint32 GetNeedSkillPartsCrystal(uint32 InItemId);
	static bool IsEquipSkillParts(uint32 InBladeId, uint32 InItemId);
	static uint32 GetDefaultRoleParts(uint32 InBladeId);
	static uint32 GetDefaultAttributeParts(uint32 InBladeId);
	static uint32 GetDefaultSupportArtsParts(uint32 InBladeId, uint32 InIndex);
	static uint32 GetDefaultSkillParts(uint32 InBladeId, uint32 InIndex);
	static uint32 GetEquipPowerRank(uint32 InBladeId);
	static uint32 GetEquipPowerRank(const GfBladeData& InBladeData);
	static void SetEquipPowerRank(uint32 InBladeId, uint32 InRank);
	static uint32 GetPowerCapacity(uint32 InBladeId);
	static uint32 GetPowerCapacity(const GfBladeData& InBladeData);
	static uint32 GetPartsPower(uint32 InItemId);
	static uint32 GetEquipPower(uint32 InBladeId);
	static uint32 GetEquipPower(const GfBladeData& InBladeData);
	static uint32 GetEquipPower(const GfHanaEquipData& InEquipData);
	static bool IsExistSameEffectSupportsArtsParts(uint32 InBladeId, uint32 InItemId, uint32 InIndex);
	static bool IsExistSameEffectSkillParts(uint32 InBladeId, uint32 InItemId, uint32 InIndex, bool bInSkillEx);
	static uint32 GetItemConditionId(uint32 InItemId);
	static uint32 GetItemNeedCrystal(uint32 InItemId);
	static uint32 GetItemDustCrystal(uint32 InItemId);
};

MM_NAMESPACE_END()
