#include "GfSmallComAddMercenaryPoint.h"

#include "GfGameMercenaries.h"
#include "GfReqSmallComManager.h"

GfSmallComHandle GfSmallComAddMercenaryPoint::Create(uint32 InAmount)
{
	if (InAmount == 0)
	{
		return GfSmallComHandle();
	}

	return GfReqSmallComManager::AddRequest(mm::New<GfSmallComAddMercenaryPoint>(MM_TAG_ALLOC(GfMem_Program), InAmount));
}

GfSmallComAddMercenaryPoint::GfSmallComAddMercenaryPoint(uint32 InAmount)
	: GfSmallCom(GfSmallComType_AddMercenaryPoint)
{
	Amount = InAmount;
}

bool GfSmallComAddMercenaryPoint::Update(const fw::UpdateInfo& InUpdateInfo)
{
	GfGameMercenaries::AddPoint(Amount);

	return true;
}
