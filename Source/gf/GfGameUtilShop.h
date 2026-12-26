#pragma once

#include "gf.h"

MM_NAMESPACE(gf)

class GfGameUtilShop : public mm::NoInstance
{
public:
	static void Buy(uint32 InItemId, uint32 InCount, uint32 InShopId);
	static void Sell(uint32 InItemId, uint32 InCount, uint32 InShopId, GfItemHandle InItemHandle);
	static bool CanExchange(uint32 InTaskId);
	static void Exchange(uint32 InTaskId, uint32 InShopExchangeId);
	static void PayInn(uint32 InShopId, uint32 InPrice, bool bInLongRest);
	static uint32 GetDiscountedPrice(uint32 InShopId, uint32 InPrice);
	static uint32 GetInnPrice(uint32 InShopId);
};

MM_NAMESPACE_END()
