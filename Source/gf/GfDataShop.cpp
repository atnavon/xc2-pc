#include "GfDataShop.h"

#include "GfBdat_MNU_ShopList.h"
#include "GfBdat_MNU_ShopNormal.h"
#include "GfBdat_MSG_fld_shopname.h"
#include "GfDataFlags.h"

#include "bdat/Sheet.h"

#include "ui/Str.h"

bool GfDataShop::IsValid(uint32 InShopId)
{
	return MNU_ShopList->IsValidRowId(InShopId);
}

GfShopType GfDataShop::GetType(uint32 InShopId)
{
	return (GfShopType)MNU_ShopList_ShopType(InShopId);
}

uint32 GfDataShop::GetTableId(uint32 InShopId)
{
	return MNU_ShopList_TableID(InShopId);
}

ui::Str GfDataShop::GetName(uint32 InShopId)
{
	if (uint32 NameTextId = MNU_ShopList_Name(InShopId))
	{
		return ui::Str(fld_shopname, NameTextId);
	}

	return ui::Str();
}

uint32 GfDataShop::GetIcon(uint32 InShopId)
{
	return MNU_ShopList_ShopIcon(InShopId);
}

uint32 GfDataShop::GetDiscount(uint32 InShopId, uint32 InDevelopLevel)
{
	return MNU_ShopList_Discount(InShopId, InDevelopLevel - 1);
}

void GfDataShop::SetItemBought(uint32 InShopId, uint32 InItemId)
{
	if (not InShopId)
	{
		return;
	}

	if (GetType(InShopId) != GfShopType_Store)
	{
		return;
	}

	uint32 ShopStoreId = MNU_ShopList_TableID(InShopId);
	uint32 PrivilegeFlagIndex = MNU_ShopNormal_PrivilegeFlag(ShopStoreId);

	if (PrivilegeFlagIndex == 0)
	{
		return;
	}

	uint32 PrivilegeFlagBitmap = GfDataFlags::GetSize(32, PrivilegeFlagIndex);
	uint32 BitIndex = 0;

	for (uint32 i = 0; i < MNU_ShopNormal_DefItem_COUNT; ++i)
	{
		if (MNU_ShopNormal_DefItem(ShopStoreId, i) == InItemId)
		{
			mm::Bit::Set(PrivilegeFlagBitmap, BitIndex);

			GfDataFlags::SetSize(32, PrivilegeFlagIndex, PrivilegeFlagBitmap);

			return;
		}

		BitIndex++;
	}

	for (uint32 i = 0; i < MNU_ShopNormal_Addtem_COUNT; ++i)
	{
		if (MNU_ShopNormal_Addtem(ShopStoreId, i) == InItemId and not MNU_ShopNormal_PrivilegeCheck(ShopStoreId, i))
		{
			mm::Bit::Set(PrivilegeFlagBitmap, BitIndex);

			GfDataFlags::SetSize(32, PrivilegeFlagIndex, PrivilegeFlagBitmap);

			return;
		}

		BitIndex++;
	}
}

uint32 GfDataShop::GetItemBitmap(uint32 InShopId)
{
	if (GetType(InShopId) != GfShopType_Store)
	{
		return 0;
	}

	uint32 Bitmap = 0;
	uint32 ShopStoreId = MNU_ShopList_TableID(InShopId);
	uint32 BitIndex = 0;

	for (uint32 i = 0; i < MNU_ShopNormal_DefItem_COUNT; ++i)
	{
		if (MNU_ShopNormal_DefItem(ShopStoreId, i))
		{
			mm::Bit::Set(Bitmap, BitIndex);
		}

		BitIndex++;
	}

	for (uint32 i = 0; i < MNU_ShopNormal_Addtem_COUNT; ++i)
	{
		if (MNU_ShopNormal_Addtem(ShopStoreId, i) and not MNU_ShopNormal_PrivilegeCheck(ShopStoreId, i))
		{
			mm::Bit::Set(Bitmap, BitIndex);
		}

		BitIndex++;
	}

	return Bitmap;
}

uint32 GfDataShop::GetPrivilegeItem(uint32 InShopId)
{
	uint32 ItemBitmap = GetItemBitmap(InShopId);

	if (ItemBitmap == 0)
	{
		return 0;
	}

	uint32 ShopStoreId = MNU_ShopList_TableID(InShopId);
	uint32 PrivilegeFlagIndex = MNU_ShopNormal_PrivilegeFlag(ShopStoreId);

	if (PrivilegeFlagIndex == 0)
	{
		return 0;
	}

	uint32 PrivilegeFlagBitmap = GfDataFlags::GetSize(32, PrivilegeFlagIndex);

	if (ItemBitmap != PrivilegeFlagBitmap)
	{
		return 0;
	}

	return MNU_ShopNormal_PrivilegeItem(ShopStoreId);
}
