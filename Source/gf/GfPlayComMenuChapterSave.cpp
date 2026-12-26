#include "GfPlayComMenuChapterSave.h"

#include "GfDataUtil.h"
#include "GfMenuManager.h"
#include "GfPlayFactory.h"

GfPlayComMenuChapterSave* GfPlayComMenuChapterSave::Create(uint32 InEventId)
{
	return mm::New<GfPlayComMenuChapterSave>(MM_TAG_ALLOC(GfMem_Program), InEventId);
}

bool GfPlayComMenuChapterSave::IsDisp()
{
	return bDisp;
}

GfPlayComMenuChapterSave::GfPlayComMenuChapterSave(uint32 InEventId)
	: GfPlayCom(GfPlayComType_MenuChapterSave, false)
{
	EventId = InEventId;

	bDisp = true;
}

void GfPlayComMenuChapterSave::Start()
{
	GfDataUtil::SetChapterSave(EventId, GfDataUtil::GetScenario());

	bOpen = false;
}

void GfPlayComMenuChapterSave::End()
{
	GfPlayFactory::CreateOneEvent(EventId);

	bDisp = false;
}

bool GfPlayComMenuChapterSave::Update(const fw::UpdateInfo& InUpdateInfo, bool bInExiting)
{
	if (not bOpen)
	{
		GfMenuManager::OpenSave();

		bOpen = true;

		return false;
	}

	return not GfMenuManager::IsOpenFullscreen();
}
