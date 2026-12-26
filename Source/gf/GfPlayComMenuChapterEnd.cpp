#include "GfPlayComMenuChapterEnd.h"

#include "GfMenuManager.h"

GfPlayComMenuChapterEnd* GfPlayComMenuChapterEnd::Create(uint32 InChapter)
{
	return mm::New<GfPlayComMenuChapterEnd>(MM_TAG_ALLOC(GfMem_Program), InChapter);
}

GfPlayComMenuChapterEnd::GfPlayComMenuChapterEnd(uint32 InChapter)
	: GfPlayCom(GfPlayComType_MenuChapterEnd, false)
{
	Chapter = InChapter;
}

void GfPlayComMenuChapterEnd::Start()
{
	GfMenuManager::OpenChapterEndTelop(Chapter);
}

bool GfPlayComMenuChapterEnd::Update(const fw::UpdateInfo& InUpdateInfo, bool bInExiting)
{
	return not GfMenuManager::IsOpenChapterTelop();
}
