#include "GfPlayComOpenMainMenu.h"

#include "GfMenuCommon.h"
#include "GfMenuFullscreen.h"
#include "GfMenuManager.h"
#include "GfSequentialPlay.h"

#include "gmk/Manager.h"

GfPlayComOpenMainMenu* GfPlayComOpenMainMenu::Create(GfMainMenuType InOpenType)
{
	return mm::New<GfPlayComOpenMainMenu>(MM_TAG_ALLOC(GfMem_Program), InOpenType);
}

GfPlayComOpenMainMenu::GfPlayComOpenMainMenu(GfMainMenuType InOpenType)
	: GfPlayCom(GfPlayComType_OpenMainMenu, false)
{
	OpenType = InOpenType;
}

void GfPlayComOpenMainMenu::Start()
{
	DelayFrameCounter = 3;
}

void GfPlayComOpenMainMenu::End()
{
	if (gmk::Manager* GmkManager = gmk::Manager::GetPtr())
	{
		GmkManager->UpdateImmediate();
	}
}

bool GfPlayComOpenMainMenu::Update(const fw::UpdateInfo& InUpdateInfo, bool bInExiting)
{
	if (bOpen)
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
	else
	{
		if (DelayFrameCounter-- != 0)
		{
			return false;
		}

		if (GfSequentialPlay::IsSequenceSpecialAction())
		{
			return true;
		}

		switch (OpenType)
		{
			case GfMainMenuType_System:
				GfMenuManager::SetMainMenuOpenSystem();
				break;
			case GfMainMenuType_SkipTravel:
				GfMenuManager::SetMainMenuOpenSkipTravel();
				break;
		}

		GfMenuManager::OpenFullscreen(GfMenuFullscreenType_Main, true, true);

		bOpen = true;

		return false;
	}
}
