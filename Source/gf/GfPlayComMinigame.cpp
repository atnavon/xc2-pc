#include "GfPlayComMinigame.h"

#include "GfMenuFullscreen.h"
#include "GfMenuManager.h"

GfPlayComMinigame* GfPlayComMinigame::Create()
{
	return mm::New<GfPlayComMinigame>(MM_TAG_ALLOC(GfMem_Program));
}

GfPlayComMinigame::GfPlayComMinigame()
	: GfPlayCom(GfPlayComType_Minigame, false)
{
}

void GfPlayComMinigame::Start()
{
	GfMenuManager::OpenFullscreen(GfMenuFullscreenType_Minigame, true, true);
}

bool GfPlayComMinigame::Update(const fw::UpdateInfo& InUpdateInfo, bool bInExiting)
{
	if (not GfMenuManager::IsOpenFullscreen())
	{
		return true;
	}

	if (bInExiting)
	{
		GfMenuManager::CloseFullscreen(true, true);
	}

	return false;
}
