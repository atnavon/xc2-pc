#include "GfSmallComQuestGimmick.h"

#include "GfPlayFactory.h"
#include "GfQuestTaskUtil.h"
#include "GfReqSmallComManager.h"

#include "gmk/Common.h"

GfSmallComHandle GfSmallComQuestGimmick::Create(gmk::Type InType, uint32 InId, float InDelay)
{
	if (InDelay > 0.0f)
	{
		GfPlayFactory::CreateGimmickTaskComplete(InType, InId, InDelay);

		return GfSmallComHandle();
	}
	else
	{
		return GfReqSmallComManager::AddRequest(mm::New<GfSmallComQuestGimmick>(MM_TAG_ALLOC(GfMem_Program), InType, InId));
	}
}

GfSmallComQuestGimmick::GfSmallComQuestGimmick(gmk::Type InType, uint32 InId)
	: GfSmallCom(GfSmallComType_QuestGimmick)
{
	Type = InType;
	Id = InId;
}

bool GfSmallComQuestGimmick::Update(const fw::UpdateInfo& InUpdateInfo)
{
	GfQuestTaskUtil::CompleteGimmickTask(Type, Id);

	return true;
}
