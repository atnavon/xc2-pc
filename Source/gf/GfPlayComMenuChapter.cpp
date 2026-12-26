#include "GfPlayComMenuChapter.h"

#include "GfMenuManager.h"

GfPlayComMenuChapter* GfPlayComMenuChapter::Create(uint32 InChapter)
{
	return mm::New<GfPlayComMenuChapter>(MM_TAG_ALLOC(GfMem_Program), InChapter);
}

GfPlayComMenuChapter::GfPlayComMenuChapter(uint32 InChapter)
	: GfPlayCom(GfPlayComType_MenuChapter, false)
{
	Chapter = InChapter;
}

void GfPlayComMenuChapter::Start()
{
	GfMenuManager::OpenChapterTelop(Chapter);
}

bool GfPlayComMenuChapter::Update(const fw::UpdateInfo& InUpdateInfo, bool bInExiting)
{
	return not GfMenuManager::IsOpenChapterTelop();
}
