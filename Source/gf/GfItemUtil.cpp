#include "GfItemUtil.h"

#include "GfBdat_ITM_BoosterList.h"
#include "GfBdat_ITM_CrystalList.h"
#include "GfBdat_ITM_FavoriteList.h"
#include "GfBdat_ITM_PreciousList.h"
#include "GfBdat_ITM_PreciousListIra.h"
#include "GfDataBlade.h"
#include "GfDataDriver.h"
#include "GfDataHana.h"
#include "GfDataItem.h"
#include "GfEventManager.h"
#include "GfGameCondition.h"
#include "GfGameManager.h"
#include "GfGameUtilShop.h"
#include "GfItemBox.h"
#include "GfSaveData.h"

#include "mm/InlineVector.h"

void GfItemUtil::GetInfo(mm::InlineVector<GfItem, 1024>& OutItems, GfItemType InItemType, bool bInNoEquip)
{
	bool bCanEquip = false;

	switch (InItemType)
	{
		case GfItemType_Accessory:
		case GfItemType_Orb:
		case GfItemType_HanaRole:
		case GfItemType_HanaAttribute:
		case GfItemType_HanaArtsEnhance:
		case GfItemType_HanaSupportArt:
		case GfItemType_HanaSkill:
			bCanEquip = true;
			break;
	}

	GfItemBoxIterator Iter;

	while (const GfItemData* ItemData = GfItemBox::Iterate(Iter, InItemType, false))
	{
		if (bCanEquip and bInNoEquip and ItemData->bEquip)
		{
			continue;
		}

		GfItem& Item = OutItems.Add();

		Item.Id = GfDataItem::GetItemId(*ItemData);
		Item.Handle = GfDataItem::GetItemHandle(*ItemData);
		Item.Count = ItemData->Count;

		if (ItemData->bEquip)
		{
			Item.EquipCharId = GetEquipChar(Item.Handle);
		}
	}
}

GfItemType GfItemUtil::GetType(uint32 InItemId)
{
	return GfDataItem::GetItemType(InItemId);
}

GfItemPrice GfItemUtil::GetPrice(uint32 InItemId, uint32 InShopId)
{
	GfItemPrice Price;

	Price.Base = GfDataItem::GetPrice(InItemId);
	Price.Buy = Price.Base;
	Price.Sell = Price.Base / 2;

	if (Price.Base)
	{
		Price.Buy = GfGameUtilShop::GetDiscountedPrice(InShopId, Price.Base);
		Price.BuyDevelopPoint = mm::Math::Max(mm::Math::Trunc(Price.Base / 100.0f), 1);
		Price.SellDevelopPoint = mm::Math::Max(mm::Math::Trunc(Price.Base / 800.0f), 1);
	}

	return Price;
}

uint32 GfItemUtil::GetEquipChar(GfItemHandle InItemHandle)
{
	for (uint32 i = GfDriverId_Rex; i <= GfDriverId_Metsu; ++i)
	{
		for (uint32 j = 0; j < GF_DRIVER_ACCESSORY_MAX; ++j)
		{
			if (InItemHandle == GfDataDriver::GetAccessoryItemHandle(i, j))
			{
				return i;
			}
		}
	}

	GfBladeIdList BladeIds;

	GfDataBlade::GetListRegular(BladeIds);
	GfDataBlade::GetListRare(BladeIds);
	GfDataBlade::GetListDlcRare(BladeIds);
	GfDataBlade::GetListCommon(BladeIds);

	for (uint16 BladeId : BladeIds)
	{
		uint32 OrbSlotCount = GfDataBlade::GetOrbSlotCount(BladeId);

		for (uint32 i = 0; i < OrbSlotCount; ++i)
		{
			if (InItemHandle == GfDataBlade::GetOrbItemHandle(BladeId, i))
			{
				return BladeId;
			}
		}
	}

	static constexpr uint32 HanaBladeIds[] =
	{
		GfBladeId_HanaJS,
		GfBladeId_HanaJK,
		GfBladeId_HanaJD,
	};

	for (uint32 HanaBladeId : HanaBladeIds)
	{
		const GfHanaEquipData& EquipData = GfDataHana::GetHanaEquipData(HanaBladeId);

		if (mm::OneOf(InItemHandle, EquipData.RoleItemHandle, EquipData.AttributeItemHandle))
		{
			return HanaBladeId;
		}

		for (uint32 i = 0; i < GF_HANA_ARTS_ENHANCE_MAX; ++i)
		{
			if (InItemHandle.Value == EquipData.ArtsEnhance[i].ItemHandle)
			{
				return HanaBladeId;
			}
		}

		for (uint32 i = 0; i < GF_HANA_SUPPORT_ARTS_MAX; ++i)
		{
			if (InItemHandle.Value == EquipData.SupportArts[i].ItemHandle)
			{
				return HanaBladeId;
			}
		}

		for (uint32 i = 0; i < GF_HANA_SKILL_MAX; ++i)
		{
			if (InItemHandle == EquipData.SkillItemHandles[i])
			{
				return HanaBladeId;
			}
		}

		for (uint32 i = 0; i < GF_HANA_SKILL_EX_MAX; ++i)
		{
			if (InItemHandle == EquipData.SkillExItemHandles[i])
			{
				return HanaBladeId;
			}
		}
	}

	return 0;
}

GfElapsedTime GfItemUtil::GetItemTime(uint32 InItemId, GfItemHandle InItemHandle)
{
	return GfItemBox::GetItemTime(InItemId, InItemHandle);
}

uint32 GfItemUtil::GetBoxItemCount(uint32 InItemId)
{
	return GfItemBox::CountItem(InItemId);
}

uint32 GfItemUtil::GetBoxItemCountNoEquip(uint32 InItemId)
{
	return GfItemBox::CountItemNoEquip(InItemId);
}

uint32 GfItemUtil::GetBoxItemCountByType(GfItemType InItemType)
{
	return GfItemBox::CountItemType(InItemType);
}

uint32 GfItemUtil::GetBoxItemCountByCategory(uint32 InCategory)
{
	GfItemType ItemType;

	if (mm::Math::IsWithin(InCategory, GfItemCategory_CollectionTree, GfItemCategory_CollectionMechanical))
	{
		ItemType = GfItemType_Collection;
	}
	else if (mm::Math::IsWithin(InCategory, GfItemCategory_FavoriteStapleFood, GfItemCategory_FavoriteTextile))
	{
		ItemType = GfItemType_Favorite;
	}
	else if (InCategory == GfItemCategory_Treasure)
	{
		ItemType = GfItemType_Treasure;
	}
	else if (mm::Math::IsWithin(InCategory, GfItemCategory_PreciousOwnerBonus, GfItemCategory_Precious))
	{
		ItemType = GfItemType_Precious;
	}
	else
	{
		return 0;
	}

	uint32 FirstId;
	uint32 LastId;

	if (not GfDataItem::GetItemIdRange(FirstId, LastId, ItemType))
	{
		return 0;
	}

	uint32 Count = 0;

	for (uint32 i = FirstId; i <= LastId; ++i)
	{
		if (GfDataItem::GetCategory(i) == InCategory)
		{
			Count += GetBoxItemCount(i);
		}
	}

	return Count;
}

uint32 GfItemUtil::GetBoxItemMax(uint32 InItemId)
{
	uint32 ItemMax = 0;

	switch (GetType(InItemId))
	{
		case GfItemType_Precious:
		{
			ItemMax = GfDataItem::IsPreciousEx(InItemId) ? ITM_PreciousListIra_ValueMax(InItemId) : ITM_PreciousList_ValueMax(InItemId);

			break;
		}
		case GfItemType_Favorite:
		{
			ItemMax = ITM_FavoriteList_ValueMax(InItemId);
			ItemMax += GfGameManager::GetOwnerBonus().Values[GfOwnerBonusType_FavoriteMax];

			break;
		}
		case GfItemType_CoreCrystal:
		{
			ItemMax = ITM_CrystalList_ValueMax(InItemId);

			break;
		}
		case GfItemType_Booster:
		{
			ItemMax = ITM_BoosterList_ValueMax(InItemId);

			if (not ItemMax)
			{
				ItemMax = 5;
			}

			ItemMax += GfGameManager::GetOwnerBonus().Values[GfOwnerBonusType_BoosterMax];

			break;
		}
		default:
		{
			ItemMax = GfItemBox::GetItemMax(InItemId);

			break;
		}
	}

	return mm::Math::Max(ItemMax, 1);
}

uint32 GfItemUtil::GetBoxItemMaxByType(GfItemType InItemType)
{
	return GfItemBox::GetItemTypeMax(InItemType);
}

uint32 GfItemUtil::GetBoxItemFree(uint32 InItemId)
{
	GfItemType ItemType = GetType(InItemId);

	if (IsStackable(ItemType))
	{
		return GetBoxItemMax(InItemId) - GetBoxItemCount(InItemId);
	}
	else
	{
		return GetBoxItemMaxByType(ItemType) - GetBoxItemCountByType(ItemType);
	}
}

uint32 GfItemUtil::GetBoxItemFreeByType(GfItemType InItemType)
{
	return GetBoxItemMaxByType(InItemType) - GetBoxItemCountByType(InItemType);
}

bool GfItemUtil::IsStackable(GfItemType InItemType)
{
	return GfItemBox::IsStackable(InItemType);
}

bool GfItemUtil::AddItemBox(uint32 InItemId, uint32 InCount)
{
	if (InCount == 0)
	{
		return false;
	}

	if (GfDataItem::IsNoMultiple(InItemId))
	{
		return false;
	}

	if (not GfItemBox::AddItem(InItemId, InCount))
	{
		return false;
	}

	GfDataItem::SetNoMultiple(InItemId, true);
	GfEventManager::CallItemAdd(InItemId, InCount);

	return true;
}

bool GfItemUtil::AddItemBoxSilent(uint32 InItemId, uint32 InCount)
{
	if (InCount == 0)
	{
		return false;
	}

	if (GfDataItem::IsNoMultiple(InItemId))
	{
		return false;
	}

	if (not GfItemBox::AddItem(InItemId, InCount))
	{
		return false;
	}

	GfDataItem::SetNoMultiple(InItemId, true);

	return true;
}

bool GfItemUtil::DecItemBox(uint32 InItemId, uint32 InCount)
{
	if (InCount == 0)
	{
		return false;
	}

	if (not GfItemBox::DecItem(InItemId, InCount))
	{
		return false;
	}

	GfEventManager::CallItemAdd(InItemId, mm::Math::Neg(InCount));

	return true;
}

bool GfItemUtil::DecItemBox(uint32 InItemId, GfItemHandle InItemHandle)
{
	if (not GfItemBox::DecItem(InItemId, InItemHandle))
	{
		return false;
	}

	GfEventManager::CallItemAdd(InItemId, -1);

	return true;
}

bool GfItemUtil::IsEnableAddItemBox(uint32 InItemId, uint32 InCount)
{
	if (InCount == 0)
	{
		return false;
	}

	return InCount <= GetBoxItemFree(InItemId);
}

bool GfItemUtil::IsEnableDecItemBox(uint32 InItemId, uint32 InCount)
{
	if (InCount == 0)
	{
		return false;
	}

	return InCount <= GetBoxItemCount(InItemId);
}

bool GfItemUtil::IsValidCrystal(uint32 InItemId)
{
	if (GetType(InItemId) == GfItemType_CoreCrystal)
	{
		uint32 ConditionId = ITM_CrystalList_Condition(InItemId);

		return not ConditionId or GfGameCondition::IsCondition(ConditionId);
	}

	return true;
}

bool GfItemUtil::IsPrecious(uint32 InItemId)
{
	return GetType(InItemId) == GfItemType_Precious;
}
