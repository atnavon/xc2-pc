#include "GfSmallComAddTrust.h"

#include "GfDataBlade.h"
#include "GfGameUtil.h"
#include "GfMomoManager.h"
#include "GfReqSmallComManager.h"

#include "mm/InlineVector.h"

GfSmallComHandle GfSmallComAddTrust::Create(uint32 InBladeId, int32 InAmount)
{
	if (InAmount == 0)
	{
		return GfSmallComHandle();
	}

	return GfReqSmallComManager::AddRequestParallel(mm::New<GfSmallComAddTrust>(MM_TAG_ALLOC(GfMem_Program), InBladeId, InAmount));
}

GfSmallComAddTrust::GfSmallComAddTrust(uint32 InBladeId, int32 InAmount)
	: GfSmallCom(GfSmallComType_AddTrust)
{
	BladeId = InBladeId;
	Amount = InAmount;
}

bool GfSmallComAddTrust::Update(const fw::UpdateInfo& InUpdateInfo)
{
	if (BladeId)
	{
		GfGameUtil::AddTrust(BladeId, Amount);
	}
	else
	{
		GfBladeIdList PartyBladeIds;

		GfDataBlade::GetListPartyAll(PartyBladeIds);
		GfMomoManager::AddOtherBladeId(PartyBladeIds);

		for (uint16 PartyBladeId : PartyBladeIds)
		{
			GfGameUtil::AddTrust(PartyBladeId, Amount);
		}
	}

	return true;
}
