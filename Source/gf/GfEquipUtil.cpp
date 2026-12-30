#include "GfEquipUtil.h"

#include "GfBdat_BTL_Enhance.h"
#include "GfBdat_ITM_OrbEquip.h"
#include "GfBdat_ITM_PcEquip.h"
#include "GfDataBlade.h"
#include "GfDataDriver.h"
#include "GfDataItem.h"
#include "GfEventManager.h"
#include "GfItemBox.h"
#include "GfItemUtil.h"
#include "GfReqCommand.h"
#include "GfSmallComAddMoney.h"

void GfEquipUtil::EquipAccessory(uint32 InDriverId, uint32 InSlot, uint32 InItemId, GfItemHandle InItemHandle)
{
	if (uint32 PrevItemId = GfDataDriver::GetAccessoryItemId(InDriverId, InSlot))
	{
		GfItemHandle PrevItemHandle = GfDataDriver::GetAccessoryItemHandle(InDriverId, InSlot);

		GfDataDriver::SetAccessoryItemId(InDriverId, InSlot, 0);
		GfDataDriver::SetAccessoryItemHandle(InDriverId, InSlot, GfItemHandle());

		if (PrevItemHandle)
		{
			GfItemBox::SetEquip(PrevItemId, PrevItemHandle, false);
		}
		else
		{
			if (GfItemUtil::GetBoxItemFree(PrevItemId) == 0)
			{
				if (GfDataItem::IsEnableSell(PrevItemId))
				{
					GfSmallComAddMoney::Create(GfDataItem::GetPrice(PrevItemId));
				}
			}
			else
			{
				GfItemUtil::AddItemBox(PrevItemId, 1);
			}
		}
	}

	if (not InItemHandle)
	{
		InItemHandle = GfItemBox::GetNoEquipItemHandle(InItemId);
	}

	GfItemBox::SetEquip(InItemId, InItemHandle, true);
	GfDataDriver::SetAccessoryItemId(InDriverId, InSlot, InItemId);
	GfDataDriver::SetAccessoryItemHandle(InDriverId, InSlot, InItemHandle);
	GfEventManager::CallEquipDriverAccessory(InDriverId, InSlot);
}

void GfEquipUtil::EquipOrb(uint32 InBladeId, uint32 InSlot, uint32 InItemId, GfItemHandle InItemHandle)
{
	if (uint32 PrevItemId = GfDataBlade::GetOrbItemId(InBladeId, InSlot))
	{
		GfItemHandle PrevItemHandle = GfDataBlade::GetOrbItemHandle(InBladeId, InSlot);

		GfDataBlade::SetOrbItemId(InBladeId, InSlot, 0);
		GfDataBlade::SetOrbItemHandle(InBladeId, InSlot, GfItemHandle());

		if (PrevItemHandle)
		{
			GfItemBox::SetEquip(PrevItemId, PrevItemHandle, false);
		}
		else
		{
			if (GfItemUtil::GetBoxItemFree(PrevItemId) == 0)
			{
				if (GfDataItem::IsEnableSell(PrevItemId))
				{
					GfSmallComAddMoney::Create(GfDataItem::GetPrice(PrevItemId));
				}
			}
			else
			{
				GfItemUtil::AddItemBox(PrevItemId, 1);
			}
		}
	}

	if (not InItemHandle)
	{
		InItemHandle = GfItemBox::GetNoEquipItemHandle(InItemId);
	}

	GfItemBox::SetEquip(InItemId, InItemHandle, true);
	GfDataBlade::SetOrbItemId(InBladeId, InSlot, InItemId);
	GfDataBlade::SetOrbItemHandle(InBladeId, InSlot, InItemHandle);
	GfEventManager::CallEquipBladeOrb(InBladeId, InSlot);
}

void GfEquipUtil::EquipWeaponChip(uint32 InBladeId, uint32 InItemId)
{
	if (GfItemUtil::GetBoxItemCount(InItemId) > 0)
	{
		GfItemUtil::DecItemBox(InItemId, 1);
	}

	uint32 WeaponItemId = GfDataBlade::GetChipWeapon(InBladeId, InItemId);

	GfDataBlade::SetWeaponItemId(InBladeId, WeaponItemId);

	GfReqCommand::ReqRebuildPartyWeapon(InBladeId);
}

void GfEquipUtil::EquipDriverOutfit(uint32 InDriverId, uint32 InItemId)
{
	if (GfDataDriver::GetOutfitItemId(InDriverId) == InItemId)
	{
		return;
	}

	GfDataDriver::SetOutfitItemId(InDriverId, InItemId);
	GfEventManager::CallEquipDriverOutfit(InDriverId);
}

void GfEquipUtil::EquipBladeOutfit(uint32 InBladeId, uint32 InItemId)
{
	if (GfDataBlade::GetOutfitItemId(InBladeId) == InItemId)
	{
		return;
	}

	GfDataBlade::SetOutfitItemId(InBladeId, InItemId);
	GfEventManager::CallEquipBladeOutfit(InBladeId);
}

GfEquipResult GfEquipUtil::GetEquipAccessoryResult(uint32 InDriverId, uint32 InSlot, uint32 InItemId)
{
	if (GfItemUtil::GetType(InItemId) != GfItemType_Accessory)
	{
		return GfEquipResult_InvalidType;
	}

	if (GfItemBox::CountItem(InItemId) == 0)
	{
		return GfEquipResult_NoItem;
	}

	if (uint32 EnhanceId = ITM_PcEquip_Enhance1(InItemId))
	{
		if (uint32 EnhanceEffectId = BTL_Enhance_EnhanceEffect(EnhanceId))
		{
			for (uint32 i = 0; i < GF_DRIVER_ACCESSORY_MAX; ++i)
			{
				if (i != InSlot)
				{
					if (uint32 OtherItemId = GfDataDriver::GetAccessoryItemId(InDriverId, i))
					{
						if (uint32 OtherEnhanceId = ITM_PcEquip_Enhance1(OtherItemId))
						{
							if (uint32 OtherEnhanceEffectId = BTL_Enhance_EnhanceEffect(OtherEnhanceId))
							{
								if (OtherEnhanceEffectId == EnhanceEffectId)
								{
									return GfEquipResult_DuplicateEnhanceEffect;
								}
							}
						}
					}
				}
			}
		}
	}

	if (not ITM_PcEquip_EqPC(InItemId, InDriverId - 1))
	{
		return GfEquipResult_InvalidDriver;
	}

	return GfEquipResult_OK;
}

GfEquipResult GfEquipUtil::GetEquipOrbResult(uint32 InBladeId, uint32 InSlot, uint32 InItemId)
{
	if (GfItemUtil::GetType(InItemId) != GfItemType_Orb)
	{
		return GfEquipResult_InvalidType;
	}

	if (GfItemBox::CountItem(InItemId) == 0)
	{
		return GfEquipResult_NoItem;
	}

	uint32 OrbSlotCount = GfDataBlade::GetOrbSlotCount(InBladeId);

	if (uint32 EnhanceCategory = ITM_OrbEquip_EnhanceCategory(InItemId))
	{
		for (uint32 i = 0; i < OrbSlotCount; ++i)
		{
			if (i != InSlot)
			{
				if (uint32 OtherItemId = GfDataBlade::GetOrbItemId(InBladeId, i))
				{
					if (uint32 OtherEnhanceCategory = ITM_OrbEquip_EnhanceCategory(OtherItemId))
					{
						if (OtherEnhanceCategory == EnhanceCategory)
						{
							return GfEquipResult_DuplicateEnhanceCategory;
						}
					}
				}
			}
		}
	}

	if (uint32 EnhanceId = ITM_OrbEquip_Enhance(InItemId))
	{
		if (uint32 EnhanceEffectId = BTL_Enhance_EnhanceEffect(EnhanceId))
		{
			for (uint32 i = 0; i < OrbSlotCount; ++i)
			{
				if (i != InSlot)
				{
					if (uint32 OtherItemId = GfDataBlade::GetOrbItemId(InBladeId, i))
					{
						if (uint32 OtherEnhanceId = ITM_OrbEquip_Enhance(OtherItemId))
						{
							if (uint32 OtherEnhanceEffectId = BTL_Enhance_EnhanceEffect(OtherEnhanceId))
							{
								if (OtherEnhanceEffectId == EnhanceEffectId)
								{
									return GfEquipResult_DuplicateEnhanceEffect;
								}
							}
						}
					}
				}
			}
		}
	}

	return GfEquipResult_OK;
}
