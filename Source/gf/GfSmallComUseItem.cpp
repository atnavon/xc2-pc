#include "GfSmallComUseItem.h"

#include "GfGameUtil.h"
#include "GfQuestTaskUtil.h"
#include "GfReqSmallComManager.h"

GfSmallComHandle GfSmallComUseItem::Create(uint32 InItemId, uint32 InDriverId)
{
	return GfReqSmallComManager::AddRequest(mm::New<GfSmallComUseItem>(MM_TAG_ALLOC(GfMem_Program), InItemId, InDriverId));
}

GfSmallComUseItem::GfSmallComUseItem(uint32 InItemId, uint32 InDriverId)
	: GfSmallCom(GfSmallComType_UseItem)
{
	ItemId = InItemId;
	DriverId = InDriverId;
}

bool GfSmallComUseItem::Update(const fw::UpdateInfo& InUpdateInfo)
{
	GfQuestTaskUtil::UpdateUseItemTask(ItemId, DriverId);

	return true;
}
