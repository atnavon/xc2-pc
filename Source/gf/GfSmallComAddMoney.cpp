#include "GfSmallComAddMoney.h"

#include "GfGameUtil.h"
#include "GfReqSmallComManager.h"

GfSmallComHandle GfSmallComAddMoney::Create(int32 InAmount)
{
	if (InAmount == 0)
	{
		return GfSmallComHandle();
	}

	return GfReqSmallComManager::AddRequest(mm::New<GfSmallComAddMoney>(MM_TAG_ALLOC(GfMem_Program), InAmount));
}

GfSmallComAddMoney::GfSmallComAddMoney(int32 InAmount)
	: GfSmallCom(GfSmallComType_AddMoney)
{
	Amount = InAmount;
}

bool GfSmallComAddMoney::Update(const fw::UpdateInfo& InUpdateInfo)
{
	GfGameUtil::AddMoney(Amount);

	return true;
}
