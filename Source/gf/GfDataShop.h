#pragma once

#include "gf.h"

MM_NAMESPACE(gf)

class GfDataShop : public mm::NoInstance
{
public:
	static bool IsValid(uint32 InShopId);
	static GfShopType GetType(uint32 InShopId);
	static uint32 GetTableId(uint32 InShopId);
	static ui::Str GetName(uint32 InShopId);
	static uint32 GetIcon(uint32 InShopId);
	static uint32 GetDiscount(uint32 InShopId, uint32 InDevelopLevel);
	static void SetItemBought(uint32 InShopId, uint32 InItemId);
	static uint32 GetItemBitmap(uint32 InShopId);
	static uint32 GetPrivilegeItem(uint32 InShopId);
};

MM_NAMESPACE_END()
