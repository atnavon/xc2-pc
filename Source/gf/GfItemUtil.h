#pragma once

#include "gf.h"

#include "GfItemCommon.h"

MM_NAMESPACE(gf)

class GfItemUtil : public mm::NoInstance
{
public:
	static void GetInfo(mm::InlineVector<GfItem, 1024>& OutItems, GfItemType InItemType, bool bInNoEquip);
	static GfItemType GetType(uint32 InItemId);
	static GfItemPrice GetPrice(uint32 InItemId, uint32 InShopId);
	static uint32 GetEquipChar(GfItemHandle InItemHandle);
	static GfElapsedTime GetItemTime(uint32 InItemId, GfItemHandle InItemHandle);
	static uint32 GetBoxItemCount(uint32 InItemId);
	static uint32 GetBoxItemCountNoEquip(uint32 InItemId);
	static uint32 GetBoxItemCountByType(GfItemType InItemType);
	static uint32 GetBoxItemCountByCategory(uint32 InCategory);
	static uint32 GetBoxItemMax(uint32 InItemId);
	static uint32 GetBoxItemMaxByType(GfItemType InItemType);
	static uint32 GetBoxItemFree(uint32 InItemId);
	static uint32 GetBoxItemFreeByType(GfItemType InItemType);
	static bool IsStackable(GfItemType InItemType);
	static bool AddItemBox(uint32 InItemId, uint32 InCount);
	static bool AddItemBoxSilent(uint32 InItemId, uint32 InCount);
	static bool DecItemBox(uint32 InItemId, uint32 InCount);
	static bool DecItemBox(uint32 InItemId, GfItemHandle InItemHandle);
	static bool IsEnableAddItemBox(uint32 InItemId, uint32 InCount);
	static bool IsEnableDecItemBox(uint32 InItemId, uint32 InCount);
	static bool IsValidCrystal(uint32 InItemId);
	static bool IsPrecious(uint32 InItemId);
};

MM_NAMESPACE_END()
