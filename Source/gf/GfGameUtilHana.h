#pragma once

#include "gf.h"

MM_NAMESPACE(gf)

enum GfHanaResult : uint32
{
	GfHanaResult_OK,
	GfHanaResult_AlreadyOpen,
	GfHanaResult_NoCircuit,
	GfHanaResult_NotEnoughCrystals,
	GfHanaResult_InvalidHana,
	GfHanaResult_Condition,
	GfHanaResult_NotEnoughPower,
	GfHanaResult_RankLimit,
	GfHanaResult_BoxFull,
	GfHanaResult_NoItem,
	GfHanaResult_NoUnequippedItem,
	GfHanaResult_CircuitClosed,
	GfHanaResult_RequiredItem,
	GfHanaResult_InvalidParts,
	GfHanaResult_SameEffect,
	GfHanaResult_ModelChange,
};

class GfGameUtilHana : public mm::NoInstance
{
public:
	static GfHanaResult OpenArtsEnhanceCircuit(uint32 InBladeId, uint32 InIndex);
	static GfHanaResult IsOpenArtsEnhanceCircuit(uint32 InBladeId, uint32 InIndex);
	static uint32 GetCrystalForOpenArtsEnhanceCircuit(uint32 InBladeId, uint32 InIndex);
	static GfHanaResult OpenSkillCircuit(uint32 InBladeId, uint32 InIndex);
	static GfHanaResult IsOpenSkillCircuit(uint32 InBladeId, uint32 InIndex);
	static uint32 GetCrystalForOpenSkillCircuit(uint32 InBladeId, uint32 InIndex);
	static GfHanaResult CheckEquip(uint32 InBladeId, const GfHanaEquipData& InEquipData);
	static GfHanaResult GetEquip(GfHanaEquipData& OutEquipData, uint32 InBladeId);
	static GfHanaResult SetEquip(uint32 InBladeId, const GfHanaEquipData& InEquipData);
	static GfHanaResult ExecPowerRankup(uint32 InBladeId, uint32 InRank);
	static GfHanaResult IsExecPowerRankup(uint32 InBladeId, uint32 InRank);
	static uint32 GetNeedCrystalForExecPowerRankup(uint32 InBladeId, uint32 InRank);
	static uint32 GetPowerRank(uint32 InBladeId);
	static GfHanaResult ExchangeRoleParts(uint32 InItemId);
	static GfHanaResult IsExchangeRoleParts(uint32 InItemId);
	static GfHanaResult ExchangeAttributeParts(uint32 InItemId);
	static GfHanaResult IsExchangeAttributeParts(uint32 InItemId);
	static GfHanaResult ExchangeArtsEnhanceParts(uint32 InItemId);
	static GfHanaResult IsExchangeArtsEnhanceParts(uint32 InItemId);
	static GfHanaResult ExchangeSupportArtsParts(uint32 InItemId);
	static GfHanaResult IsExchangeSupportArtsParts(uint32 InItemId);
	static GfHanaResult ExchangeSkillParts(uint32 InItemId);
	static GfHanaResult IsExchangeSkillParts(uint32 InItemId);
	static GfHanaResult IsEnableEquipRoleParts(uint32 InBladeId, uint32 InItemId);
	static GfHanaResult ExecEquipRoleParts(uint32 InBladeId, uint32 InItemId, GfItemHandle InItemHandle);
	static GfHanaResult IsEnableEquipAttributeParts(uint32 InBladeId, uint32 InItemId);
	static GfHanaResult ExecEquipAttributeParts(uint32 InBladeId, uint32 InItemId, GfItemHandle InItemHandle);
	static GfHanaResult IsEnableEquipArtsEnhanceParts(uint32 InBladeId, uint32 InItemId, uint32 InIndex);
	static GfHanaResult ExecEquipArtsEnhanceParts(uint32 InBladeId, uint32 InItemId, GfItemHandle InItemHandle, uint32 InIndex);
	static GfHanaResult IsEnableEquipSupportArtsParts(uint32 InBladeId, uint32 InItemId, uint32 InIndex);
	static GfHanaResult ExecEquipSupportArtsParts(uint32 InBladeId, uint32 InItemId, GfItemHandle InItemHandle, uint32 InIndex);
	static GfHanaResult IsEnableEquipSkillParts(uint32 InBladeId, uint32 InItemId, uint32 InIndex);
	static GfHanaResult ExecEquipSkillParts(uint32 InBladeId, uint32 InItemId, GfItemHandle InItemHandle, uint32 InIndex);
	static GfHanaResult IsEnableEquipSkillExParts(uint32 InBladeId, uint32 InItemId, uint32 InIndex);
	static GfHanaResult ExecEquipSkillExParts(uint32 InBladeId, uint32 InItemId, GfItemHandle InItemHandle, uint32 InIndex);
	static uint32 GetConvertToCrystal(uint32 InItemId);
	static GfHanaResult ExecConvertToCrystal(uint32 InItemId);
	static void SetupDefaultParts(uint32 InBladeId);
	static uint32 GetEmptyParts(uint32 InItemId);
};

MM_NAMESPACE_END()
