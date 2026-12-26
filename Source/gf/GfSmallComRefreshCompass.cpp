#include "GfSmallComRefreshCompass.h"

#include "GfQuestManager.h"
#include "GfReqSmallComManager.h"

GfSmallComHandle GfSmallComRefreshCompass::Create()
{
	if (This)
	{
		return GfSmallComHandle();
	}

	return GfReqSmallComManager::AddRequestParallel(mm::New<GfSmallComRefreshCompass>(MM_TAG_ALLOC(GfMem_Program)));
}

GfSmallComRefreshCompass::GfSmallComRefreshCompass()
	: GfSmallCom(GfSmallComType_RefreshCompass)
{
}

GfSmallComRefreshCompass::~GfSmallComRefreshCompass()
{
}

bool GfSmallComRefreshCompass::Update(const fw::UpdateInfo& InUpdateInfo)
{
	if (--DelayFrameCounter > 0)
	{
		return false;
	}

	GfQuestManager::RequestRefreshQuestTaskState();

	return true;
}
