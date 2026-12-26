#include "GfGameUtilShop.h"

#include "GfBdat_FLD_DevelopmentLevel.h"
#include "GfBdat_MNU_ShopChange.h"
#include "GfBdat_MNU_ShopChangeTask.h"
#include "GfBdat_MNU_ShopInn.h"
#include "GfDataDevelop.h"
#include "GfDataItem.h"
#include "GfDataShop.h"
#include "GfDataUtil.h"
#include "GfEventManager.h"
#include "GfGameAchievement.h"
#include "GfGameManager.h"
#include "GfItemUtil.h"
#include "GfQuestCommon.h"
#include "GfQuestUtil.h"
#include "GfSmallComAchievement.h"
#include "GfSmallComAddDevelop.h"
#include "GfSmallComAddMoney.h"

void GfGameUtilShop::Buy(uint32 InItemId, uint32 InCount, uint32 InShopId)
{
	if (not GfItemUtil::IsEnableAddItemBox(InItemId, InCount))
	{
		return;
	}

	GfItemPrice ItemPrice = GfItemUtil::GetPrice(InItemId, InShopId);
	uint32 Money = ItemPrice.Buy * InCount;

	if (Money > GfDataUtil::GetMoney())
	{
		return;
	}

	GfItemUtil::AddItemBox(InItemId, InCount);
	GfSmallComAddMoney::Create(mm::Math::Neg(Money));
	GfSmallComAddDevelop::Create(GfGameManager::GetMapZoneId(), ItemPrice.BuyDevelopPoint * InCount);
	GfDataShop::SetItemBought(InShopId, InItemId);
	GfGameAchievement::CheckBuyItemFromShop(InItemId, InCount, InShopId, Money);
	GfEventManager::CallBuy(InItemId, InCount, InShopId);
}

void GfGameUtilShop::Sell(uint32 InItemId, uint32 InCount, uint32 InShopId, GfItemHandle InItemHandle)
{
	if (not GfDataItem::IsEnableSell(InItemId))
	{
		return;
	}

	if (InCount > GfItemUtil::GetBoxItemCount(InItemId))
	{
		return;
	}

	GfItemPrice ItemPrice = GfItemUtil::GetPrice(InItemId, InShopId);
	uint32 Money = ItemPrice.Sell * InCount;

	if (InItemHandle)
	{
		GfItemUtil::DecItemBox(InItemId, InItemHandle);
	}
	else
	{
		GfItemUtil::DecItemBox(InItemId, InCount);
	}

	GfSmallComAddMoney::Create(Money);
	GfSmallComAddDevelop::Create(GfGameManager::GetMapZoneId(), ItemPrice.SellDevelopPoint * InCount);
	GfGameAchievement::CheckSellItemFromShop(InItemId, InCount, InShopId, Money);
}

bool GfGameUtilShop::CanExchange(uint32 InTaskId)
{
	for (uint32 i = 0; i < MNU_ShopChangeTask_SetItem_COUNT; ++i)
	{
		if (uint32 ItemId = MNU_ShopChangeTask_SetItem(InTaskId, i))
		{
			uint32 ItemAmount = MNU_ShopChangeTask_SetNumber(InTaskId, i);

			if (not ItemAmount)
			{
				ItemAmount = 1;
			}

			if (GfItemUtil::GetBoxItemCount(ItemId) < ItemAmount)
			{
				return false;
			}
		}
	}

	return true;
}

void GfGameUtilShop::Exchange(uint32 InTaskId, uint32 InShopExchangeId)
{
	if (not CanExchange(InTaskId))
	{
		return;
	}

	for (uint32 i = 0; i < MNU_ShopChangeTask_SetItem_COUNT; ++i)
	{
		if (uint32 ItemId = MNU_ShopChangeTask_SetItem(InTaskId, i))
		{
			uint32 ItemCount = MNU_ShopChangeTask_SetNumber(InTaskId, i);

			GfItemUtil::DecItemBox(ItemId, mm::Math::Max(ItemCount, 1));
		}
	}

	GfQuestReward Reward;

	if (GfQuestUtil::GetReward(Reward, MNU_ShopChangeTask_Reward(InTaskId), false))
	{
		GfQuestUtil::ExecReward(Reward);

		if (Reward.Money)
		{
			GfSmallComAchievement::CreateTotal(GfStatsId_BuySalvage, Reward.Money);
		}
	}

	if (InShopExchangeId)
	{
		if (uint32 PurposeId = MNU_ShopChange_LinkQuestTask(InShopExchangeId))
		{
			GfQuestUtil::AddTaskGenericCount(PurposeId, MNU_ShopChange_LinkQuestTaskID(InShopExchangeId), MNU_ShopChangeTask_AddFlagValue(InTaskId));
		}
	}

	GfSmallComAchievement::CreateTotal(GfStatsId_SalvageShop, 1);
}

void GfGameUtilShop::PayInn(uint32 InShopId, uint32 InPrice, bool bInLongRest)
{
	uint32 DevelopPoints = InPrice;

	if (GfDataShop::GetType(InShopId) == GfShopType_Inn)
	{
		DevelopPoints = MNU_ShopInn_Price(GfDataShop::GetTableId(InShopId));

		if (bInLongRest)
		{
			DevelopPoints *= 2;
		}
	}

	GfSmallComAddMoney::Create(mm::Math::Neg(InPrice));

	float DevelopRate = FLD_DevelopmentLevel_Value(GfDevelopConfigId_ShopRate) / 10000.0f;

	GfSmallComAddDevelop::Create(GfGameManager::GetMapZoneId(), DevelopPoints * DevelopRate);
}

uint32 GfGameUtilShop::GetDiscountedPrice(uint32 InShopId, uint32 InPrice)
{
	float Price = InPrice;

	if (InShopId)
	{
		if (uint32 DevelopLevel = GfDataDevelop::GetLevel(GfGameManager::GetMapZoneId()))
		{
			uint32 Discount = GfDataShop::GetDiscount(InShopId, DevelopLevel);

			Price -= Price * (Discount / 100.0f);
		}
	}

	return mm::Math::Max(mm::Math::Trunc(Price), 1);
}

uint32 GfGameUtilShop::GetInnPrice(uint32 InShopId)
{
	if (GfDataShop::GetType(InShopId) != GfShopType_Inn)
	{
		return 0;
	}

	uint32 ShopInnId = GfDataShop::GetTableId(InShopId);
	uint32 InnPrice = MNU_ShopInn_Price(ShopInnId);

	return GetDiscountedPrice(InShopId, InnPrice);
}
