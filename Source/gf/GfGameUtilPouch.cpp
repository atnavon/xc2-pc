#include "GfGameUtilPouch.h"

#include "GfBdat_ITM_FavoriteList.h"
#include "GfDataBlade.h"
#include "GfDataDriver.h"
#include "GfItemBox.h"
#include "GfItemUtil.h"
#include "GfMomoManager.h"
#include "GfSaveData.h"
#include "GfSmallComAchievement.h"
#include "GfSmallComAddTrust.h"
#include "GfSmallComPopup.h"
#include "GfSmallComUseItem.h"

bool GfGameUtilPouch::ApplyItem(uint32 InDriverId, uint32 InIndex, uint32 InItemId)
{
	GfDriverPouchData& PouchData = GfDataDriver::GetPouchData(InDriverId, InIndex);

	if (GfItemBox::CountItem(InItemId))
	{
		GfItemUtil::DecItemBox(InItemId, 1);

		GfSmallComUseItem::Create(InItemId, InDriverId);

		PouchData.FavoriteItemId = InItemId;
		PouchData.Remaining = ITM_FavoriteList_Time(InItemId) * 60.0f;

		if (PouchData.Remaining <= 0.0f)
		{
			PouchData.Remaining = 180.0f;
		}

		if (uint32 TrustPoint = ITM_FavoriteList_TrustPoint(InItemId))
		{
			uint32 BladeSlotCount = GfDataDriver::GetBladeSlotCount(InDriverId);

			for (uint32 i = 0; i < BladeSlotCount; ++i)
			{
				if (uint32 BladeId = GfDataDriver::GetBladeId(InDriverId, i))
				{
					GfSmallComAddTrust::Create(BladeId, TrustPoint);

					if (uint32 OtherBladeId = GfMomoManager::GetOtherBladeId(BladeId))
					{
						GfSmallComAddTrust::Create(OtherBladeId, TrustPoint);
					}
				}
			}
		}

		return true;
	}
	else
	{
		GfSmallComPopup::CreatePouch(InDriverId, InItemId, false);

		PouchData.FavoriteItemId = 0;
		PouchData.Remaining = 0.0f;

		return false;
	}
}

void GfGameUtilPouch::Update(uint32 InDriverId, uint32 InIndex, const fw::UpdateInfo& InUpdateInfo)
{
	GfDriverPouchData& PouchData = GfDataDriver::GetPouchData(InDriverId, InIndex);

	if (not PouchData.FavoriteItemId)
	{
		return;
	}

	PouchData.Remaining -= InUpdateInfo.ElapsedGameTime;

	if (PouchData.Remaining <= 0.0f)
	{
		if (ApplyItem(InDriverId, InIndex, PouchData.FavoriteItemId))
		{
			GfSmallComPopup::CreatePouch(InDriverId, PouchData.FavoriteItemId, true);
		}
	}
}

void GfGameUtilPouch::SetItem(uint32 InDriverId, uint32 InIndex, uint32 InItemId)
{
	if (not InDriverId)
	{
		return;
	}

	if (not InItemId)
	{
		return;
	}

	GfDataDriver::SetFavoriteItemKnown(InDriverId, InItemId);

	uint32 BladeSlotCount = GfDataDriver::GetBladeSlotCount(InDriverId);

	for (uint32 i = 0; i < BladeSlotCount; ++i)
	{
		if (uint32 BladeId = GfDataDriver::GetBladeId(InDriverId, i))
		{
			GfDataBlade::SetFavoriteItemKnown(BladeId, InItemId);
		}
	}

	GfSmallComAchievement::CreateTotal(GfStatsId_Pouch, 1);

	ApplyItem(InDriverId, InIndex, InItemId);
}

uint32 GfGameUtilPouch::GetItem(uint32 InDriverId, uint32 InIndex)
{
	GfDriverPouchData& PouchData = GfDataDriver::GetPouchData(InDriverId, InIndex);

	return PouchData.FavoriteItemId;
}

void GfGameUtilPouch::ExecOpen(uint32 InDriverId)
{
	if (GfItemUtil::GetBoxItemCount(GfPreciousItemId_PouchOpen) == 0)
	{
		return;
	}

	for (uint32 i = 0; i < GF_DRIVER_POUCH_MAX; ++i)
	{
		GfDriverPouchData& PouchData = GfDataDriver::GetPouchData(InDriverId, i);

		if (not PouchData.bOpen)
		{
			PouchData.bOpen = true;

			GfItemUtil::DecItemBox(GfPreciousItemId_PouchOpen, 1);

			break;
		}
	}
}

bool GfGameUtilPouch::IsOpen(uint32 InDriverId, uint32 InIndex)
{
	GfDriverPouchData& PouchData = GfDataDriver::GetPouchData(InDriverId, InIndex);

	return PouchData.bOpen;
}

bool GfGameUtilPouch::IsEnableSetItem(uint32 InDriverId, uint32 InIndex, uint32 InItemId)
{
	if (not InDriverId)
	{
		return false;
	}

	if (not IsOpen(InDriverId, InIndex))
	{
		return false;
	}

	for (uint32 i = 0; i < GF_DRIVER_POUCH_MAX; ++i)
	{
		if (i != InIndex and GetItem(InDriverId, i) == InItemId)
		{
			return false;
		}
	}

	return true;
}

bool GfGameUtilPouch::IsExistOpenItem()
{
	return GfItemUtil::GetBoxItemCount(GfPreciousItemId_PouchOpen) > 0;
}
