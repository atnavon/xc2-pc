#include "GfPlayComMenuZone.h"

#include "GfMenuManager.h"

GfPlayComMenuZone* GfPlayComMenuZone::Create(uint32 InTextId)
{
	return mm::New<GfPlayComMenuZone>(MM_TAG_ALLOC(GfMem_Program), InTextId);
}

bool GfPlayComMenuZone::IsActive()
{
	return ActiveCount > 0;
}

GfPlayComMenuZone::GfPlayComMenuZone(uint32 InTextId)
	: GfPlayCom(GfPlayComType_MenuZone, false)
{
	TextId = InTextId;

	ActiveCount++;
}

GfPlayComMenuZone::~GfPlayComMenuZone()
{
	ActiveCount--;
}

void GfPlayComMenuZone::Start()
{
	GfMenuManager::OpenZoneTelop(TextId);

	Remaining = 10.0f;
}

bool GfPlayComMenuZone::Update(const fw::UpdateInfo& InUpdateInfo, bool bInExiting)
{
	Remaining -= InUpdateInfo.ElapsedGameTime;

	if (Remaining > 0.0f and GfMenuManager::IsOpenZoneTelop())
	{
		return false;
	}

	return true;
}
