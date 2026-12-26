#include "GfArtsMovie.h"

#include "GfMovieManager.h"
#include "GfPlayFactory.h"

#include "mm/InlineString.h"

GfArtsMovie* GfArtsMovie::Create()
{
	if (not GfPlayFactory::CreateArtsMovie("bf99000001"))
	{
		return nullptr;
	}

	mm::New<GfArtsMovie>(MM_TAG_ALLOC(GfMem_Program));

	return This;
}

void GfArtsMovie::Destroy()
{
	mm::Delete(GfMem_Program, This);
}

GfArtsMovie::GfArtsMovie()
{
}

GfArtsMovie::~GfArtsMovie()
{
}

void GfArtsMovie::StartSetup(const char* InFileName)
{
	GfMovieManager::Open(false);

	if (GfMovieManager::Load(mm::Str128::Format("/stream/movie/%s.webm", InFileName)))
	{
		TimeoutElapsed = 0.0f;
		State = GfArtsMovieState_Setup;
		UpdateCallback = &GfArtsMovie::UpdateSetup;
	}
	else
	{
		UpdateCallback = &GfArtsMovie::UpdateCleanup;
	}
}

void GfArtsMovie::Update(const fw::UpdateInfo& InUpdateInfo)
{
	UpdateCallback.TryInvoke(this, InUpdateInfo);
}

void GfArtsMovie::UpdateSetup(const fw::UpdateInfo& InUpdateInfo)
{
	if (GfMovieManager::IsStandby())
	{
		TimeoutElapsed = 0.0f;

		GfMovieManager::Play();

		State = GfArtsMovieState_Play;
		UpdateCallback = &GfArtsMovie::UpdatePlay;
	}
	else
	{
		TimeoutElapsed += ml::TimeToFrame(InUpdateInfo.ElapsedRealTime);

		if (TimeoutElapsed >= 90.0f)
		{
			TimeoutElapsed = 0.0f;
			UpdateCallback = &GfArtsMovie::UpdateCleanup;
		}
	}
}

void GfArtsMovie::UpdatePlay(const fw::UpdateInfo& InUpdateInfo)
{
	if (not GfMovieManager::IsPlaying())
	{
		UpdateCallback = &GfArtsMovie::UpdateCleanup;
	}
}

void GfArtsMovie::UpdateCleanup(const fw::UpdateInfo& InUpdateInfo)
{
	GfMovieManager::Close();

	State = GfArtsMovieState_End;
	UpdateCallback = nullptr;
}

GfArtsMovieState GfArtsMovie::GetState() const
{
	return State;
}
