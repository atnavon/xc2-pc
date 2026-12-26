#include "GfPlayComMenuCommonMessageFromParams.h"

#include "GfGameManager.h"
#include "GfManager.h"
#include "GfMenuManager.h"
#include "GfSmallComFade.h"

#include "mm/InlineQueue.h"

GfPlayComMenuCommonMessageFromParams* GfPlayComMenuCommonMessageFromParams::Create(const GfMenuCommonTextWindowParams& InParams)
{
	return mm::New<GfPlayComMenuCommonMessageFromParams>(MM_TAG_ALLOC(GfMem_Program), InParams);
}

GfPlayComMenuCommonMessageFromParams::GfPlayComMenuCommonMessageFromParams(const GfMenuCommonTextWindowParams& InParams)
	: GfPlayCom(GfPlayComType_MenuCommonMessage, false)
{
	Params = InParams;
}

GfPlayComMenuCommonMessageFromParams::~GfPlayComMenuCommonMessageFromParams()
{
}

void GfPlayComMenuCommonMessageFromParams::Start()
{
	if (not GfManager::IsExecModeTitle())
	{
		GfSmallComFade::Create(1, 15, mm::Col4::Transparent);
	}

	GfMenuManager::OpenCommonWindow(Params);
}

bool GfPlayComMenuCommonMessageFromParams::Update(const fw::UpdateInfo& InUpdateInfo, bool bInExiting)
{
	if (bInExiting or not GfMenuManager::IsOpenCommonWindow())
	{
		return true;
	}

	if (GfGameManager::IsLeaveGame())
	{
		GfMenuManager::CloseCommonWindow();

		return true;
	}

	return false;
}
