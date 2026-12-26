#include "GfPlayComArtsMovie.h"

#include "GfArtsMovie.h"
#include "GfGameState.h"
#include "GfSequentialPlay.h"

GfPlayComArtsMovie* GfPlayComArtsMovie::Create(const char* InFileName)
{
	return mm::New<GfPlayComArtsMovie>(MM_TAG_ALLOC(GfMem_Program), InFileName);
}

GfPlayComArtsMovie::GfPlayComArtsMovie(const char* InFileName)
	: GfPlayCom(GfPlayComType_ArtsMovie, true)
{
	FileName = InFileName;
}

void GfPlayComArtsMovie::Start()
{
	GfArtsMovie::Get().StartSetup(FileName);
}

void GfPlayComArtsMovie::End()
{
	GfArtsMovie::Destroy();
}

bool GfPlayComArtsMovie::Update(const fw::UpdateInfo& InUpdateInfo, bool bInExiting)
{
	if (not GfArtsMovie::GetPtr())
	{
		return true;
	}

	GfArtsMovie::Get().Update(InUpdateInfo);

	return false;
}
