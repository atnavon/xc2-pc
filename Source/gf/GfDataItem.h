#pragma once

#include "gf.h"

MM_NAMESPACE(gf)

class GfDataItem : public mm::NoInstance
{
public:
	static GfItemBoxData& GetItemBox();
	static GfItemBoxExData& GetItemBoxEx();
	static bool GetItemIdRange(uint32& OutFirstId, uint32& OutLastId, GfItemType InItemType);
	static uint32 GetItemId(const GfItemData& InItemData);
	static GfItemHandle GetItemHandle(const GfItemData& InItemData);
	static GfItemType GetItemType(const GfItemData& InItemData);
	static bool GetItemType(GfItemType& OutItemType, uint32& OutItemIndex, uint32 InItemId);
	static GfItemType GetItemType(uint32 InItemId);
	static uint8 GetRarity(uint32 InItemId);
	static uint32 GetPrice(uint32 InItemId);
	static uint32 GetCategory(uint32 InItemId);
	static uint32 GetPreciousType(uint32 InItemId);
	static bool IsFavoriteCategoryFood(uint32 InCategory);
	static bool IsPreciousEx(uint32 InItemId);
	static bool IsEnableSell(uint32 InItemId);
	static bool IsNoMultiple(uint32 InItemId);
	static void SetNoMultiple(uint32 InItemId, bool bInEnable);
	static bool IsHomuraCookItem(uint32 InItemId);
	static bool IsYuuouCookItem(uint32 InItemId);
	static bool IsMusubiCookItem(uint32 InItemId);
	static bool IsMeiCookItem(uint32 InItemId);
	static bool IsTsukiCookItem(uint32 InItemId);
	static ui::Str GetName(uint32 InItemId);
	static ui::Str GetCaption(uint32 InItemId);
};

MM_NAMESPACE_END()
