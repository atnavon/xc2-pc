#include "GfGameUtilHana.h"

#include "GfBdat_BTL_HanaPower.h"
#include "GfBdat_ITM_HanaArtsEnh.h"
#include "GfBdat_ITM_HanaAssist.h"
#include "GfBdat_ITM_HanaAtr.h"
#include "GfBdat_ITM_HanaNArtsSet.h"
#include "GfBdat_ITM_HanaRole.h"
#include "GfDataHana.h"
#include "GfDataItem.h"
#include "GfEventManager.h"
#include "GfGameUtil.h"
#include "GfItemBox.h"
#include "GfItemUtil.h"
#include "GfSaveData.h"

GfHanaResult GfGameUtilHana::OpenArtsEnhanceCircuit(uint32 InBladeId, uint32 InIndex)
{
	if (not GfDataHana::IsValid(InBladeId))
	{
		return GfHanaResult_InvalidHana;
	}

	uint32 CircuitIndex = InIndex;

	if (GfDataHana::IsOpenCircuit(InBladeId, CircuitIndex))
	{
		return GfHanaResult_AlreadyOpen;
	}

	uint32 Crystal = GfDataHana::GetOpenCircuitCrystal(InBladeId, CircuitIndex);

	if (Crystal == 0)
	{
		return GfHanaResult_NoCircuit;
	}

	if (Crystal > GfDataHana::GetCrystal())
	{
		return GfHanaResult_NotEnoughCrystals;
	}

	GfDataHana::SetCrystal(GfDataHana::GetCrystal() - Crystal);
	GfDataHana::SetOpenCircuit(InBladeId, CircuitIndex, true);

	return GfHanaResult_OK;
}

GfHanaResult GfGameUtilHana::IsOpenArtsEnhanceCircuit(uint32 InBladeId, uint32 InIndex)
{
	if (not GfDataHana::IsValid(InBladeId))
	{
		return GfHanaResult_InvalidHana;
	}

	if (not GfDataHana::IsOpenCircuit(InBladeId, InIndex))
	{
		return GfHanaResult_CircuitClosed;
	}

	return GfHanaResult_OK;
}

uint32 GfGameUtilHana::GetCrystalForOpenArtsEnhanceCircuit(uint32 InBladeId, uint32 InIndex)
{
	if (not GfDataHana::IsValid(InBladeId))
	{
		return 0;
	}

	return GfDataHana::GetOpenCircuitCrystal(InBladeId, InIndex);
}

GfHanaResult GfGameUtilHana::OpenSkillCircuit(uint32 InBladeId, uint32 InIndex)
{
	if (not GfDataHana::IsValid(InBladeId))
	{
		return GfHanaResult_InvalidHana;
	}

	uint32 CircuitIndex = GF_HANA_ARTS_ENHANCE_MAX + InIndex;

	if (GfDataHana::IsOpenCircuit(InBladeId, CircuitIndex))
	{
		return GfHanaResult_AlreadyOpen;
	}

	uint32 Crystal = GfDataHana::GetOpenCircuitCrystal(InBladeId, CircuitIndex);

	if (Crystal == 0)
	{
		return GfHanaResult_NoCircuit;
	}

	if (Crystal > GfDataHana::GetCrystal())
	{
		return GfHanaResult_NotEnoughCrystals;
	}

	GfDataHana::SetCrystal(GfDataHana::GetCrystal() - Crystal);
	GfDataHana::SetOpenCircuit(InBladeId, CircuitIndex, true);

	return GfHanaResult_OK;
}

GfHanaResult GfGameUtilHana::IsOpenSkillCircuit(uint32 InBladeId, uint32 InIndex)
{
	if (not GfDataHana::IsValid(InBladeId))
	{
		return GfHanaResult_InvalidHana;
	}

	if (not GfDataHana::IsOpenCircuit(InBladeId, GF_HANA_ARTS_ENHANCE_MAX + InIndex))
	{
		return GfHanaResult_CircuitClosed;
	}

	return GfHanaResult_OK;
}

uint32 GfGameUtilHana::GetCrystalForOpenSkillCircuit(uint32 InBladeId, uint32 InIndex)
{
	if (not GfDataHana::IsValid(InBladeId))
	{
		return 0;
	}

	return GfDataHana::GetOpenCircuitCrystal(InBladeId, GF_HANA_ARTS_ENHANCE_MAX + InIndex);
}

GfHanaResult GfGameUtilHana::CheckEquip(uint32 InBladeId, const GfHanaEquipData& InEquipData)
{
	if (not GfDataHana::IsValid(InBladeId))
	{
		return GfHanaResult_InvalidHana;
	}

	if (GfDataHana::GetEquipPower(InEquipData) > GfDataHana::GetPowerCapacity(InBladeId))
	{
		return GfHanaResult_NotEnoughPower;
	}

	return GfHanaResult_OK;
}

GfHanaResult GfGameUtilHana::GetEquip(GfHanaEquipData& OutEquipData, uint32 InBladeId)
{
	if (not GfDataHana::IsValid(InBladeId))
	{
		return GfHanaResult_InvalidHana;
	}

	OutEquipData = GfDataHana::GetHanaEquipData(InBladeId);

	return GfHanaResult_OK;
}

GfHanaResult GfGameUtilHana::SetEquip(uint32 InBladeId, const GfHanaEquipData& InEquipData)
{
	GfHanaResult Result = CheckEquip(InBladeId, InEquipData);

	if (Result != GfHanaResult_OK)
	{
		return Result;
	}

	GfDataHana::SetEquipParts(InBladeId, InEquipData);

	return GfHanaResult_OK;
}

GfHanaResult GfGameUtilHana::ExecPowerRankup(uint32 InBladeId, uint32 InRank)
{
	if (not GfDataHana::IsValid(InBladeId))
	{
		return GfHanaResult_InvalidHana;
	}

	uint32 CurrentRank = GfDataHana::GetEquipPowerRank(InBladeId);
	uint32 Crystal = GfDataHana::GetCrystal();

	if (CurrentRank >= InRank)
	{
		return GfHanaResult_RankLimit;
	}

	for (uint32 i = CurrentRank + 1; i <= GF_HANA_POWER_RANK_MAX; ++i)
	{
		uint32 NeedCrystal = 0;

		switch (InBladeId)
		{
			case GfBladeId_HanaJS:
				NeedCrystal = BTL_HanaPower_EtherNum1(i);
				break;
			case GfBladeId_HanaJK:
				NeedCrystal = BTL_HanaPower_EtherNum2(i);
				break;
			case GfBladeId_HanaJD:
				NeedCrystal = BTL_HanaPower_EtherNum3(i);
				break;
		}

		if (Crystal < NeedCrystal)
		{
			return GfHanaResult_NotEnoughCrystals;
		}

		Crystal -= NeedCrystal;

		if (i == InRank)
		{
			GfDataHana::SetEquipPowerRank(InBladeId, InRank);
			GfDataHana::SetCrystal(Crystal);

			return GfHanaResult_OK;
		}
	}

	return GfHanaResult_RankLimit;
}

GfHanaResult GfGameUtilHana::IsExecPowerRankup(uint32 InBladeId, uint32 InRank)
{
	if (not GfDataHana::IsValid(InBladeId))
	{
		return GfHanaResult_InvalidHana;
	}

	uint32 CurrentRank = GfDataHana::GetEquipPowerRank(InBladeId);
	uint32 Crystal = GfDataHana::GetCrystal();

	if (CurrentRank >= InRank)
	{
		return GfHanaResult_RankLimit;
	}

	for (uint32 i = CurrentRank + 1; i <= GF_HANA_POWER_RANK_MAX; ++i)
	{
		uint32 NeedCrystal = 0;

		switch (InBladeId)
		{
			case GfBladeId_HanaJS:
				NeedCrystal = BTL_HanaPower_EtherNum1(i);
				break;
			case GfBladeId_HanaJK:
				NeedCrystal = BTL_HanaPower_EtherNum2(i);
				break;
			case GfBladeId_HanaJD:
				NeedCrystal = BTL_HanaPower_EtherNum3(i);
				break;
		}

		if (Crystal < NeedCrystal)
		{
			return GfHanaResult_NotEnoughCrystals;
		}

		Crystal -= NeedCrystal;

		if (i == InRank)
		{
			return GfHanaResult_OK;
		}
	}

	return GfHanaResult_RankLimit;
}

uint32 GfGameUtilHana::GetNeedCrystalForExecPowerRankup(uint32 InBladeId, uint32 InRank)
{
	uint32 CurrentRank = GfDataHana::GetEquipPowerRank(InBladeId);
	uint32 Crystal = 0;

	for (uint32 i = CurrentRank + 1; i <= InRank; ++i)
	{
		uint32 NeedCrystal = 0;

		switch (InBladeId)
		{
			case GfBladeId_HanaJS:
				NeedCrystal = BTL_HanaPower_EtherNum1(i);
				break;
			case GfBladeId_HanaJK:
				NeedCrystal = BTL_HanaPower_EtherNum2(i);
				break;
			case GfBladeId_HanaJD:
				NeedCrystal = BTL_HanaPower_EtherNum3(i);
				break;
		}

		Crystal += NeedCrystal;
	}

	return Crystal;
}

uint32 GfGameUtilHana::GetPowerRank(uint32 InBladeId)
{
	return GfDataHana::GetEquipPowerRank(InBladeId);
}

GfHanaResult GfGameUtilHana::ExchangeRoleParts(uint32 InItemId)
{
	uint32 FirstId;
	uint32 LastId;

	if (not InItemId or not GfDataItem::GetItemIdRange(FirstId, LastId, GfDataItem::GetItemType(InItemId)))
	{
		return GfHanaResult_BoxFull;
	}

	uint32 Count = 0;

	for (uint32 i = FirstId; i <= LastId; ++i)
	{
		Count += GfItemUtil::GetBoxItemCount(i);
	}

	if (Count == GfItemUtil::GetBoxItemMax(InItemId))
	{
		return GfHanaResult_BoxFull;
	}

	uint32 NeedCrystal = GfDataHana::GetNeedRolePartsCrystal(InItemId);

	if (GfDataHana::GetCrystal() < NeedCrystal)
	{
		return GfHanaResult_NotEnoughCrystals;
	}

	GfDataHana::SetCrystal(GfDataHana::GetCrystal() - NeedCrystal);
	GfItemUtil::AddItemBox(InItemId, 1);

	return GfHanaResult_OK;
}

GfHanaResult GfGameUtilHana::IsExchangeRoleParts(uint32 InItemId)
{
	uint32 FirstId;
	uint32 LastId;

	if (not InItemId or not GfDataItem::GetItemIdRange(FirstId, LastId, GfDataItem::GetItemType(InItemId)))
	{
		return GfHanaResult_BoxFull;
	}

	uint32 Count = 0;

	for (uint32 i = FirstId; i <= LastId; ++i)
	{
		Count += GfItemUtil::GetBoxItemCount(i);
	}

	if (Count == GfItemUtil::GetBoxItemMax(InItemId))
	{
		return GfHanaResult_BoxFull;
	}

	uint32 Crystal = GfDataHana::GetNeedRolePartsCrystal(InItemId);

	if (GfDataHana::GetCrystal() < Crystal)
	{
		return GfHanaResult_NotEnoughCrystals;
	}

	return GfHanaResult_OK;
}

GfHanaResult GfGameUtilHana::ExchangeAttributeParts(uint32 InItemId)
{
	uint32 FirstId;
	uint32 LastId;

	if (not InItemId or not GfDataItem::GetItemIdRange(FirstId, LastId, GfDataItem::GetItemType(InItemId)))
	{
		return GfHanaResult_BoxFull;
	}

	uint32 Count = 0;

	for (uint32 i = FirstId; i <= LastId; ++i)
	{
		Count += GfItemUtil::GetBoxItemCount(i);
	}

	if (Count == GfItemUtil::GetBoxItemMax(InItemId))
	{
		return GfHanaResult_BoxFull;
	}

	uint32 NeedCrystal = GfDataHana::GetNeedAttributePartsCrystal(InItemId);

	if (GfDataHana::GetCrystal() < NeedCrystal)
	{
		return GfHanaResult_NotEnoughCrystals;
	}

	GfDataHana::SetCrystal(GfDataHana::GetCrystal() - NeedCrystal);
	GfItemUtil::AddItemBox(InItemId, 1);

	return GfHanaResult_OK;
}

GfHanaResult GfGameUtilHana::IsExchangeAttributeParts(uint32 InItemId)
{
	uint32 FirstId;
	uint32 LastId;

	if (not InItemId or not GfDataItem::GetItemIdRange(FirstId, LastId, GfDataItem::GetItemType(InItemId)))
	{
		return GfHanaResult_BoxFull;
	}

	uint32 Count = 0;

	for (uint32 i = FirstId; i <= LastId; ++i)
	{
		Count += GfItemUtil::GetBoxItemCount(i);
	}

	if (Count == GfItemUtil::GetBoxItemMax(InItemId))
	{
		return GfHanaResult_BoxFull;
	}

	uint32 Crystal = GfDataHana::GetNeedAttributePartsCrystal(InItemId);

	if (GfDataHana::GetCrystal() < Crystal)
	{
		return GfHanaResult_NotEnoughCrystals;
	}

	return GfHanaResult_OK;
}

GfHanaResult GfGameUtilHana::ExchangeArtsEnhanceParts(uint32 InItemId)
{
	uint32 FirstId;
	uint32 LastId;

	if (not InItemId or not GfDataItem::GetItemIdRange(FirstId, LastId, GfDataItem::GetItemType(InItemId)))
	{
		return GfHanaResult_BoxFull;
	}

	uint32 Count = 0;

	for (uint32 i = FirstId; i <= LastId; ++i)
	{
		Count += GfItemUtil::GetBoxItemCount(i);
	}

	if (Count == GfItemUtil::GetBoxItemMax(InItemId))
	{
		return GfHanaResult_BoxFull;
	}

	uint32 NeedCrystal = GfDataHana::GetNeedArtsEnhancePartsCrystal(InItemId);

	if (GfDataHana::GetCrystal() < NeedCrystal)
	{
		return GfHanaResult_NotEnoughCrystals;
	}

	GfDataHana::SetCrystal(GfDataHana::GetCrystal() - NeedCrystal);
	GfItemUtil::AddItemBox(InItemId, 1);

	return GfHanaResult_OK;
}

GfHanaResult GfGameUtilHana::IsExchangeArtsEnhanceParts(uint32 InItemId)
{
	uint32 FirstId;
	uint32 LastId;

	if (not InItemId or not GfDataItem::GetItemIdRange(FirstId, LastId, GfDataItem::GetItemType(InItemId)))
	{
		return GfHanaResult_BoxFull;
	}

	uint32 Count = 0;

	for (uint32 i = FirstId; i <= LastId; ++i)
	{
		Count += GfItemUtil::GetBoxItemCount(i);
	}

	if (Count == GfItemUtil::GetBoxItemMax(InItemId))
	{
		return GfHanaResult_BoxFull;
	}

	uint32 Crystal = GfDataHana::GetNeedArtsEnhancePartsCrystal(InItemId);

	if (GfDataHana::GetCrystal() < Crystal)
	{
		return GfHanaResult_NotEnoughCrystals;
	}

	return GfHanaResult_OK;
}

GfHanaResult GfGameUtilHana::ExchangeSupportArtsParts(uint32 InItemId)
{
	uint32 FirstId;
	uint32 LastId;

	if (not InItemId or not GfDataItem::GetItemIdRange(FirstId, LastId, GfDataItem::GetItemType(InItemId)))
	{
		return GfHanaResult_BoxFull;
	}

	uint32 Count = 0;

	for (uint32 i = FirstId; i <= LastId; ++i)
	{
		Count += GfItemUtil::GetBoxItemCount(i);
	}

	if (Count == GfItemUtil::GetBoxItemMax(InItemId))
	{
		return GfHanaResult_BoxFull;
	}

	uint32 NeedCrystal = GfDataHana::GetNeedArtsCardPartsCrystal(InItemId);

	if (GfDataHana::GetCrystal() < NeedCrystal)
	{
		return GfHanaResult_NotEnoughCrystals;
	}

	GfDataHana::SetCrystal(GfDataHana::GetCrystal() - NeedCrystal);
	GfItemUtil::AddItemBox(InItemId, 1);

	return GfHanaResult_OK;
}

GfHanaResult GfGameUtilHana::IsExchangeSupportArtsParts(uint32 InItemId)
{
	uint32 FirstId;
	uint32 LastId;

	if (not InItemId or not GfDataItem::GetItemIdRange(FirstId, LastId, GfDataItem::GetItemType(InItemId)))
	{
		return GfHanaResult_BoxFull;
	}

	uint32 Count = 0;

	for (uint32 i = FirstId; i <= LastId; ++i)
	{
		Count += GfItemUtil::GetBoxItemCount(i);
	}

	if (Count == GfItemUtil::GetBoxItemMax(InItemId))
	{
		return GfHanaResult_BoxFull;
	}

	uint32 Crystal = GfDataHana::GetNeedArtsCardPartsCrystal(InItemId);

	if (GfDataHana::GetCrystal() < Crystal)
	{
		return GfHanaResult_NotEnoughCrystals;
	}

	return GfHanaResult_OK;
}

GfHanaResult GfGameUtilHana::ExchangeSkillParts(uint32 InItemId)
{
	uint32 FirstId;
	uint32 LastId;

	if (not InItemId or not GfDataItem::GetItemIdRange(FirstId, LastId, GfDataItem::GetItemType(InItemId)))
	{
		return GfHanaResult_BoxFull;
	}

	uint32 Count = 0;

	for (uint32 i = FirstId; i <= LastId; ++i)
	{
		Count += GfItemUtil::GetBoxItemCount(i);
	}

	if (Count == GfItemUtil::GetBoxItemMax(InItemId))
	{
		return GfHanaResult_BoxFull;
	}

	uint32 NeedCrystal = GfDataHana::GetNeedSkillPartsCrystal(InItemId);

	if (GfDataHana::GetCrystal() < NeedCrystal)
	{
		return GfHanaResult_NotEnoughCrystals;
	}

	GfDataHana::SetCrystal(GfDataHana::GetCrystal() - NeedCrystal);
	GfItemUtil::AddItemBox(InItemId, 1);

	return GfHanaResult_OK;
}

GfHanaResult GfGameUtilHana::IsExchangeSkillParts(uint32 InItemId)
{
	uint32 FirstId;
	uint32 LastId;

	if (not InItemId or not GfDataItem::GetItemIdRange(FirstId, LastId, GfDataItem::GetItemType(InItemId)))
	{
		return GfHanaResult_BoxFull;
	}

	uint32 Count = 0;

	for (uint32 i = FirstId; i <= LastId; ++i)
	{
		Count += GfItemUtil::GetBoxItemCount(i);
	}

	if (Count == GfItemUtil::GetBoxItemMax(InItemId))
	{
		return GfHanaResult_BoxFull;
	}

	uint32 Crystal = GfDataHana::GetNeedSkillPartsCrystal(InItemId);

	if (GfDataHana::GetCrystal() < Crystal)
	{
		return GfHanaResult_NotEnoughCrystals;
	}

	return GfHanaResult_OK;
}

GfHanaResult GfGameUtilHana::IsEnableEquipRoleParts(uint32 InBladeId, uint32 InItemId)
{
	if (not GfDataHana::IsValid(InBladeId))
	{
		return GfHanaResult_InvalidHana;
	}

	if (not GfDataHana::IsEquipRoleParts(InBladeId, InItemId))
	{
		return GfHanaResult_InvalidParts;
	}

	if (not GfItemUtil::GetBoxItemCount(InItemId))
	{
		return GfHanaResult_NoItem;
	}

	GfItemHandle ItemHandle = GfItemBox::GetNoEquipItemHandle(InItemId);

	if (not ItemHandle)
	{
		return GfHanaResult_NoUnequippedItem;
	}

	GfHanaEquipData EquipData = GfDataHana::GetHanaEquipData(InBladeId);

	EquipData.RoleItemId = InItemId;
	EquipData.RoleItemHandle = ItemHandle;

	return CheckEquip(InBladeId, EquipData);
}

GfHanaResult GfGameUtilHana::ExecEquipRoleParts(uint32 InBladeId, uint32 InItemId, GfItemHandle InItemHandle)
{
	if (not GfDataHana::IsValid(InBladeId))
	{
		return GfHanaResult_InvalidHana;
	}

	if (not InItemId)
	{
		return GfHanaResult_RequiredItem;
	}

	GfHanaEquipData EquipData = GfDataHana::GetHanaEquipData(InBladeId);
	uint32 PrevItemId = EquipData.RoleItemId;
	GfItemHandle PrevItemHandle = EquipData.RoleItemHandle;

	if (InItemId)
	{
		if (not GfItemUtil::GetBoxItemCount(InItemId))
		{
			return GfHanaResult_NoItem;
		}

		if (not InItemHandle)
		{
			InItemHandle = GfItemBox::GetNoEquipItemHandle(InItemId);

			if (not InItemHandle)
			{
				return GfHanaResult_NoUnequippedItem;
			}
		}
	}

	EquipData.RoleItemId = InItemId;
	EquipData.RoleItemHandle = InItemHandle;

	GfHanaResult Result = CheckEquip(InBladeId, EquipData);

	if (Result != GfHanaResult_OK)
	{
		return Result;
	}

	if (InItemId)
	{
		GfItemBox::SetEquip(InItemId, InItemHandle, true);
	}

	if (PrevItemId)
	{
		if (PrevItemHandle)
		{
			GfItemBox::SetEquip(PrevItemId, PrevItemHandle, false);
		}
		else
		{
			GfItemUtil::AddItemBox(PrevItemId, 1);
		}
	}

	GfDataHana::SetEquipParts(InBladeId, EquipData);

	return GfHanaResult_OK;
}

GfHanaResult GfGameUtilHana::IsEnableEquipAttributeParts(uint32 InBladeId, uint32 InItemId)
{
	if (not GfDataHana::IsValid(InBladeId))
	{
		return GfHanaResult_InvalidHana;
	}

	if (not GfDataHana::IsEquipAttributeParts(InBladeId, InItemId))
	{
		return GfHanaResult_InvalidParts;
	}

	if (not GfItemUtil::GetBoxItemCount(InItemId))
	{
		return GfHanaResult_NoItem;
	}

	GfItemHandle ItemHandle = GfItemBox::GetNoEquipItemHandle(InItemId);

	if (not ItemHandle)
	{
		return GfHanaResult_NoUnequippedItem;
	}

	GfHanaEquipData EquipData = GfDataHana::GetHanaEquipData(InBladeId);

	EquipData.AttributeItemId = InItemId;
	EquipData.AttributeItemHandle = ItemHandle;

	return CheckEquip(InBladeId, EquipData);
}

GfHanaResult GfGameUtilHana::ExecEquipAttributeParts(uint32 InBladeId, uint32 InItemId, GfItemHandle InItemHandle)
{
	if (not GfDataHana::IsValid(InBladeId))
	{
		return GfHanaResult_InvalidHana;
	}

	if (not InItemId)
	{
		return GfHanaResult_RequiredItem;
	}

	GfHanaEquipData EquipData = GfDataHana::GetHanaEquipData(InBladeId);
	uint32 PrevItemId = EquipData.AttributeItemId;
	GfItemHandle PrevItemHandle = EquipData.AttributeItemHandle;

	if (InItemId)
	{
		if (not GfItemUtil::GetBoxItemCount(InItemId))
		{
			return GfHanaResult_NoItem;
		}

		if (not InItemHandle)
		{
			InItemHandle = GfItemBox::GetNoEquipItemHandle(InItemId);

			if (not InItemHandle)
			{
				return GfHanaResult_NoUnequippedItem;
			}
		}
	}

	EquipData.AttributeItemId = InItemId;
	EquipData.AttributeItemHandle = InItemHandle;

	GfHanaResult Result = CheckEquip(InBladeId, EquipData);

	if (Result != GfHanaResult_OK)
	{
		return Result;
	}

	if (InItemId)
	{
		GfItemBox::SetEquip(InItemId, InItemHandle, true);
	}

	if (PrevItemId)
	{
		if (PrevItemHandle)
		{
			GfItemBox::SetEquip(PrevItemId, PrevItemHandle, false);
		}
		else
		{
			GfItemUtil::AddItemBox(PrevItemId, 1);
		}
	}

	GfDataHana::SetEquipParts(InBladeId, EquipData);

	return GfHanaResult_OK;
}

GfHanaResult GfGameUtilHana::IsEnableEquipArtsEnhanceParts(uint32 InBladeId, uint32 InItemId, uint32 InIndex)
{
	if (not GfDataHana::IsValid(InBladeId))
	{
		return GfHanaResult_InvalidHana;
	}

	if (not GfDataHana::IsEquipArtsEnhanceParts(InBladeId, InItemId))
	{
		return GfHanaResult_InvalidParts;
	}

	if (not GfItemUtil::GetBoxItemCount(InItemId))
	{
		return GfHanaResult_NoItem;
	}

	GfItemHandle ItemHandle = GfItemBox::GetNoEquipItemHandle(InItemId);

	if (not ItemHandle)
	{
		return GfHanaResult_NoUnequippedItem;
	}

	GfHanaEquipData EquipData = GfDataHana::GetHanaEquipData(InBladeId);

	EquipData.ArtsEnhance[InIndex].ItemId = InItemId;
	EquipData.ArtsEnhance[InIndex].ItemHandle = ItemHandle.Value;
	EquipData.ArtsEnhance[InIndex].Id = ITM_HanaArtsEnh_Enhance(InItemId);

	return CheckEquip(InBladeId, EquipData);
}

GfHanaResult GfGameUtilHana::ExecEquipArtsEnhanceParts(uint32 InBladeId, uint32 InItemId, GfItemHandle InItemHandle, uint32 InIndex)
{
	if (not GfDataHana::IsValid(InBladeId))
	{
		return GfHanaResult_InvalidHana;
	}

	GfHanaEquipData EquipData = GfDataHana::GetHanaEquipData(InBladeId);
	uint32 PrevItemId = EquipData.ArtsEnhance[InIndex].ItemId;
	GfItemHandle PrevItemHandle;

	PrevItemHandle.Value = EquipData.ArtsEnhance[InIndex].ItemHandle;

	if (InItemId)
	{
		if (not GfItemUtil::GetBoxItemCount(InItemId))
		{
			return GfHanaResult_NoItem;
		}

		if (not InItemHandle)
		{
			InItemHandle = GfItemBox::GetNoEquipItemHandle(InItemId);

			if (not InItemHandle)
			{
				return GfHanaResult_NoUnequippedItem;
			}
		}
	}

	EquipData.ArtsEnhance[InIndex].ItemId = InItemId;
	EquipData.ArtsEnhance[InIndex].ItemHandle = InItemHandle.Value;
	EquipData.ArtsEnhance[InIndex].Id = ITM_HanaArtsEnh_Enhance(InItemId);

	GfHanaResult Result = CheckEquip(InBladeId, EquipData);

	if (Result != GfHanaResult_OK)
	{
		return Result;
	}

	if (InItemId)
	{
		GfItemBox::SetEquip(InItemId, InItemHandle, true);
	}

	if (PrevItemId)
	{
		if (PrevItemHandle)
		{
			GfItemBox::SetEquip(PrevItemId, PrevItemHandle, false);
		}
		else
		{
			GfItemUtil::AddItemBox(PrevItemId, 1);
		}
	}

	GfDataHana::SetEquipParts(InBladeId, EquipData);

	return GfHanaResult_OK;
}

GfHanaResult GfGameUtilHana::IsEnableEquipSupportArtsParts(uint32 InBladeId, uint32 InItemId, uint32 InIndex)
{
	if (not GfDataHana::IsValid(InBladeId))
	{
		return GfHanaResult_InvalidHana;
	}

	if (not GfDataHana::IsEquipSupportArtsParts(InBladeId, InItemId))
	{
		return GfHanaResult_InvalidParts;
	}

	if (not GfItemUtil::GetBoxItemCount(InItemId))
	{
		return GfHanaResult_NoItem;
	}

	GfItemHandle ItemHandle = GfItemBox::GetNoEquipItemHandle(InItemId);

	if (not ItemHandle)
	{
		return GfHanaResult_NoUnequippedItem;
	}

	if (GfDataHana::IsExistSameEffectSupportsArtsParts(InBladeId, InItemId, InIndex))
	{
		return GfHanaResult_SameEffect;
	}

	GfHanaEquipData EquipData = GfDataHana::GetHanaEquipData(InBladeId);

	EquipData.SupportArts[InIndex].ItemId = InItemId;
	EquipData.SupportArts[InIndex].ItemHandle = ItemHandle.Value;
	EquipData.SupportArts[InIndex].Id = ITM_HanaNArtsSet_NArts(InItemId);
	EquipData.SupportArts[InIndex].Rev = ITM_HanaNArtsSet_NArtsRecastRev(InItemId);

	return CheckEquip(InBladeId, EquipData);
}

GfHanaResult GfGameUtilHana::ExecEquipSupportArtsParts(uint32 InBladeId, uint32 InItemId, GfItemHandle InItemHandle, uint32 InIndex)
{
	if (not GfDataHana::IsValid(InBladeId))
	{
		return GfHanaResult_InvalidHana;
	}

	GfHanaEquipData EquipData = GfDataHana::GetHanaEquipData(InBladeId);
	uint32 PrevItemId = EquipData.SupportArts[InIndex].ItemId;
	GfItemHandle PrevItemHandle;

	PrevItemHandle.Value = EquipData.SupportArts[InIndex].ItemHandle;

	if (InItemId)
	{
		if (not GfItemUtil::GetBoxItemCount(InItemId))
		{
			return GfHanaResult_NoItem;
		}

		if (not InItemHandle)
		{
			InItemHandle = GfItemBox::GetNoEquipItemHandle(InItemId);

			if (not InItemHandle)
			{
				return GfHanaResult_NoUnequippedItem;
			}
		}
	}

	EquipData.SupportArts[InIndex].ItemId = InItemId;
	EquipData.SupportArts[InIndex].ItemHandle = InItemHandle.Value;
	EquipData.SupportArts[InIndex].Id = ITM_HanaNArtsSet_NArts(InItemId);
	EquipData.SupportArts[InIndex].Rev = ITM_HanaNArtsSet_NArtsRecastRev(InItemId);

	GfHanaResult Result = CheckEquip(InBladeId, EquipData);

	if (Result != GfHanaResult_OK)
	{
		return Result;
	}

	if (InItemId)
	{
		GfItemBox::SetEquip(InItemId, InItemHandle, true);
	}

	if (PrevItemId)
	{
		if (PrevItemHandle)
		{
			GfItemBox::SetEquip(PrevItemId, PrevItemHandle, false);
		}
		else
		{
			GfItemUtil::AddItemBox(PrevItemId, 1);
		}
	}

	GfDataHana::SetEquipParts(InBladeId, EquipData);

	return GfHanaResult_OK;
}

GfHanaResult GfGameUtilHana::IsEnableEquipSkillParts(uint32 InBladeId, uint32 InItemId, uint32 InIndex)
{
	if (not GfDataHana::IsValid(InBladeId))
	{
		return GfHanaResult_InvalidHana;
	}

	if (not GfDataHana::IsEquipSkillParts(InBladeId, InItemId))
	{
		return GfHanaResult_InvalidParts;
	}

	if (GfDataHana::IsExistSameEffectSkillParts(InBladeId, InItemId, InIndex, false))
	{
		return GfHanaResult_SameEffect;
	}

	if (not GfItemUtil::GetBoxItemCount(InItemId))
	{
		return GfHanaResult_NoItem;
	}

	GfItemHandle ItemHandle = GfItemBox::GetNoEquipItemHandle(InItemId);

	if (not ItemHandle)
	{
		return GfHanaResult_NoUnequippedItem;
	}

	GfHanaEquipData EquipData = GfDataHana::GetHanaEquipData(InBladeId);

	EquipData.SkillItemIds[InIndex] = InItemId;
	EquipData.SkillItemHandles[InIndex] = ItemHandle;

	return CheckEquip(InBladeId, EquipData);
}

GfHanaResult GfGameUtilHana::ExecEquipSkillParts(uint32 InBladeId, uint32 InItemId, GfItemHandle InItemHandle, uint32 InIndex)
{
	if (not GfDataHana::IsValid(InBladeId))
	{
		return GfHanaResult_InvalidHana;
	}

	GfHanaEquipData EquipData = GfDataHana::GetHanaEquipData(InBladeId);
	uint32 PrevItemId = EquipData.SkillItemIds[InIndex];
	GfItemHandle PrevItemHandle = EquipData.SkillItemHandles[InIndex];

	if (InItemId)
	{
		if (not GfItemUtil::GetBoxItemCount(InItemId))
		{
			return GfHanaResult_NoItem;
		}

		if (not InItemHandle)
		{
			InItemHandle = GfItemBox::GetNoEquipItemHandle(InItemId);

			if (not InItemHandle)
			{
				return GfHanaResult_NoUnequippedItem;
			}
		}
	}

	EquipData.SkillItemIds[InIndex] = InItemId;
	EquipData.SkillItemHandles[InIndex] = InItemHandle;

	GfHanaResult Result = CheckEquip(InBladeId, EquipData);

	if (Result != GfHanaResult_OK)
	{
		return Result;
	}

	if (InItemId)
	{
		GfItemBox::SetEquip(InItemId, InItemHandle, true);
	}

	if (PrevItemId)
	{
		if (PrevItemHandle)
		{
			GfItemBox::SetEquip(PrevItemId, PrevItemHandle, false);
		}
		else
		{
			GfItemUtil::AddItemBox(PrevItemId, 1);
		}
	}

	GfDataHana::SetEquipParts(InBladeId, EquipData);

	GfEventManager::CallEquipHanaSkill(InBladeId, InIndex, false);

	return GfHanaResult_OK;
}

GfHanaResult GfGameUtilHana::IsEnableEquipSkillExParts(uint32 InBladeId, uint32 InItemId, uint32 InIndex)
{
	if (not GfDataHana::IsValid(InBladeId))
	{
		return GfHanaResult_InvalidHana;
	}

	if (not GfDataHana::IsEquipSkillParts(InBladeId, InItemId))
	{
		return GfHanaResult_InvalidParts;
	}

	if (GfDataHana::IsExistSameEffectSkillParts(InBladeId, InItemId, InIndex, true))
	{
		return GfHanaResult_SameEffect;
	}

	if (not GfItemUtil::GetBoxItemCount(InItemId))
	{
		return GfHanaResult_NoItem;
	}

	GfItemHandle ItemHandle = GfItemBox::GetNoEquipItemHandle(InItemId);

	if (not ItemHandle)
	{
		return GfHanaResult_NoUnequippedItem;
	}

	GfHanaEquipData EquipData = GfDataHana::GetHanaEquipData(InBladeId);

	EquipData.SkillExItemIds[InIndex] = InItemId;
	EquipData.SkillExItemHandles[InIndex] = ItemHandle;

	return CheckEquip(InBladeId, EquipData);
}

GfHanaResult GfGameUtilHana::ExecEquipSkillExParts(uint32 InBladeId, uint32 InItemId, GfItemHandle InItemHandle, uint32 InIndex)
{
	if (not GfDataHana::IsValid(InBladeId))
	{
		return GfHanaResult_InvalidHana;
	}

	GfHanaEquipData EquipData = GfDataHana::GetHanaEquipData(InBladeId);
	uint32 PrevItemId = EquipData.SkillExItemIds[InIndex];
	GfItemHandle PrevItemHandle = EquipData.SkillExItemHandles[InIndex];

	if (InItemId)
	{
		if (not GfItemUtil::GetBoxItemCount(InItemId))
		{
			return GfHanaResult_NoItem;
		}

		if (not InItemHandle)
		{
			InItemHandle = GfItemBox::GetNoEquipItemHandle(InItemId);

			if (not InItemHandle)
			{
				return GfHanaResult_NoUnequippedItem;
			}
		}
	}

	EquipData.SkillExItemIds[InIndex] = InItemId;
	EquipData.SkillExItemHandles[InIndex] = InItemHandle;

	GfHanaResult Result = CheckEquip(InBladeId, EquipData);

	if (Result != GfHanaResult_OK)
	{
		return Result;
	}

	if (InItemId)
	{
		GfItemBox::SetEquip(InItemId, InItemHandle, true);
	}

	if (PrevItemId)
	{
		if (PrevItemHandle)
		{
			GfItemBox::SetEquip(PrevItemId, PrevItemHandle, false);
		}
		else
		{
			GfItemUtil::AddItemBox(PrevItemId, 1);
		}
	}

	GfDataHana::SetEquipParts(InBladeId, EquipData);

	GfEventManager::CallEquipHanaSkill(InBladeId, InIndex, true);

	return GfHanaResult_OK;
}

uint32 GfGameUtilHana::GetConvertToCrystal(uint32 InItemId)
{
	GfItemType ItemType = GfDataItem::GetItemType(InItemId);

	if (not mm::Math::IsWithin(ItemType, GfItemType_HanaRole, GfItemType_HanaSkill))
	{
		return 0;
	}

	return GfItemUtil::GetBoxItemCountNoEquip(InItemId);
}

GfHanaResult GfGameUtilHana::ExecConvertToCrystal(uint32 InItemId)
{
	GfItemType ItemType = GfDataItem::GetItemType(InItemId);

	if (not mm::Math::IsWithin(ItemType, GfItemType_HanaRole, GfItemType_HanaSkill))
	{
		return GfHanaResult_OK;
	}

	if (not GfItemUtil::GetBoxItemCountNoEquip(InItemId))
	{
		return GfHanaResult_NoItem;
	}

	GfItemUtil::DecItemBox(InItemId, 1);

	uint32 DustCrystal = GfDataHana::GetItemDustCrystal(InItemId);

	if (DustCrystal != 0)
	{
		GfGameUtil::AddCrystal(DustCrystal);
	}

	return GfHanaResult_OK;
}

void GfGameUtilHana::SetupDefaultParts(uint32 InBladeId)
{
	if (not GfDataHana::IsValid(InBladeId) or GfDataHana::GetHanaEquipData(InBladeId).RoleItemId)
	{
		return;
	}

	if (uint32 ItemId = GfDataHana::GetDefaultRoleParts(InBladeId))
	{
		uint32 FirstId;
		uint32 LastId;

		if (GfDataItem::GetItemIdRange(FirstId, LastId, GfDataItem::GetItemType(ItemId)))
		{
			uint32 TotalCount = 0;

			for (uint32 i = FirstId; i <= LastId; ++i)
			{
				TotalCount += GfItemUtil::GetBoxItemCount(i);
			}

			if (TotalCount == GfItemUtil::GetBoxItemMax(ItemId))
			{
				uint32 BestItemId = 0;
				uint32 BestCount = 0;

				for (uint32 i = FirstId; i <= LastId; ++i)
				{
					uint32 Count = GfItemUtil::GetBoxItemCount(i);

					if (Count > BestCount and GfItemBox::GetNoEquipItemHandle(i))
					{
						BestCount = Count;
						BestItemId = i;
					}
				}

				if (BestItemId)
				{
					GfItemUtil::DecItemBox(BestItemId, 1);
				}
			}
		}

		GfItemUtil::AddItemBox(ItemId, 1);

		ExecEquipRoleParts(InBladeId, ItemId, GfItemBox::GetNoEquipItemHandle(ItemId));
	}

	if (uint32 ItemId = GfDataHana::GetDefaultAttributeParts(InBladeId))
	{
		uint32 FirstId;
		uint32 LastId;

		if (GfDataItem::GetItemIdRange(FirstId, LastId, GfDataItem::GetItemType(ItemId)))
		{
			uint32 TotalCount = 0;

			for (uint32 i = FirstId; i <= LastId; ++i)
			{
				TotalCount += GfItemUtil::GetBoxItemCount(i);
			}

			if (TotalCount == GfItemUtil::GetBoxItemMax(ItemId))
			{
				uint32 BestItemId = 0;
				uint32 BestCount = 0;

				for (uint32 i = FirstId; i <= LastId; ++i)
				{
					uint32 Count = GfItemUtil::GetBoxItemCount(i);

					if (Count > BestCount and GfItemBox::GetNoEquipItemHandle(i))
					{
						BestCount = Count;
						BestItemId = i;
					}
				}

				if (BestItemId)
				{
					GfItemUtil::DecItemBox(BestItemId, 1);
				}
			}
		}

		GfItemUtil::AddItemBox(ItemId, 1);

		ExecEquipAttributeParts(InBladeId, ItemId, GfItemBox::GetNoEquipItemHandle(ItemId));
	}

	for (uint32 i = 0; i < GfDataHana::GetSupportArtsSlotCount(InBladeId); ++i)
	{
		if (uint32 ItemId = GfDataHana::GetDefaultSupportArtsParts(InBladeId, i))
		{
			uint32 FirstId;
			uint32 LastId;

			if (GfDataItem::GetItemIdRange(FirstId, LastId, GfDataItem::GetItemType(ItemId)))
			{
				uint32 TotalCount = 0;

				for (uint32 j = FirstId; j <= LastId; ++j)
				{
					TotalCount += GfItemUtil::GetBoxItemCount(j);
				}

				if (TotalCount == GfItemUtil::GetBoxItemMax(ItemId))
				{
					uint32 BestItemId = 0;
					uint32 BestCount = 0;

					for (uint32 j = FirstId; j <= LastId; ++j)
					{
						uint32 Count = GfItemUtil::GetBoxItemCount(j);

						if (Count > BestCount and GfItemBox::GetNoEquipItemHandle(j))
						{
							BestCount = Count;
							BestItemId = j;
						}
					}

					if (BestItemId)
					{
						GfItemUtil::DecItemBox(BestItemId, 1);
					}
				}
			}

			GfItemUtil::AddItemBox(ItemId, 1);

			ExecEquipSupportArtsParts(InBladeId, ItemId, GfItemBox::GetNoEquipItemHandle(ItemId), i);
		}
	}

	for (uint32 i = 0; i < GfDataHana::GetSkillSlotCount(InBladeId); ++i)
	{
		if (uint32 ItemId = GfDataHana::GetDefaultSkillParts(InBladeId, i))
		{
			uint32 FirstId;
			uint32 LastId;

			if (GfDataItem::GetItemIdRange(FirstId, LastId, GfDataItem::GetItemType(ItemId)))
			{
				uint32 TotalCount = 0;

				for (uint32 j = FirstId; j <= LastId; ++j)
				{
					TotalCount += GfItemUtil::GetBoxItemCount(j);
				}

				if (TotalCount == GfItemUtil::GetBoxItemMax(ItemId))
				{
					uint32 BestItemId = 0;
					uint32 BestCount = 0;

					for (uint32 j = FirstId; j <= LastId; ++j)
					{
						uint32 Count = GfItemUtil::GetBoxItemCount(j);

						if (Count > BestCount and GfItemBox::GetNoEquipItemHandle(j))
						{
							BestCount = Count;
							BestItemId = j;
						}
					}

					if (BestItemId)
					{
						GfItemUtil::DecItemBox(BestItemId, 1);
					}
				}
			}

			GfItemUtil::AddItemBox(ItemId, 1);

			ExecEquipSkillParts(InBladeId, ItemId, GfItemBox::GetNoEquipItemHandle(ItemId), i);
		}
	}
}

uint32 GfGameUtilHana::GetEmptyParts(uint32 InItemId)
{
	uint32 FirstId;
	uint32 LastId;

	if (not InItemId or not GfDataItem::GetItemIdRange(FirstId, LastId, GfDataItem::GetItemType(InItemId)))
	{
		return 0;
	}

	uint32 Count = 0;

	for (uint32 i = FirstId; i <= LastId; ++i)
	{
		Count += GfItemUtil::GetBoxItemCount(i);
	}

	return GfItemUtil::GetBoxItemMax(InItemId) - Count;
}
