#include "GfSmallComAddCoin.h"

#include "GfGameUtil.h"
#include "GfReqSmallComManager.h"

GfSmallComHandle GfSmallComAddCoin::Create(int32 InAmount)
{
	if (InAmount == 0)
	{
		return GfSmallComHandle();
	}

	return GfReqSmallComManager::AddRequest(mm::New<GfSmallComAddCoin>(MM_TAG_ALLOC(GfMem_Program), InAmount));
}

GfSmallComAddCoin::GfSmallComAddCoin(int32 InAmount)
	: GfSmallCom(GfSmallComType_AddCoin)
{
	Amount = InAmount;
}

bool GfSmallComAddCoin::Update(const fw::UpdateInfo& InUpdateInfo)
{
	GfGameUtil::AddCoin(Amount);

	return true;
}
