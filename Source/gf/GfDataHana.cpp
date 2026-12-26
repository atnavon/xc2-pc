#include "GfDataHana.h"

#include "GfBdat_BTL_Enhance.h"
#include "GfBdat_BTL_HanaBase.h"
#include "GfBdat_BTL_HanaChipset.h"
#include "GfBdat_BTL_HanaPower.h"
#include "GfBdat_ITM_HanaArtsEnh.h"
#include "GfBdat_ITM_HanaAssist.h"
#include "GfBdat_ITM_HanaAtr.h"
#include "GfBdat_ITM_HanaNArtsSet.h"
#include "GfBdat_ITM_HanaRole.h"
#include "GfDataBlade.h"
#include "GfDataItem.h"
#include "GfDataManager.h"
#include "GfSaveData.h"

#include "bdat/Sheet.h"

bool GfDataHana::IsValid(uint32 InBladeId)
{
	return mm::Math::IsWithin(InBladeId, GfBladeId_HanaJS, GfBladeId_HanaJD);
}

GfHanaEquipData& GfDataHana::GetHanaEquipData(uint32 InBladeId)
{
	return GfDataBlade::GetBladeData(InBladeId).HanaEquip;
}

GfAttribute GfDataHana::GetAttribute(uint32 InBladeId)
{
	if (uint32 AttributeItemId = GetHanaEquipData(InBladeId).AttributeItemId)
	{
		return (GfAttribute)ITM_HanaAtr_Atr(AttributeItemId);
	}

	return GfAttribute_None;
}

GfRole GfDataHana::GetRole(uint32 InBladeId)
{
	if (uint32 RoleItemId = GetHanaEquipData(InBladeId).RoleItemId)
	{
		return (GfRole)ITM_HanaRole_Role(RoleItemId);
	}

	return GfRole_None;
}

uint32 GfDataHana::GetHpMaxRev(uint32 InBladeId)
{
	return ITM_HanaRole_HpMaxRev(GetHanaEquipData(InBladeId).RoleItemId);
}

uint32 GfDataHana::GetStrengthRev(uint32 InBladeId)
{
	return ITM_HanaRole_StrengthRev(GetHanaEquipData(InBladeId).RoleItemId);
}

uint32 GfDataHana::GetEtherRev(uint32 InBladeId)
{
	return ITM_HanaRole_PowEtherRev(GetHanaEquipData(InBladeId).RoleItemId);
}

uint32 GfDataHana::GetDexterityRev(uint32 InBladeId)
{
	return ITM_HanaRole_DexRev(GetHanaEquipData(InBladeId).RoleItemId);
}

uint32 GfDataHana::GetAgilityRev(uint32 InBladeId)
{
	return ITM_HanaRole_AgilityRev(GetHanaEquipData(InBladeId).RoleItemId);
}

uint32 GfDataHana::GetLuckRev(uint32 InBladeId)
{
	return ITM_HanaRole_LuckRev(GetHanaEquipData(InBladeId).RoleItemId);
}

uint32 GfDataHana::GetPhysicalArmor(uint32 InBladeId)
{
	return ITM_HanaRole_PArmor(GetHanaEquipData(InBladeId).RoleItemId);
}

uint32 GfDataHana::GetEtherArmor(uint32 InBladeId)
{
	return ITM_HanaRole_EArmor(GetHanaEquipData(InBladeId).RoleItemId);
}

uint32 GfDataHana::GetSkillSlotCount(uint32 InBladeId)
{
	return BTL_HanaBase_NCondNum(InBladeId - GfBladeId_HanaJS + 1);
}

uint32 GfDataHana::GetSkillExSlotCount(uint32 InBladeId)
{
	return BTL_HanaBase_ECondNum(InBladeId - GfBladeId_HanaJS + 1);
}

uint32 GfDataHana::GetSkillEnhance(uint32 InBladeId, uint32 InSlot)
{
	if (uint32 ItemId = GetHanaEquipData(InBladeId).SkillItemIds[InSlot])
	{
		return ITM_HanaAssist_Enhance(ItemId);
	}

	return 0;
}

uint32 GfDataHana::GetSkillExEnhance(uint32 InBladeId, uint32 InSlot)
{
	if (uint32 ItemId = GetHanaEquipData(InBladeId).SkillExItemIds[InSlot])
	{
		return ITM_HanaAssist_Enhance(ItemId);
	}

	return 0;
}

bool GfDataHana::IsOpenCircuit(uint32 InBladeId, uint32 InIndex)
{
	return IsOpenCircuit(GfDataBlade::GetBladeData(InBladeId), InIndex);
}

bool GfDataHana::IsOpenCircuit(const GfBladeData& InBladeData, uint32 InIndex)
{
	return mm::Bit::Test(InBladeData.HanaOpenCircuitBitmap, InIndex);
}

void GfDataHana::SetOpenCircuit(uint32 InBladeId, uint32 InIndex, bool bInOpen)
{
	SetOpenCircuit(GfDataBlade::GetBladeData(InBladeId), InIndex, bInOpen);
}

void GfDataHana::SetOpenCircuit(GfBladeData& InBladeData, uint32 InIndex, bool bInOpen)
{
	mm::Bit::Set(InBladeData.HanaOpenCircuitBitmap, InIndex, bInOpen);
}

GfHanaEquipData& GfDataHana::GetHanaEquipData(GfBladeData& InBladeData)
{
	return InBladeData.HanaEquip;
}

void GfDataHana::SetEquipParts(uint32 InBladeId, const GfHanaEquipData& InEquipData)
{
	GetHanaEquipData(InBladeId) = InEquipData;
}

uint32 GfDataHana::GetCrystal()
{
	return GfDataManager::GetGameData().EtherCrystal;
}

void GfDataHana::SetCrystal(uint32 InAmount)
{
	GfDataManager::GetGameData().EtherCrystal = mm::Math::Min(InAmount, GF_ETHER_CRYSTAL_MAX);
}

uint32 GfDataHana::GetSupportArtsSlotCount(uint32 InBladeId)
{
	return BTL_HanaBase_NArtsNum(InBladeId - GfBladeId_HanaJS + 1);
}

uint32 GfDataHana::GetArtsEnhance(uint32 InBladeId, uint32 InSlot)
{
	return ITM_HanaArtsEnh_Enhance(GetHanaEquipData(InBladeId).ArtsEnhance[InSlot].ItemId);
}

int32 GfDataHana::GetAutoHate(uint32 InBladeId)
{
	return ITM_HanaRole_AutoHate(GetHanaEquipData(InBladeId).RoleItemId);
}

int32 GfDataHana::GetArtsHate(uint32 InBladeId)
{
	return ITM_HanaRole_ArtsHate(GetHanaEquipData(InBladeId).RoleItemId);
}

uint32 GfDataHana::GetOpenCircuitCrystal(uint32 InBladeId, uint32 InIndex)
{
	return BTL_HanaBase_CircuitNum(InBladeId - GfBladeId_HanaJS + 1, InIndex);
}

uint32 GfDataHana::GetNeedArtsCrystal(uint32 InBladeId, uint32 InIndex)
{
	return GetOpenCircuitCrystal(InBladeId, InIndex);
}

uint32 GfDataHana::GetNeedSkillExCircuitCrystal(uint32 InBladeId, uint32 InIndex)
{
	return GetOpenCircuitCrystal(InBladeId, GF_HANA_ARTS_ENHANCE_MAX + InIndex);
}

uint32 GfDataHana::GetNeedRolePartsCrystal(uint32 InItemId)
{
	return ITM_HanaRole_NeedEther(InItemId);
}

bool GfDataHana::IsEquipRoleParts(uint32 InBladeId, uint32 InItemId)
{
	if (not ITM_HanaRole->IsValidRowId(InItemId))
	{
		return false;
	}

	switch (InBladeId)
	{
		case GfBladeId_HanaJS:
			return ITM_HanaRole_JS(InItemId) != 0;
		case GfBladeId_HanaJK:
			return ITM_HanaRole_JK(InItemId) != 0;
		case GfBladeId_HanaJD:
			return ITM_HanaRole_JD(InItemId) != 0;
		default:
			return false;
	}
}

uint32 GfDataHana::GetNeedAttributePartsCrystal(uint32 InItemId)
{
	return ITM_HanaAtr_NeedEther(InItemId);
}

bool GfDataHana::IsEquipAttributeParts(uint32 InBladeId, uint32 InItemId)
{
	if (not ITM_HanaAtr->IsValidRowId(InItemId))
	{
		return false;
	}

	switch (InBladeId)
	{
		case GfBladeId_HanaJS:
			return ITM_HanaAtr_JS(InItemId) != 0;
		case GfBladeId_HanaJK:
			return ITM_HanaAtr_JK(InItemId) != 0;
		case GfBladeId_HanaJD:
			return ITM_HanaAtr_JD(InItemId) != 0;
		default:
			return false;
	}
}

uint32 GfDataHana::GetNeedArtsEnhancePartsCrystal(uint32 InItemId)
{
	return ITM_HanaArtsEnh_NeedEther(InItemId);
}

bool GfDataHana::IsEquipArtsEnhanceParts(uint32 InBladeId, uint32 InItemId)
{
	if (not ITM_HanaArtsEnh->IsValidRowId(InItemId))
	{
		return false;
	}

	switch (InBladeId)
	{
		case GfBladeId_HanaJS:
			return ITM_HanaArtsEnh_JS(InItemId) != 0;
		case GfBladeId_HanaJK:
			return ITM_HanaArtsEnh_JK(InItemId) != 0;
		case GfBladeId_HanaJD:
			return ITM_HanaArtsEnh_JD(InItemId) != 0;
		default:
			return false;
	}
}

uint32 GfDataHana::GetNeedArtsCardPartsCrystal(uint32 InItemId)
{
	return ITM_HanaNArtsSet_NeedEther(InItemId);
}

bool GfDataHana::IsEquipSupportArtsParts(uint32 InBladeId, uint32 InItemId)
{
	if (not ITM_HanaNArtsSet->IsValidRowId(InItemId))
	{
		return false;
	}

	switch (InBladeId)
	{
		case GfBladeId_HanaJS:
			return ITM_HanaNArtsSet_JS(InItemId) != 0;
		case GfBladeId_HanaJK:
			return ITM_HanaNArtsSet_JK(InItemId) != 0;
		case GfBladeId_HanaJD:
			return ITM_HanaNArtsSet_JD(InItemId) != 0;
		default:
			return false;
	}
}

uint32 GfDataHana::GetNeedSkillPartsCrystal(uint32 InItemId)
{
	return ITM_HanaAssist_NeedEther(InItemId);
}

bool GfDataHana::IsEquipSkillParts(uint32 InBladeId, uint32 InItemId)
{
	if (not ITM_HanaAssist->IsValidRowId(InItemId))
	{
		return false;
	}

	switch (InBladeId)
	{
		case GfBladeId_HanaJS:
			return ITM_HanaAssist_JS(InItemId) != 0;
		case GfBladeId_HanaJK:
			return ITM_HanaAssist_JK(InItemId) != 0;
		case GfBladeId_HanaJD:
			return ITM_HanaAssist_JD(InItemId) != 0;
		default:
			return false;
	}
}

uint32 GfDataHana::GetDefaultRoleParts(uint32 InBladeId)
{
	return BTL_HanaChipset_RoleParts(InBladeId - GfBladeId_HanaJS + 1);
}

uint32 GfDataHana::GetDefaultAttributeParts(uint32 InBladeId)
{
	return BTL_HanaChipset_AtrParts(InBladeId - GfBladeId_HanaJS + 1);
}

uint32 GfDataHana::GetDefaultSupportArtsParts(uint32 InBladeId, uint32 InIndex)
{
	return BTL_HanaChipset_NArtsParts(InBladeId - GfBladeId_HanaJS + 1, InIndex);
}

uint32 GfDataHana::GetDefaultSkillParts(uint32 InBladeId, uint32 InIndex)
{
	return BTL_HanaChipset_NCondParts(InBladeId - GfBladeId_HanaJS + 1, InIndex);
}

uint32 GfDataHana::GetEquipPowerRank(uint32 InBladeId)
{
	return GetEquipPowerRank(GfDataBlade::GetBladeData(InBladeId));
}

uint32 GfDataHana::GetEquipPowerRank(const GfBladeData& InBladeData)
{
	return InBladeData.HanaPowerRank;
}

void GfDataHana::SetEquipPowerRank(uint32 InBladeId, uint32 InRank)
{
	GfDataBlade::GetBladeData(InBladeId).HanaPowerRank = InRank;
}

uint32 GfDataHana::GetPowerCapacity(uint32 InBladeId)
{
	return GetPowerCapacity(GfDataBlade::GetBladeData(InBladeId));
}

uint32 GfDataHana::GetPowerCapacity(const GfBladeData& InBladeData)
{
	uint32 Rank = GetEquipPowerRank(InBladeData);

	switch (InBladeData.Id)
	{
		case GfBladeId_HanaJS:
			return BTL_HanaPower_PowerNum1(Rank);
		case GfBladeId_HanaJK:
			return BTL_HanaPower_PowerNum2(Rank);
		case GfBladeId_HanaJD:
			return BTL_HanaPower_PowerNum3(Rank);
		default:
			return 0;
	}
}

uint32 GfDataHana::GetPartsPower(uint32 InItemId)
{
	switch (GfDataItem::GetItemType(InItemId))
	{
		case GfItemType_HanaRole:
			return ITM_HanaRole_NeedPow(InItemId);
		case GfItemType_HanaAttribute:
			return ITM_HanaAtr_NeedPow(InItemId);
		case GfItemType_HanaArtsEnhance:
			return ITM_HanaArtsEnh_NeedPow(InItemId);
		case GfItemType_HanaSupportArt:
			return ITM_HanaNArtsSet_NeedPow(InItemId);
		case GfItemType_HanaSkill:
			return ITM_HanaAssist_NeedPow(InItemId);
		default:
			return 0;
	}
}

uint32 GfDataHana::GetEquipPower(uint32 InBladeId)
{
	return GetEquipPower(GetHanaEquipData(InBladeId));
}

uint32 GfDataHana::GetEquipPower(const GfBladeData& InBladeData)
{
	return GetEquipPower(InBladeData.HanaEquip);
}

uint32 GfDataHana::GetEquipPower(const GfHanaEquipData& InEquipData)
{
	uint32 Power = 0;

	if (InEquipData.RoleItemId)
	{
		Power += ITM_HanaRole_NeedPow(InEquipData.RoleItemId);
	}

	if (InEquipData.AttributeItemId)
	{
		Power += ITM_HanaAtr_NeedPow(InEquipData.AttributeItemId);
	}

	for (uint32 i = 0; i < GF_HANA_ARTS_ENHANCE_MAX; ++i)
	{
		if (InEquipData.ArtsEnhance[i].Id)
		{
			Power += ITM_HanaArtsEnh_NeedPow(InEquipData.ArtsEnhance[i].ItemId);
		}
	}

	for (uint32 i = 0; i < GF_HANA_SUPPORT_ARTS_MAX; ++i)
	{
		if (InEquipData.SupportArts[i].Id)
		{
			Power += ITM_HanaNArtsSet_NeedPow(InEquipData.SupportArts[i].ItemId);
		}
	}

	for (uint32 i = 0; i < GF_HANA_SKILL_MAX; ++i)
	{
		if (InEquipData.SkillItemIds[i])
		{
			Power += ITM_HanaAssist_NeedPow(InEquipData.SkillItemIds[i]);
		}
	}

	for (uint32 i = 0; i < GF_HANA_SKILL_EX_MAX; ++i)
	{
		if (InEquipData.SkillExItemIds[i])
		{
			Power += ITM_HanaAssist_NeedPow(InEquipData.SkillExItemIds[i]);
		}
	}

	return Power;
}

bool GfDataHana::IsExistSameEffectSupportsArtsParts(uint32 InBladeId, uint32 InItemId, uint32 InIndex)
{
	uint32 ArtId = ITM_HanaNArtsSet_NArts(InItemId);

	if (not ArtId)
	{
		return false;
	}

	const GfHanaEquipData& EquipData = GetHanaEquipData(InBladeId);

	for (uint32 i = 0; i < GF_HANA_SUPPORT_ARTS_MAX; ++i)
	{
		uint32 ItemId = EquipData.SupportArts[i].ItemId;

		if (i != InIndex
			and ItemId
			and ITM_HanaNArtsSet_NArts(ItemId) == ArtId)
		{
			return true;
		}
	}

	return false;
}

bool GfDataHana::IsExistSameEffectSkillParts(uint32 InBladeId, uint32 InItemId, uint32 InIndex, bool bInSkillEx)
{
	const GfHanaEquipData& EquipData = GetHanaEquipData(InBladeId);
	uint32 EffectId = BTL_Enhance_EnhanceEffect(ITM_HanaAssist_Enhance(InItemId));

	for (uint32 i = 0; i < GF_HANA_SKILL_MAX; ++i)
	{
		uint32 ItemId = EquipData.SkillItemIds[i];

		if ((bInSkillEx or i != InIndex)
			and ItemId
			and BTL_Enhance_EnhanceEffect(ITM_HanaAssist_Enhance(ItemId)) == EffectId)
		{
			return true;
		}
	}

	for (uint32 i = 0; i < GF_HANA_SKILL_EX_MAX; ++i)
	{
		uint32 ItemId = EquipData.SkillExItemIds[i];

		if ((not bInSkillEx or i != InIndex)
			and ItemId
			and BTL_Enhance_EnhanceEffect(ITM_HanaAssist_Enhance(ItemId)) == EffectId)
		{
			return true;
		}
	}

	return false;
}

uint32 GfDataHana::GetItemConditionId(uint32 InItemId)
{
	switch (GfDataItem::GetItemType(InItemId))
	{
		case GfItemType_HanaRole:
			return ITM_HanaRole_Condition(InItemId);
		case GfItemType_HanaAttribute:
			return ITM_HanaAtr_Condition(InItemId);
		case GfItemType_HanaArtsEnhance:
			return ITM_HanaArtsEnh_Condition(InItemId);
		case GfItemType_HanaSupportArt:
			return ITM_HanaNArtsSet_Condition(InItemId);
		case GfItemType_HanaSkill:
			return ITM_HanaAssist_Condition(InItemId);
	}

	return 0;
}

uint32 GfDataHana::GetItemNeedCrystal(uint32 InItemId)
{
	switch (GfDataItem::GetItemType(InItemId))
	{
		case GfItemType_HanaRole:
			return ITM_HanaRole_NeedEther(InItemId);
		case GfItemType_HanaAttribute:
			return ITM_HanaAtr_NeedEther(InItemId);
		case GfItemType_HanaArtsEnhance:
			return ITM_HanaArtsEnh_NeedEther(InItemId);
		case GfItemType_HanaSupportArt:
			return ITM_HanaNArtsSet_NeedEther(InItemId);
		case GfItemType_HanaSkill:
			return ITM_HanaAssist_NeedEther(InItemId);
	}

	return 0;
}

uint32 GfDataHana::GetItemDustCrystal(uint32 InItemId)
{
	switch (GfDataItem::GetItemType(InItemId))
	{
		case GfItemType_HanaRole:
			return ITM_HanaRole_DustEther(InItemId);
		case GfItemType_HanaAttribute:
			return ITM_HanaAtr_DustEther(InItemId);
		case GfItemType_HanaArtsEnhance:
			return ITM_HanaArtsEnh_DustEther(InItemId);
		case GfItemType_HanaSupportArt:
			return ITM_HanaNArtsSet_DustEther(InItemId);
		case GfItemType_HanaSkill:
			return ITM_HanaAssist_DustEther(InItemId);
	}

	return 0;
}
