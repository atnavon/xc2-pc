#include "GfSmallComAddItem.h"

#include "GfGameUtil.h"
#include "GfItemUtil.h"
#include "GfPlayFactory.h"
#include "GfReqSmallComManager.h"

GfSmallComHandle GfSmallComAddItem::Create(uint32 InItemId, int32 InAmount)
{
	if (not InItemId or not InAmount)
	{
		return GfSmallComHandle();
	}

	return GfReqSmallComManager::AddRequest(mm::New<GfSmallComAddItem>(MM_TAG_ALLOC(GfMem_Program), InItemId, InAmount, false));
}

GfSmallComHandle GfSmallComAddItem::CreateForBattle(uint32 InItemId, int32 InAmount)
{
	if (not InItemId or not InAmount)
	{
		return GfSmallComHandle();
	}

	return GfReqSmallComManager::AddRequest(mm::New<GfSmallComAddItem>(MM_TAG_ALLOC(GfMem_Program), InItemId, InAmount, true));
}

GfSmallComAddItem::GfSmallComAddItem(uint32 InItemId, int32 InAmount, bool bInBattle)
	: GfSmallCom(GfSmallComType_AddItem)
{
	ItemId = InItemId;
	Amount = InAmount;
	bBattle = bInBattle;
}

bool GfSmallComAddItem::Update(const fw::UpdateInfo& InUpdateInfo)
{
	if (Amount > 0)
	{
		GfItemPrice ItemPrice = GfItemUtil::GetPrice(ItemId, 0);

		for (int32 i = 0; i < Amount; ++i)
		{
			if (GfItemUtil::IsEnableAddItemBox(ItemId, 1))
			{
				if (GfItemUtil::AddItemBox(ItemId, 1))
				{
					if (bBattle and GfItemUtil::IsPrecious(ItemId))
					{
						GfPlayFactory::CreateMenuPrecious(ItemId);
					}
				}
			}
			else
			{
				GfGameUtil::AddMoney(ItemPrice.Sell);
			}
		}
	}
	else
	{
		for (int32 i = 0; i < -Amount; ++i)
		{
			if (GfItemUtil::IsEnableDecItemBox(ItemId, 1))
			{
				GfItemUtil::DecItemBox(ItemId, 1);
			}
		}
	}

	return true;
}
