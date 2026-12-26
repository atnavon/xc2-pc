#include "GfPlayComGimmickTaskComplete.h"

#include "GfQuestTaskUtil.h"

GfPlayComGimmickTaskComplete* GfPlayComGimmickTaskComplete::Create(gmk::Type InType, uint32 InId, float InDelay)
{
	return mm::New<GfPlayComGimmickTaskComplete>(MM_TAG_ALLOC(GfMem_Program), InType, InId, InDelay);
}

GfPlayComGimmickTaskComplete::GfPlayComGimmickTaskComplete(gmk::Type InType, uint32 InId, float InDelay)
	: GfPlayCom(GfPlayComType_GimmickTaskComplete, false)
{
	Type = InType;
	Id = InId;
	Delay = InDelay;
}

bool GfPlayComGimmickTaskComplete::Update(const fw::UpdateInfo& InUpdateInfo, bool bInExiting)
{
	Delay -= InUpdateInfo.ElapsedGameTime;

	if (Delay > 0.0f)
	{
		return false;
	}

	GfQuestTaskUtil::CompleteGimmickTask(Type, Id);

	return true;
}
