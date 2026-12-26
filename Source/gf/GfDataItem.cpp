#include "GfDataItem.h"

#include "GfBdat_BTL_HealPot.h"
#include "GfBdat_ITM_BoosterList.h"
#include "GfBdat_ITM_CollectionList.h"
#include "GfBdat_ITM_CrystalList.h"
#include "GfBdat_ITM_EventList.h"
#include "GfBdat_ITM_FavoriteList.h"
#include "GfBdat_ITM_HanaArtsEnh.h"
#include "GfBdat_ITM_HanaAssist.h"
#include "GfBdat_ITM_HanaAtr.h"
#include "GfBdat_ITM_HanaNArtsSet.h"
#include "GfBdat_ITM_HanaRole.h"
#include "GfBdat_ITM_InfoList.h"
#include "GfBdat_ITM_Orb.h"
#include "GfBdat_ITM_OrbEquip.h"
#include "GfBdat_ITM_PcEquip.h"
#include "GfBdat_ITM_PcWpn.h"
#include "GfBdat_ITM_PcWpnChip.h"
#include "GfBdat_ITM_PreciousList.h"
#include "GfBdat_ITM_PreciousListIra.h"
#include "GfBdat_ITM_SalvageList.h"
#include "GfBdat_ITM_TresureList.h"
#include "GfBdat_MSG_itm_booster.h"
#include "GfBdat_MSG_itm_collection.h"
#include "GfBdat_MSG_itm_crystal.h"
#include "GfBdat_MSG_itm_evt.h"
#include "GfBdat_MSG_itm_favorite.h"
#include "GfBdat_MSG_itm_hana_atr_ms.h"
#include "GfBdat_MSG_itm_hana_narts_set_ms.h"
#include "GfBdat_MSG_itm_hana_role_ms.h"
#include "GfBdat_MSG_itm_info.h"
#include "GfBdat_MSG_itm_orb.h"
#include "GfBdat_MSG_itm_pcequip.h"
#include "GfBdat_MSG_itm_pcwpnchip_ms.h"
#include "GfBdat_MSG_itm_precious.h"
#include "GfBdat_MSG_itm_salvage.h"
#include "GfBdat_MSG_itm_tresure.h"
#include "GfDataFlags.h"
#include "GfDataManager.h"
#include "GfItemCommon.h"
#include "GfSaveData.h"

#include "bdat/Sheet.h"

#include "ui/Str.h"

GfItemBoxData& GfDataItem::GetItemBox()
{
	return GfDataManager::GetGameData().ItemBox;
}

GfItemBoxExData& GfDataItem::GetItemBoxEx()
{
	return GfDataManager::GetGameData().ItemBoxEx;
}

bool GfDataItem::GetItemIdRange(uint32& OutFirstId, uint32& OutLastId, GfItemType InItemType)
{
	switch (InItemType)
	{
		case GfItemType_WeaponChip:
			OutFirstId = ITM_PcWpnChip->GetFirstRowId();
			OutLastId = ITM_PcWpnChip->GetLastRowId();
			return true;
		case GfItemType_Accessory:
			OutFirstId = ITM_PcEquip->GetFirstRowId();
			OutLastId = ITM_PcEquip->GetLastRowId();
			return true;
		case GfItemType_Orb:
			OutFirstId = ITM_OrbEquip->GetFirstRowId();
			OutLastId = ITM_OrbEquip->GetLastRowId();
			return true;
		case GfItemType_Salvage:
			OutFirstId = ITM_SalvageList->GetFirstRowId();
			OutLastId = ITM_SalvageList->GetLastRowId();
			return true;
		case GfItemType_Precious:
			OutFirstId = ITM_PreciousList->GetFirstRowId();
			OutLastId = ITM_PreciousListIra->GetLastRowId();
			return true;
		case GfItemType_Collection:
			OutFirstId = ITM_CollectionList->GetFirstRowId();
			OutLastId = ITM_CollectionList->GetLastRowId();
			return true;
		case GfItemType_Treasure:
			OutFirstId = ITM_TresureList->GetFirstRowId();
			OutLastId = ITM_TresureList->GetLastRowId();
			return true;
		case GfItemType_EmptyOrb:
			OutFirstId = ITM_Orb->GetFirstRowId();
			OutLastId = ITM_Orb->GetLastRowId();
			return true;
		case GfItemType_Favorite:
			OutFirstId = ITM_FavoriteList->GetFirstRowId();
			OutLastId = ITM_FavoriteList->GetLastRowId();
			return true;
		case GfItemType_CoreCrystal:
			OutFirstId = ITM_CrystalList->GetFirstRowId();
			OutLastId = ITM_CrystalList->GetLastRowId();
			return true;
		case GfItemType_Booster:
			OutFirstId = ITM_BoosterList->GetFirstRowId();
			OutLastId = ITM_BoosterList->GetLastRowId();
			return true;
		case GfItemType_Info:
			OutFirstId = ITM_InfoList->GetFirstRowId();
			OutLastId = ITM_InfoList->GetLastRowId();
			return true;
		case GfItemType_Event:
			OutFirstId = ITM_EventList->GetFirstRowId();
			OutLastId = ITM_EventList->GetLastRowId();
			return true;
		case GfItemType_HanaRole:
			OutFirstId = ITM_HanaRole->GetFirstRowId();
			OutLastId = ITM_HanaRole->GetLastRowId();
			return true;
		case GfItemType_HanaAttribute:
			OutFirstId = ITM_HanaAtr->GetFirstRowId();
			OutLastId = ITM_HanaAtr->GetLastRowId();
			return true;
		case GfItemType_HanaArtsEnhance:
			OutFirstId = ITM_HanaArtsEnh->GetFirstRowId();
			OutLastId = ITM_HanaArtsEnh->GetLastRowId();
			return true;
		case GfItemType_HanaSupportArt:
			OutFirstId = ITM_HanaNArtsSet->GetFirstRowId();
			OutLastId = ITM_HanaNArtsSet->GetLastRowId();
			return true;
		case GfItemType_HanaSkill:
			OutFirstId = ITM_HanaAssist->GetFirstRowId();
			OutLastId = ITM_HanaAssist->GetLastRowId();
			return true;
	}

	MM_UNREACHABLE();
}

uint32 GfDataItem::GetItemId(const GfItemData& InItemData)
{
	uint32 FirstId;
	uint32 LastId;

	if (not GetItemIdRange(FirstId, LastId, GetItemType(InItemData)))
	{
		return 0;
	}

	return FirstId + InItemData.Index - 1;
}

GfItemHandle GfDataItem::GetItemHandle(const GfItemData& InItemData)
{
	GfItemHandle Handle;

	Handle.Type = InItemData.Type;
	Handle.Serial = InItemData.Serial;

	return Handle;
}

GfItemType GfDataItem::GetItemType(const GfItemData& InItemData)
{
	return GfItemType(InItemData.Type);
}

bool GfDataItem::GetItemType(GfItemType& OutItemType, uint32& OutItemIndex, uint32 InItemId)
{
	if (not InItemId)
	{
		return false;
	}

	if (InItemId <= ITM_PcEquip->GetLastRowId())
	{
		OutItemType = GfItemType_Accessory;
		OutItemIndex = (InItemId - ITM_PcEquip->GetFirstRowId()) + 1;

		return true;
	}

	if (InItemId <= ITM_PcWpn->GetLastRowId())
	{
		OutItemType = GfItemType_Weapon;
		OutItemIndex = (InItemId - ITM_PcWpn->GetFirstRowId()) + 1;

		return true;
	}

	if (InItemId <= ITM_PcWpnChip->GetLastRowId())
	{
		OutItemType = GfItemType_WeaponChip;
		OutItemIndex = (InItemId - ITM_PcWpnChip->GetFirstRowId()) + 1;

		return true;
	}

	if (InItemId <= ITM_Orb->GetLastRowId())
	{
		OutItemType = GfItemType_EmptyOrb;
		OutItemIndex = (InItemId - ITM_Orb->GetFirstRowId()) + 1;

		return true;
	}

	if (InItemId <= ITM_OrbEquip->GetLastRowId())
	{
		OutItemType = GfItemType_Orb;
		OutItemIndex = (InItemId - ITM_OrbEquip->GetFirstRowId()) + 1;

		return true;
	}

	if (InItemId <= ITM_SalvageList->GetLastRowId())
	{
		OutItemType = GfItemType_Salvage;
		OutItemIndex = (InItemId - ITM_SalvageList->GetFirstRowId()) + 1;

		return true;
	}

	if (InItemId <= ITM_PreciousListIra->GetLastRowId())
	{
		OutItemType = GfItemType_Precious;
		OutItemIndex = (InItemId - ITM_PreciousList->GetFirstRowId()) + 1;

		return true;
	}

	if (InItemId <= ITM_InfoList->GetLastRowId())
	{
		OutItemType = GfItemType_Info;
		OutItemIndex = (InItemId - ITM_InfoList->GetFirstRowId()) + 1;

		return true;
	}

	if (InItemId <= ITM_EventList->GetLastRowId())
	{
		OutItemType = GfItemType_Event;
		OutItemIndex = (InItemId - ITM_EventList->GetFirstRowId()) + 1;

		return true;
	}

	if (InItemId <= ITM_CollectionList->GetLastRowId())
	{
		OutItemType = GfItemType_Collection;
		OutItemIndex = (InItemId - ITM_CollectionList->GetFirstRowId()) + 1;

		return true;
	}

	if (InItemId <= ITM_TresureList->GetLastRowId())
	{
		OutItemType = GfItemType_Treasure;
		OutItemIndex = (InItemId - ITM_TresureList->GetFirstRowId()) + 1;

		return true;
	}

	if (InItemId <= ITM_FavoriteList->GetLastRowId())
	{
		OutItemType = GfItemType_Favorite;
		OutItemIndex = (InItemId - ITM_FavoriteList->GetFirstRowId()) + 1;

		return true;
	}

	if (InItemId <= ITM_CrystalList->GetLastRowId())
	{
		OutItemType = GfItemType_CoreCrystal;
		OutItemIndex = (InItemId - ITM_CrystalList->GetFirstRowId()) + 1;

		return true;
	}

	if (InItemId <= ITM_BoosterList->GetLastRowId())
	{
		OutItemType = GfItemType_Booster;
		OutItemIndex = (InItemId - ITM_BoosterList->GetFirstRowId()) + 1;

		return true;
	}

	if (InItemId <= BTL_HealPot->GetLastRowId())
	{
		OutItemType = GfItemType_HealPotion;
		OutItemIndex = (InItemId - BTL_HealPot->GetFirstRowId()) + 1;

		return true;
	}

	if (InItemId <= ITM_HanaRole->GetLastRowId())
	{
		OutItemType = GfItemType_HanaRole;
		OutItemIndex = (InItemId - ITM_HanaRole->GetFirstRowId()) + 1;

		return true;
	}

	if (InItemId <= ITM_HanaAtr->GetLastRowId())
	{
		OutItemType = GfItemType_HanaAttribute;
		OutItemIndex = (InItemId - ITM_HanaAtr->GetFirstRowId()) + 1;

		return true;
	}

	if (InItemId <= ITM_HanaArtsEnh->GetLastRowId())
	{
		OutItemType = GfItemType_HanaArtsEnhance;
		OutItemIndex = (InItemId - ITM_HanaArtsEnh->GetFirstRowId()) + 1;

		return true;
	}

	if (InItemId <= ITM_HanaNArtsSet->GetLastRowId())
	{
		OutItemType = GfItemType_HanaSupportArt;
		OutItemIndex = (InItemId - ITM_HanaNArtsSet->GetFirstRowId()) + 1;

		return true;
	}

	if (InItemId <= ITM_HanaAssist->GetLastRowId())
	{
		OutItemType = GfItemType_HanaSkill;
		OutItemIndex = (InItemId - ITM_HanaAssist->GetFirstRowId()) + 1;

		return true;
	}

	return false;
}

GfItemType GfDataItem::GetItemType(uint32 InItemId)
{
	GfItemType Type;
	uint32 Index;

	if (GetItemType(Type, Index, InItemId))
	{
		return Type;
	}

	return GfItemType_None;
}

uint8 GfDataItem::GetRarity(uint32 InItemId)
{
	switch (GetItemType(InItemId))
	{
		case GfItemType_WeaponChip:
			return ITM_PcWpnChip_Rarity(InItemId);
		case GfItemType_Accessory:
			return ITM_PcEquip_Rarity(InItemId);
		case GfItemType_Orb:
			return ITM_OrbEquip_Rarity(InItemId);
		case GfItemType_Salvage:
			return ITM_SalvageList_Rarity(InItemId);
		case GfItemType_Collection:
			return ITM_CollectionList_Rarity(InItemId);
		case GfItemType_Treasure:
			return ITM_TresureList_Rarity(InItemId);
		case GfItemType_EmptyOrb:
			return ITM_Orb_Rarity(InItemId);
		case GfItemType_Favorite:
			return ITM_FavoriteList_Rarity(InItemId);
		case GfItemType_CoreCrystal:
			return ITM_CrystalList_Rarity(InItemId);
		case GfItemType_Booster:
			return ITM_BoosterList_Rarity(InItemId);
	}

	return 0;
}

uint32 GfDataItem::GetPrice(uint32 InItemId)
{
	switch (GetItemType(InItemId))
	{
		case GfItemType_WeaponChip:
			return ITM_PcWpnChip_Price(InItemId);
		case GfItemType_Accessory:
			return ITM_PcEquip_Price(InItemId);
		case GfItemType_Orb:
			return ITM_OrbEquip_Price(InItemId);
		case GfItemType_Salvage:
			return ITM_SalvageList_Price(InItemId);
		case GfItemType_Precious:
			return IsPreciousEx(InItemId) ? ITM_PreciousListIra_Price(InItemId) : ITM_PreciousList_Price(InItemId);
		case GfItemType_Collection:
			return ITM_CollectionList_Price(InItemId);
		case GfItemType_Treasure:
			return ITM_TresureList_Price(InItemId);
		case GfItemType_EmptyOrb:
			return ITM_Orb_Price(InItemId);
		case GfItemType_Favorite:
			return ITM_FavoriteList_Price(InItemId);
		case GfItemType_CoreCrystal:
			return ITM_CrystalList_Price(InItemId);
		case GfItemType_Booster:
			return ITM_BoosterList_Price(InItemId);
		case GfItemType_Info:
			return ITM_InfoList_Price(InItemId);
	}

	return 0;
}

uint32 GfDataItem::GetCategory(uint32 InItemId)
{
	switch (GetItemType(InItemId))
	{
		case GfItemType_Precious:
			return IsPreciousEx(InItemId) ? ITM_PreciousListIra_Category(InItemId) : ITM_PreciousList_Category(InItemId);
		case GfItemType_Collection:
			return ITM_CollectionList_Category(InItemId);
		case GfItemType_Treasure:
			return ITM_TresureList_Category(InItemId);
		case GfItemType_Favorite:
			return ITM_FavoriteList_Category(InItemId);
		case GfItemType_Booster:
			return ITM_BoosterList_Category(InItemId);
	}

	return 0;
}

uint32 GfDataItem::GetPreciousType(uint32 InItemId)
{
	if (IsPreciousEx(InItemId))
	{
		return ITM_PreciousListIra_Type(InItemId);
	}
	else
	{
		return ITM_PreciousList_Type(InItemId);
	}
}

bool GfDataItem::IsFavoriteCategoryFood(uint32 InCategory)
{
	return mm::Math::IsWithin(InCategory, GfItemCategory_FavoriteStapleFood, GfItemCategory_FavoriteDrink);
}

bool GfDataItem::IsPreciousEx(uint32 InItemId)
{
	return mm::Math::IsWithin(InItemId, GfPreciousExItemId_START, GfPreciousExItemId_END);
}

bool GfDataItem::IsEnableSell(uint32 InItemId)
{
	switch (GetItemType(InItemId))
	{
		case GfItemType_WeaponChip:
			return not ITM_PcWpnChip_NoSell(InItemId);
		case GfItemType_Accessory:
			return not ITM_PcEquip_NoSell(InItemId);
		case GfItemType_Orb:
			return not ITM_OrbEquip_NoSell(InItemId);
		case GfItemType_Salvage:
			return not ITM_SalvageList_NoSell(InItemId);
		case GfItemType_EmptyOrb:
			return not ITM_Orb_NoSell(InItemId);
		case GfItemType_CoreCrystal:
			return not ITM_CrystalList_NoMultiple(InItemId);
		case GfItemType_Collection:
		case GfItemType_Treasure:
		case GfItemType_Favorite:
		case GfItemType_Booster:
			return true;
	}

	return false;
}

bool GfDataItem::IsNoMultiple(uint32 InItemId)
{
	uint16 NoMultipleId = 0;
	GfFlag1 NoMultipleFlag = {};

	switch (GetItemType(InItemId))
	{
		case GfItemType_Precious:
			NoMultipleId = IsPreciousEx(InItemId) ? ITM_PreciousListIra_NoMultiple(InItemId) : ITM_PreciousList_NoMultiple(InItemId);
			NoMultipleFlag = GfFlag1_PreciousNoMultiple_Start;
			break;
		case GfItemType_CoreCrystal:
			NoMultipleId = ITM_CrystalList_NoMultiple(InItemId);
			NoMultipleFlag = GfFlag1_CoreCrystalNoMultiple_Start;
			break;
	}

	if (NoMultipleId)
	{
		return GfDataFlags::Get(NoMultipleFlag, NoMultipleId);
	}

	return false;
}

void GfDataItem::SetNoMultiple(uint32 InItemId, bool bInEnable)
{
	uint16 NoMultipleId = 0;
	GfFlag1 NoMultipleFlag = {};

	switch (GetItemType(InItemId))
	{
		case GfItemType_Precious:
			NoMultipleId = IsPreciousEx(InItemId) ? ITM_PreciousListIra_NoMultiple(InItemId) : ITM_PreciousList_NoMultiple(InItemId);
			NoMultipleFlag = GfFlag1_PreciousNoMultiple_Start;
			break;
		case GfItemType_CoreCrystal:
			NoMultipleId = ITM_CrystalList_NoMultiple(InItemId);
			NoMultipleFlag = GfFlag1_CoreCrystalNoMultiple_Start;
			break;
	}

	if (NoMultipleId)
	{
		GfDataFlags::Set(NoMultipleFlag, NoMultipleId, bInEnable);
	}
}

bool GfDataItem::IsHomuraCookItem(uint32 InItemId)
{
	return mm::OneOf(InItemId, GfFavoriteItemId_HomuraCook1, GfFavoriteItemId_HomuraCook2, GfFavoriteItemId_HomuraCook3);
}

bool GfDataItem::IsYuuouCookItem(uint32 InItemId)
{
	return mm::OneOf(InItemId, GfFavoriteItemId_YuuouCook1, GfFavoriteItemId_YuuouCook2, GfFavoriteItemId_YuuouCook3, GfFavoriteItemId_YuuouCook4);
}

bool GfDataItem::IsMusubiCookItem(uint32 InItemId)
{
	return mm::OneOf(InItemId, GfFavoriteItemId_MusubiCook1, GfFavoriteItemId_MusubiCook2, GfFavoriteItemId_MusubiCook3);
}

bool GfDataItem::IsMeiCookItem(uint32 InItemId)
{
	return mm::OneOf(InItemId, GfFavoriteItemId_MeiCook1, GfFavoriteItemId_MeiCook2);
}

bool GfDataItem::IsTsukiCookItem(uint32 InItemId)
{
	return mm::OneOf(InItemId, GfFavoriteItemId_TsukiCook1, GfFavoriteItemId_TsukiCook2);
}

ui::Str GfDataItem::GetName(uint32 InItemId)
{
	switch (GetItemType(InItemId))
	{
		case GfItemType_WeaponChip:
			return ui::Str(itm_pcwpnchip_ms, ITM_PcWpnChip_Name(InItemId));
		case GfItemType_Accessory:
			return ui::Str(itm_pcequip, ITM_PcEquip_Name(InItemId));
		case GfItemType_Orb:
			return ui::Str(itm_orb, ITM_OrbEquip_Name(InItemId));
		case GfItemType_Salvage:
			return ui::Str(itm_salvage, ITM_SalvageList_Name(InItemId));
		case GfItemType_Precious:
			return ui::Str(itm_precious, IsPreciousEx(InItemId) ? ITM_PreciousListIra_Name(InItemId) : ITM_PreciousList_Name(InItemId));
		case GfItemType_Collection:
			return ui::Str(itm_collection, ITM_CollectionList_Name(InItemId));
		case GfItemType_Treasure:
			return ui::Str(itm_tresure, ITM_TresureList_Name(InItemId));
		case GfItemType_EmptyOrb:
			return ui::Str(itm_orb, ITM_Orb_Name(InItemId));
		case GfItemType_Favorite:
			return ui::Str(itm_favorite, ITM_FavoriteList_Name(InItemId));
		case GfItemType_CoreCrystal:
			return ui::Str(itm_crystal, ITM_CrystalList_Name(InItemId));
		case GfItemType_Booster:
			return ui::Str(itm_booster, ITM_BoosterList_Name(InItemId));
		case GfItemType_Info:
			return ui::Str(itm_info, ITM_InfoList_Name(InItemId));
		case GfItemType_Event:
			return ui::Str(itm_evt, ITM_EventList_Name(InItemId));
		case GfItemType_HanaRole:
			return ui::Str(itm_hana_role_ms, ITM_HanaRole_Name(InItemId));
		case GfItemType_HanaAttribute:
			return ui::Str(itm_hana_atr_ms, ITM_HanaAtr_Name(InItemId));
		case GfItemType_HanaArtsEnhance:
			return ui::Str(itm_orb, ITM_HanaArtsEnh_Name(InItemId));
		case GfItemType_HanaSupportArt:
			return ui::Str(itm_hana_narts_set_ms, ITM_HanaNArtsSet_Name(InItemId));
		case GfItemType_HanaSkill:
			return ui::Str(itm_orb, ITM_HanaAssist_Name(InItemId));
	}

	return ui::Str();
}

ui::Str GfDataItem::GetCaption(uint32 InItemId)
{
	switch (GetItemType(InItemId))
	{
		case GfItemType_Salvage:
			return ui::Str(itm_salvage, ITM_SalvageList_Caption(InItemId));
		case GfItemType_Precious:
			return ui::Str(itm_precious, IsPreciousEx(InItemId) ? ITM_PreciousListIra_Caption(InItemId) : ITM_PreciousList_Caption(InItemId));
		case GfItemType_Collection:
			return ui::Str(itm_collection, ITM_CollectionList_Caption(InItemId));
		case GfItemType_Treasure:
			return ui::Str(itm_tresure, ITM_TresureList_Caption(InItemId));
		case GfItemType_Favorite:
			return ui::Str(itm_favorite, ITM_FavoriteList_Caption(InItemId));
		case GfItemType_Booster:
			return ui::Str(itm_booster, ITM_BoosterList_Caption(InItemId));
		case GfItemType_Info:
			return ui::Str(itm_info, ITM_InfoList_Caption(InItemId));
		case GfItemType_Event:
			return ui::Str(itm_evt, ITM_EventList_Caption(InItemId));
	}

	return ui::Str();
}
