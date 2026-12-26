#pragma once

#include "gf.h"

MM_NAMESPACE(gf)

enum GfMenuCanCreateOrbResult : uint8
{
	GfMenuCanCreateOrbResult_OK,
	GfMenuCanCreateOrbResult_BoxFull,
	GfMenuCanCreateOrbResult_NotEnoughMaterials,
	GfMenuCanCreateOrbResult_NoRecipe,
};

enum GfMenuCanEquipResult : uint8
{
	GfMenuCanEquipResult_OK,
	GfMenuCanEquipResult_EquippedBySelf,
	GfMenuCanEquipResult_EquippedByOther,
	GfMenuCanEquipResult_InvalidDriver,
	GfMenuCanEquipResult_InvalidEnhance,
	GfMenuCanEquipResult_InvalidModelChange,
};

class GfMenuItemUtil : public mm::NoInstance
{
public:
	static bool CanBuyItem(uint32 InItemId, uint32 InShopId);
	static bool CanSellItem(uint32 InItemId, uint32 InShopId);
	static bool CanSellItemType(GfItemType InItemType);
	static GfMenuCanCreateOrbResult CanCreateOrb(uint32 InEmptyOrbItemId);
	static bool GetIconIndex(GfItemType InItemType, uint32 InCategory, uint32& OutIconIndex, bool bInNoCategory);
	static bool ConvShopIcon(uint32 InShopIconId, GfItemType& OutItemType, uint32& OutCategory);
	static ui::Str GetItemName(GfItemType InItemType, uint32 InItemId);
	static bool IsModelChangeItem(uint32 InItemId, uint32 InObjId);
	static uint32 GetAccessorySlotCount(uint32 InDriverId);
	static uint32 GetEquipErrorWindowId(GfMenuCanEquipResult InResult);
	static GfMenuCanEquipResult CanEquipAccessory(uint32 InItemId, GfItemHandle InItemHandle, uint32 InDriverId, uint32 InSlotIndex);
	static GfMenuCanEquipResult CanEquipOrb(uint32 InItemId, GfItemHandle InItemHandle, uint32 InBladeId, uint32 InSlotIndex);
	static uint32 SearchEquipAccessory(uint32 InItemId, GfItemHandle InItemHandle, uint32* OutSlotIndex = nullptr);
	static uint32 SearchEquipOrb(uint32 InItemId, GfItemHandle InItemHandle, uint32* OutSlotIndex = nullptr);
	static uint32 SearchEquipHanaParts(uint32 InPartsId, uint32 InItemId, GfItemHandle InItemHandle);
};

MM_NAMESPACE_END()
