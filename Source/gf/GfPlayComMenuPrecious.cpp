#include "GfPlayComMenuPrecious.h"

#include "GfManager.h"
#include "GfMenuManager.h"

GfPlayComMenuPrecious* GfPlayComMenuPrecious::Create(uint32 InItemId)
{
	return mm::New<GfPlayComMenuPrecious>(MM_TAG_ALLOC(GfMem_Program), InItemId);
}

bool GfPlayComMenuPrecious::IsActive()
{
	return ActiveCount != 0;
}

bool GfPlayComMenuPrecious::IsDisp()
{
	return DispCount != 0;
}

GfPlayComMenuPrecious::GfPlayComMenuPrecious(uint32 InItemId)
	: GfPlayCom(GfPlayComType_MenuPrecious, false)
{
	ItemId = InItemId;

	ActiveCount++;
}

GfPlayComMenuPrecious::~GfPlayComMenuPrecious()
{
	--ActiveCount;
}

void GfPlayComMenuPrecious::Start()
{
	if (not GfManager::IsExecModeTheater())
	{
		GfMenuManager::OpenPreciousWindow(ItemId);
	}

	DispCount++;
}

void GfPlayComMenuPrecious::End()
{
	--DispCount;
}

bool GfPlayComMenuPrecious::Update(const fw::UpdateInfo& InUpdateInfo, bool bInExiting)
{
	return not GfMenuManager::IsOpenPreciousWindow();
}
