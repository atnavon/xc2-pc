#include "GfMenuItemUtil.h"

#include "GfBdat_ITM_HanaAssist.h"
#include "GfBdat_ITM_OrbEquip.h"
#include "GfBdat_ITM_PcEquip.h"
#include "GfDataBlade.h"
#include "GfDataDriver.h"
#include "GfDataHana.h"
#include "GfDataItem.h"
#include "GfDataMenu.h"
#include "GfDataUtil.h"
#include "GfEquipUtil.h"
#include "GfItemCommon.h"
#include "GfItemUtil.h"
#include "GfMenuCommon.h"
#include "GfOrbRecipeUtil.h"
#include "GfSaveData.h"

#include "bdat/Sheet.h"

#include "ui/Str.h"

bool GfMenuItemUtil::CanBuyItem(uint32 InItemId, uint32 InShopId)
{
	GfItemPrice ItemPrice = GfItemUtil::GetPrice(InItemId, InShopId);

	if (GfDataUtil::GetMoney() < ItemPrice.Buy)
	{
		return false;
	}

	return GfItemUtil::GetBoxItemFree(InItemId) > 0;
}

bool GfMenuItemUtil::CanSellItem(uint32 InItemId, uint32 InShopId)
{
	if (GfDataUtil::GetMoney() >= GF_GOLD_MAX)
	{
		return false;
	}

	return GfDataItem::IsEnableSell(InItemId);
}

bool GfMenuItemUtil::CanSellItemType(GfItemType InItemType)
{
	switch (InItemType)
	{
		case GfItemType_WeaponChip:
		case GfItemType_Accessory:
		case GfItemType_Orb:
		case GfItemType_Salvage:
		case GfItemType_Collection:
		case GfItemType_Treasure:
		case GfItemType_EmptyOrb:
		case GfItemType_Favorite:
		case GfItemType_CoreCrystal:
		case GfItemType_Booster:
			return true;
	}

	return false;
}

GfMenuCanCreateOrbResult GfMenuItemUtil::CanCreateOrb(uint32 InEmptyOrbItemId)
{
	uint32 RecipeId = GfOrbRecipeUtil::GetRecipe(InEmptyOrbItemId);

	if (not RecipeId)
	{
		return GfMenuCanCreateOrbResult_NoRecipe;
	}

	if (not GfOrbRecipeUtil::IsEnableRecipe(RecipeId))
	{
		return GfMenuCanCreateOrbResult_NotEnoughMaterials;
	}

	if (GfItemUtil::GetBoxItemFreeByType(GfItemType_Orb) == 0)
	{
		return GfMenuCanCreateOrbResult_BoxFull;
	}

	return GfMenuCanCreateOrbResult_OK;
}

bool GfMenuItemUtil::GetIconIndex(GfItemType InItemType, uint32 InCategory, uint32& OutIconIndex, bool bInNoCategory)
{
	if (not bInNoCategory and InCategory != 0)
	{
		switch (InItemType)
		{
			case GfItemType_Accessory:
				OutIconIndex = 35 + InCategory;
				return true;
			case GfItemType_Collection:
			case GfItemType_Favorite:
				OutIconIndex = 12 + InCategory;
				return true;
		}
	}

	switch (InItemType)
	{
		case GfItemType_WeaponChip:
			OutIconIndex = 0;
			return true;
		case GfItemType_Accessory:
			OutIconIndex = 1;
			return true;
		case GfItemType_Orb:
			OutIconIndex = 2;
			return true;
		case GfItemType_Weapon:
			OutIconIndex = 3;
			return true;
		case GfItemType_Salvage:
			OutIconIndex = 3;
			return true;
		case GfItemType_Precious:
			OutIconIndex = 4;
			return true;
		case GfItemType_Collection:
			OutIconIndex = 5;
			return true;
		case GfItemType_Treasure:
			OutIconIndex = 6;
			return true;
		case GfItemType_EmptyOrb:
			OutIconIndex = 7;
			return true;
		case GfItemType_Favorite:
			OutIconIndex = 8;
			return true;
		case GfItemType_CoreCrystal:
			OutIconIndex = 9;
			return true;
		case GfItemType_Booster:
			OutIconIndex = 11;
			return true;
		case GfItemType_HealPotion:
			OutIconIndex = 12;
			return true;
		case GfItemType_Info:
			OutIconIndex = 12;
			return true;
		case GfItemType_Event:
			OutIconIndex = 13;
			return true;
		case GfItemType_HanaRole:
			OutIconIndex = 46;
			return true;
		case GfItemType_HanaAttribute:
			OutIconIndex = 47;
			return true;
		case GfItemType_HanaArtsEnhance:
			OutIconIndex = 48;
			return true;
		case GfItemType_HanaSupportArt:
			OutIconIndex = 49;
			return true;
		case GfItemType_HanaSkill:
			OutIconIndex = 50;
			return true;
	}

	return false;
}

bool GfMenuItemUtil::ConvShopIcon(uint32 InShopIconId, GfItemType& OutItemType, uint32& OutCategory)
{
	struct ShopIconData
	{
		uint32 ShopIconId;
		GfItemType ItemType;
		uint32 Category;
	};

	static constexpr ShopIconData IconDatas[] =
	{
		{ 428, GfItemType_Salvage, 0 },
		{ 429, GfItemType_Info, 0 },
		{ 430, GfItemType_WeaponChip, 0 },
		{ 432, GfItemType_Orb, 0 },
		{ 434, GfItemType_Favorite, 12 },
		{ 435, GfItemType_Favorite, 13 },
		{ 436, GfItemType_Favorite, 14 },
		{ 437, GfItemType_Favorite, 15 },
		{ 438, GfItemType_Favorite, 16 },
		{ 439, GfItemType_Favorite, 17 },
		{ 440, GfItemType_Favorite, 18 },
		{ 441, GfItemType_Favorite, 19 },
		{ 442, GfItemType_Favorite, 20 },
		{ 443, GfItemType_Favorite, 21 },
		{ 444, GfItemType_Favorite, 22 },
		{ 445, GfItemType_Favorite, 23 },
		{ 446, GfItemType_Accessory, 0 },
	};

	for (uint32 i = 0; i < mm::CountOf(IconDatas); ++i)
	{
		if (IconDatas[i].ShopIconId == InShopIconId)
		{
			OutItemType = IconDatas[i].ItemType;
			OutCategory = IconDatas[i].Category;

			return true;
		}
	}

	return false;
}

ui::Str GfMenuItemUtil::GetItemName(GfItemType InItemType, uint32 InItemId)
{
	const bdat::Sheet* ItemSheet = GfDataMenu::GetItemSheet(InItemType, InItemId);
	const bdat::Sheet* TextSheet = GfDataMenu::GetItemTextSheet(InItemType);

	if (ItemSheet and TextSheet and ItemSheet->IsValidRowId(InItemId))
	{
		uint32 TextId = ItemSheet->GetUInt16("Name", InItemId);

		if (TextId and TextSheet->IsValidRowId(TextId))
		{
			return ui::Str(TextSheet, TextId);
		}
	}

	return ui::Str();
}

bool GfMenuItemUtil::IsModelChangeItem(uint32 InItemId, uint32 InObjId)
{
	uint32 ChangeObjId = 0;

	switch (GfDataItem::GetItemType(InItemId))
	{
		case GfItemType_Accessory:
			ChangeObjId = ITM_PcEquip_Driver(InItemId);
			break;
		case GfItemType_Orb:
			ChangeObjId = ITM_OrbEquip_Blade(InItemId);
			break;
		case GfItemType_HanaSkill:
			ChangeObjId = ITM_HanaAssist_Blade(InItemId);
			break;
	}

	return ChangeObjId != 0 and ChangeObjId == InObjId;
}

uint32 GfMenuItemUtil::GetAccessorySlotCount(uint32 InDriverId)
{
	return GfDataDriver::IsAccessoryExEnable(InDriverId) ? 3 : 2;
}

uint32 GfMenuItemUtil::GetEquipErrorWindowId(GfMenuCanEquipResult InResult)
{
	switch (InResult)
	{
		case GfMenuCanEquipResult_EquippedBySelf:
			return GfMenuErrorId_AlreadyEquipped;
		case GfMenuCanEquipResult_EquippedByOther:
			return GfMenuErrorId_EquippedByOtherDriver;
		case GfMenuCanEquipResult_InvalidDriver:
			return GfMenuErrorId_CannotBeEquippedByDriver;
		case GfMenuCanEquipResult_InvalidEnhance:
			return GfMenuErrorId_CannotEquipSameEffect;
	}

	return 0;
}

GfMenuCanEquipResult GfMenuItemUtil::CanEquipAccessory(uint32 InItemId, GfItemHandle InItemHandle, uint32 InDriverId, uint32 InSlotIndex)
{
	if (not InDriverId)
	{
		return GfMenuCanEquipResult_OK;
	}

	GfEquipResult EquipResult = GfEquipUtil::GetEquipAccessoryResult(InDriverId, InSlotIndex, InItemId);

	if (EquipResult == GfEquipResult_OK)
	{
		if (IsModelChangeItem(InItemId, InDriverId))
		{
			uint32 SlotCount = GetAccessorySlotCount(InDriverId);

			for (uint32 i = 0; i < SlotCount; ++i)
			{
				if (i == InSlotIndex)
				{
					continue;
				}

				uint32 EquipItemId = GfDataDriver::GetAccessoryItemId(InDriverId, i);

				if (IsModelChangeItem(EquipItemId, InDriverId))
				{
					return GfMenuCanEquipResult_InvalidModelChange;
				}
			}
		}

		if (uint32 EquipDriverId = SearchEquipAccessory(InItemId, InItemHandle))
		{
			if (EquipDriverId == InDriverId)
			{
				return GfMenuCanEquipResult_EquippedBySelf;
			}
			else
			{
				return GfMenuCanEquipResult_EquippedByOther;
			}
		}
	}
	else if (mm::OneOf(EquipResult, GfEquipResult_DuplicateEnhanceCategory, GfEquipResult_DuplicateEnhanceEffect))
	{
		uint32 EquipDriverId = SearchEquipAccessory(InItemId, InItemHandle);

		if (EquipDriverId == InDriverId)
		{
			return GfMenuCanEquipResult_EquippedBySelf;
		}
		else
		{
			return GfMenuCanEquipResult_InvalidEnhance;
		}
	}
	else if (EquipResult == GfEquipResult_InvalidDriver)
	{
		return GfMenuCanEquipResult_InvalidDriver;
	}
	else if (EquipResult == GfEquipResult_NoItem)
	{
		uint32 SlotCount = GetAccessorySlotCount(InDriverId);

		for (uint32 i = 0; i < SlotCount; ++i)
		{
			if (uint32 SlotItemId = GfDataDriver::GetAccessoryItemId(InDriverId, i))
			{
				if (SlotItemId == InItemId)
				{
					GfItemHandle SlotItemHandle = GfDataDriver::GetAccessoryItemHandle(InDriverId, i);

					if (SlotItemHandle == InItemHandle)
					{
						return GfMenuCanEquipResult_EquippedBySelf;
					}
				}
			}
		}

		return GfMenuCanEquipResult_EquippedByOther;
	}

	return GfMenuCanEquipResult_OK;
}

GfMenuCanEquipResult GfMenuItemUtil::CanEquipOrb(uint32 InItemId, GfItemHandle InItemHandle, uint32 InBladeId, uint32 InSlotIndex)
{
	if (not InBladeId)
	{
		return GfMenuCanEquipResult_OK;
	}

	GfEquipResult EquipResult = GfEquipUtil::GetEquipOrbResult(InBladeId, InSlotIndex, InItemId);

	if (EquipResult == GfEquipResult_OK)
	{
		if (IsModelChangeItem(InItemId, InBladeId))
		{
			uint32 SlotCount = GfDataBlade::GetOrbSlotCount(InBladeId);

			for (uint32 i = 0; i < SlotCount; ++i)
			{
				if (i == InSlotIndex)
				{
					continue;
				}

				uint32 EquipItemId = GfDataBlade::GetOrbItemId(InBladeId, i);

				if (IsModelChangeItem(EquipItemId, InBladeId))
				{
					return GfMenuCanEquipResult_InvalidModelChange;
				}
			}
		}

		if (uint32 EquipBladeId = SearchEquipOrb(InItemId, InItemHandle))
		{
			if (EquipBladeId == InBladeId)
			{
				return GfMenuCanEquipResult_EquippedBySelf;
			}
			else
			{
				return GfMenuCanEquipResult_EquippedByOther;
			}
		}
	}
	else if (mm::OneOf(EquipResult, GfEquipResult_DuplicateEnhanceCategory, GfEquipResult_DuplicateEnhanceEffect))
	{
		uint32 EquipBladeId = SearchEquipOrb(InItemId, InItemHandle);

		if (EquipBladeId == InBladeId)
		{
			return GfMenuCanEquipResult_EquippedBySelf;
		}
		else
		{
			return GfMenuCanEquipResult_InvalidEnhance;
		}
	}
	else if (EquipResult == GfEquipResult_InvalidDriver)
	{
		return GfMenuCanEquipResult_InvalidDriver;
	}
	else if (EquipResult == GfEquipResult_NoItem)
	{
		uint32 SlotCount = GfDataBlade::GetOrbSlotCount(InBladeId);

		for (uint32 i = 0; i < SlotCount; ++i)
		{
			if (uint32 SlotItemId = GfDataBlade::GetOrbItemId(InBladeId, i))
			{
				if (SlotItemId == InItemId)
				{
					GfItemHandle SlotItemHandle = GfDataBlade::GetOrbItemHandle(InBladeId, i);

					if (SlotItemHandle == InItemHandle)
					{
						return GfMenuCanEquipResult_EquippedBySelf;
					}
				}
			}
		}

		return GfMenuCanEquipResult_EquippedByOther;
	}

	return GfMenuCanEquipResult_OK;
}

uint32 GfMenuItemUtil::SearchEquipAccessory(uint32 InItemId, GfItemHandle InItemHandle, uint32* OutSlotIndex)
{
	GfDriverIdList DriverIds;

	GfDataDriver::GetListEquip(DriverIds);

	for (uint32 DriverId : DriverIds)
	{
		uint32 SlotCount = GetAccessorySlotCount(DriverId);

		for (uint32 i = 0; i < SlotCount; ++i)
		{
			if (uint32 SlotItemId = GfDataDriver::GetAccessoryItemId(DriverId, i))
			{
				if (SlotItemId == InItemId)
				{
					GfItemHandle SlotItemHandle = GfDataDriver::GetAccessoryItemHandle(DriverId, i);

					if (SlotItemHandle == InItemHandle)
					{
						if (OutSlotIndex)
						{
							*OutSlotIndex = i;
						}

						return DriverId;
					}
				}
			}
		}
	}

	return 0;
}

uint32 GfMenuItemUtil::SearchEquipOrb(uint32 InItemId, GfItemHandle InItemHandle, uint32* OutSlotIndex)
{
	GfBladeIdList BladeIds;

	GfDataBlade::GetListRegular(BladeIds);
	GfDataBlade::GetListRare(BladeIds);
	GfDataBlade::GetListDlcRare(BladeIds);
	GfDataBlade::GetListCommon(BladeIds);

	for (uint32 BladeId : BladeIds)
	{
		uint32 SlotCount = GfDataBlade::GetOrbSlotCount(BladeId);

		for (uint32 i = 0; i < SlotCount; ++i)
		{
			if (uint32 SlotItemId = GfDataBlade::GetOrbItemId(BladeId, i))
			{
				if (SlotItemId == InItemId)
				{
					GfItemHandle SlotItemHandle = GfDataBlade::GetOrbItemHandle(BladeId, i);

					if (SlotItemHandle == InItemHandle)
					{
						if (OutSlotIndex)
						{
							*OutSlotIndex = i;
						}

						return BladeId;
					}
				}
			}
		}
	}

	return 0;
}

uint32 GfMenuItemUtil::SearchEquipHanaParts(uint32 InPartsId, uint32 InItemId, GfItemHandle InItemHandle)
{
	if (not InItemId)
	{
		return 0;
	}

	GfBladeIdList BladeIds;

	GfDataBlade::GetListRegular(BladeIds);

	for (uint32 BladeId : BladeIds)
	{
		if (not BladeId or not GfDataHana::IsValid(BladeId))
		{
			continue;
		}

		const GfHanaEquipData& EquipData = GfDataHana::GetHanaEquipData(BladeId);

		switch (InPartsId)
		{
			case GfMenuHanaPartsId_Role:
			{
				if (EquipData.RoleItemId == InItemId and EquipData.RoleItemHandle == InItemHandle)
				{
					return BladeId;
				}

				break;
			}
			case GfMenuHanaPartsId_Attribute:
			{
				if (EquipData.AttributeItemId == InItemId and EquipData.AttributeItemHandle == InItemHandle)
				{
					return BladeId;
				}

				break;
			}
			case GfMenuHanaPartsId_SupportArt1:
			case GfMenuHanaPartsId_SupportArt2:
			case GfMenuHanaPartsId_SupportArt3:
			{
				for (uint32 i = 0; i < GF_HANA_SUPPORT_ARTS_MAX; ++i)
				{
					if (EquipData.SupportArts[i].ItemId == InItemId and EquipData.SupportArts[i].ItemHandle == InItemHandle.Value)
					{
						return BladeId;
					}
				}

				break;
			}
			case GfMenuHanaPartsId_Skill1:
			case GfMenuHanaPartsId_Skill2:
			case GfMenuHanaPartsId_Skill3:
			case GfMenuHanaPartsId_SkillEx1:
			case GfMenuHanaPartsId_SkillEx2:
			case GfMenuHanaPartsId_SkillEx3:
			{
				for (uint32 i = 0; i < GF_HANA_SKILL_MAX; ++i)
				{
					if (EquipData.SkillItemIds[i] == InItemId and EquipData.SkillItemHandles[i] == InItemHandle)
					{
						return BladeId;
					}
				}

				for (uint32 i = 0; i < GF_HANA_SKILL_EX_MAX; ++i)
				{
					if (EquipData.SkillExItemIds[i] == InItemId and EquipData.SkillExItemHandles[i] == InItemHandle)
					{
						return BladeId;
					}
				}

				break;
			}
			case GfMenuHanaPartsId_ArtsEnhance1:
			case GfMenuHanaPartsId_ArtsEnhance2:
			case GfMenuHanaPartsId_ArtsEnhance3:
			{
				for (uint32 i = 0; i < GF_HANA_ARTS_ENHANCE_MAX; ++i)
				{
					if (EquipData.ArtsEnhance[i].ItemId == InItemId and EquipData.ArtsEnhance[i].ItemHandle == InItemHandle.Value)
					{
						return BladeId;
					}
				}

				break;
			}
		}
	}

	return 0;
}
