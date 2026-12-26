#include "GfSmallComAddExp.h"

#include "GfGameUtil.h"
#include "GfReqSmallComManager.h"

GfSmallComHandle GfSmallComAddExp::CreateBattleExp(uint32 InAmount, uint32 InDriverId)
{
	if (InAmount == 0)
	{
		return GfSmallComHandle();
	}

	return GfReqSmallComManager::AddRequestParallel(mm::New<GfSmallComAddExp>(MM_TAG_ALLOC(GfMem_Program), InAmount, InDriverId, false));
}

GfSmallComHandle GfSmallComAddExp::CreateInnExp(uint32 InAmount)
{
	if (InAmount == 0)
	{
		return GfSmallComHandle();
	}

	return GfReqSmallComManager::AddRequestParallel(mm::New<GfSmallComAddExp>(MM_TAG_ALLOC(GfMem_Program), InAmount, 0, true));
}

GfSmallComAddExp::GfSmallComAddExp(uint32 InAmount, uint32 InDriverId, bool bInInn)
	: GfSmallCom(GfSmallComType_AddExp)
{
	DriverId = InDriverId;
	Amount = InAmount;
	bInn = bInInn;
}

bool GfSmallComAddExp::Update(const fw::UpdateInfo& InUpdateInfo)
{
	if (bInn)
	{
		GfGameUtil::AddExpInn(DriverId, Amount);
	}
	else
	{
		GfGameUtil::AddExpBattle(DriverId, Amount);
	}

	return true;
}
