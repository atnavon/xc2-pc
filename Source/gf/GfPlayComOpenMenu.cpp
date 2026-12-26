#include "GfPlayComOpenMenu.h"

#include "GfMenuManager.h"

GfPlayComOpenMenu* GfPlayComOpenMenu::Create(uint32 InFSMenuId)
{
	return mm::New<GfPlayComOpenMenu>(MM_TAG_ALLOC(GfMem_Program), InFSMenuId);
}

GfPlayComOpenMenu::GfPlayComOpenMenu(uint32 InFSMenuId)
	: GfPlayCom(GfPlayComType_OpenMenu, false)
{
	FSMenuId = InFSMenuId;
}

void GfPlayComOpenMenu::Start()
{
	GfMenuManager::OpenMenu(FSMenuId);
}

bool GfPlayComOpenMenu::Update(const fw::UpdateInfo& InUpdateInfo, bool bInExiting)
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

uint32 GfPlayComOpenMenu::GetFSMenuId() const
{
	return FSMenuId;
}
