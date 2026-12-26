#include "GfSmallComAddIdea.h"

#include "GfGameUtil.h"
#include "GfReqSmallComManager.h"

GfSmallComHandle GfSmallComAddIdea::Create(GfIdea InIdea, int32 InAmount)
{
	if (InAmount == 0)
	{
		return GfSmallComHandle();
	}

	return GfReqSmallComManager::AddRequest(mm::New<GfSmallComAddIdea>(MM_TAG_ALLOC(GfMem_Program), 0, InIdea, InAmount));
}

GfSmallComHandle GfSmallComAddIdea::Create(uint32 InDriverId, GfIdea InIdea, int32 InAmount)
{
	if (InAmount == 0)
	{
		return GfSmallComHandle();
	}

	return GfReqSmallComManager::AddRequest(mm::New<GfSmallComAddIdea>(MM_TAG_ALLOC(GfMem_Program), InDriverId, InIdea, InAmount));
}

GfSmallComAddIdea::GfSmallComAddIdea(uint32 InDriverId, GfIdea InIdea, int32 InAmount)
	: GfSmallCom(GfSmallComType_AddIdea)
{
	DriverId = InDriverId;
	Idea = InIdea;
	Amount = InAmount;
}

bool GfSmallComAddIdea::Update(const fw::UpdateInfo& InUpdateInfo)
{
	GfGameUtil::AddIdea(DriverId, Idea, Amount);

	return true;
}
