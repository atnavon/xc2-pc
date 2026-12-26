#include "GfSmallComAddSp.h"

#include "GfGameUtil.h"
#include "GfReqSmallComManager.h"

GfSmallComHandle GfSmallComAddSp::Create(int32 InAmount)
{
	if (InAmount == 0)
	{
		return GfSmallComHandle();
	}

	return GfReqSmallComManager::AddRequestParallel(mm::New<GfSmallComAddSp>(MM_TAG_ALLOC(GfMem_Program), 0, InAmount));
}

GfSmallComHandle GfSmallComAddSp::Create(uint32 InDriverId, int32 InAmount)
{
	if (InAmount == 0)
	{
		return GfSmallComHandle();
	}

	return GfReqSmallComManager::AddRequestParallel(mm::New<GfSmallComAddSp>(MM_TAG_ALLOC(GfMem_Program), InDriverId, InAmount));
}

GfSmallComAddSp::GfSmallComAddSp(uint32 InDriverId, int32 InAmount)
	: GfSmallCom(GfSmallComType_AddSp)
{
	DriverId = InDriverId;
	Amount = InAmount;
}

bool GfSmallComAddSp::Update(const fw::UpdateInfo& InUpdateInfo)
{
	GfGameUtil::AddSp(DriverId, Amount);

	return true;
}
