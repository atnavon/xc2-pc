#include "GfDataMenu.h"

#include "GfBdat_BLD_NameList.h"
#include "GfBdat_CHR_Bl.h"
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
#include "GfBdat_ITM_PcWpnChip.h"
#include "GfBdat_ITM_PreciousList.h"
#include "GfBdat_ITM_PreciousListIra.h"
#include "GfBdat_ITM_SalvageList.h"
#include "GfBdat_ITM_TresureList.h"
#include "GfBdat_MNU_IconList.h"
#include "GfBdat_MNU_OffsetList.h"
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
#include "GfDataBlade.h"
#include "GfDataItem.h"
#include "GfItemCommon.h"
#include "GfMenuCommon.h"

#include "bdat/Sheet.h"

#include "fw/Language.h"

const bdat::Sheet* GfDataMenu::GetItemSheet(GfItemType InType, uint32 InItemId)
{
	switch (InType)
	{
		case GfItemType_WeaponChip:
			return ITM_PcWpnChip;
		case GfItemType_Accessory:
			return ITM_PcEquip;
		case GfItemType_Orb:
			return ITM_OrbEquip;
		case GfItemType_Salvage:
			return ITM_SalvageList;
		case GfItemType_Precious:
			return GfDataItem::IsPreciousEx(InItemId) ? ITM_PreciousListIra : ITM_PreciousList;
		case GfItemType_Collection:
			return ITM_CollectionList;
		case GfItemType_Treasure:
			return ITM_TresureList;
		case GfItemType_EmptyOrb:
			return ITM_Orb;
		case GfItemType_Favorite:
			return ITM_FavoriteList;
		case GfItemType_CoreCrystal:
			return ITM_CrystalList;
		case GfItemType_Booster:
			return ITM_BoosterList;
		case GfItemType_Info:
			return ITM_InfoList;
		case GfItemType_Event:
			return ITM_EventList;
		case GfItemType_HanaRole:
			return ITM_HanaRole;
		case GfItemType_HanaAttribute:
			return ITM_HanaAtr;
		case GfItemType_HanaArtsEnhance:
			return ITM_HanaArtsEnh;
		case GfItemType_HanaSupportArt:
			return ITM_HanaNArtsSet;
		case GfItemType_HanaSkill:
			return ITM_HanaAssist;
	}

	MM_UNREACHABLE();
}

const bdat::Sheet* GfDataMenu::GetItemTextSheet(GfItemType InType)
{
	switch (InType)
	{
		case GfItemType_WeaponChip:
			return itm_pcwpnchip_ms;
		case GfItemType_Accessory:
			return itm_pcequip;
		case GfItemType_Orb:
		case GfItemType_EmptyOrb:
		case GfItemType_HanaArtsEnhance:
		case GfItemType_HanaSkill:
			return itm_orb;
		case GfItemType_Salvage:
			return itm_salvage;
		case GfItemType_Precious:
			return itm_precious;
		case GfItemType_Collection:
			return itm_collection;
		case GfItemType_Treasure:
			return itm_tresure;
		case GfItemType_Favorite:
			return itm_favorite;
		case GfItemType_CoreCrystal:
			return itm_crystal;
		case GfItemType_Booster:
			return itm_booster;
		case GfItemType_Info:
			return itm_info;
		case GfItemType_Event:
			return itm_evt;
		case GfItemType_HanaRole:
			return itm_hana_role_ms;
		case GfItemType_HanaAttribute:
			return itm_hana_atr_ms;
		case GfItemType_HanaSupportArt:
			return itm_hana_narts_set_ms;
	}

	MM_UNREACHABLE();
}

bool GfDataMenu::IsValidId(const bdat::Sheet* InSheet, uint32 InId)
{
	if (not InSheet)
	{
		return false;
	}

	return InSheet->IsValidRowId(InId);
}

uint32 GfDataMenu::GetIconImageIndex(uint16 InIconId)
{
	return MNU_IconList_icon_index(InIconId);
}

uint32 GfDataMenu::GetWeatherIconId(GfWeatherType InWeatherType)
{
	return GfIconId_WeatherStart + (uint32)InWeatherType;
}

const char* GfDataMenu::GetSortKeyName()
{
	switch (fw::Language::GetTextLanguage())
	{
		case fw::LanguageType_JP:
			return "sortJP";
		case fw::LanguageType_GB:
		case fw::LanguageType_US:
			return "sortGB";
		case fw::LanguageType_FR:
			return "sortFR";
		case fw::LanguageType_DE:
			return "sortGE";
		case fw::LanguageType_IT:
			return "sortIT";
		case fw::LanguageType_ES:
			return "sortSP";
		case fw::LanguageType_CN:
			return "sortCN";
		case fw::LanguageType_KO:
			return "sortKR";
		case fw::LanguageType_TW:
			return "sortTW";
	}

	return nullptr;
}

const bdat::Sheet* GfDataMenu::GetBladeDataSheet(uint32 InBladeId, uint32& OutListId)
{
	const bdat::Sheet* Sheet;

	if (GfDataBlade::IsCommonBlade(InBladeId))
	{
		Sheet = BLD_NameList;

		OutListId = GfDataBlade::GetNameListId(InBladeId);
	}
	else
	{
		Sheet = CHR_Bl;

		OutListId = InBladeId;
	}

	return Sheet;
}

GfMenuOffset GfDataMenu::GetMenuOffset(uint32 InOffsetId)
{
	GfMenuOffset Offset;

	if (MNU_OffsetList->IsValidRowId(InOffsetId))
	{
		Offset.Offset.X = MNU_OffsetList_offs_x(InOffsetId);
		Offset.Offset.Y = MNU_OffsetList_offs_y(InOffsetId);
		Offset.Offset.Z = MNU_OffsetList_offs_z(InOffsetId);
		Offset.BoneName = mm::String::NullIfEmpty(MNU_OffsetList_bone_name(InOffsetId));
	}

	return Offset;
}
