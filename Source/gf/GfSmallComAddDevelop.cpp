#include "GfSmallComAddDevelop.h"

#include "GfGameUtil.h"
#include "GfReqSmallComManager.h"

GfSmallComHandle GfSmallComAddDevelop::Create(uint32 InZoneId, uint32 InAmount)
{
	if (not InZoneId or InAmount == 0)
	{
		return GfSmallComHandle();
	}

	return GfReqSmallComManager::AddRequest(mm::New<GfSmallComAddDevelop>(MM_TAG_ALLOC(GfMem_Program), InZoneId, InAmount));
}

GfSmallComAddDevelop::GfSmallComAddDevelop(uint32 InZoneId, uint32 InAmount)
	: GfSmallCom(GfSmallComType_AddDevelop)
{
	ZoneId = InZoneId;
	Amount = InAmount;
}

bool GfSmallComAddDevelop::Update(const fw::UpdateInfo& InUpdateInfo)
{
	GfGameUtil::AddDevelopPoint(ZoneId, Amount);

	return true;
}
