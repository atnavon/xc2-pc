#include "GfArenaJingle.h"

#include "GfSoundManager.h"

GfArenaJingle::GfArenaJingle()
{
	CategoryHandle = GfSoundManager::CreateCategoryHandle();
}

GfArenaJingle::~GfArenaJingle()
{
	GfSoundManager::ReleaseCategoryHandle(CategoryHandle);
}

void GfArenaJingle::Update(const fw::UpdateInfo& InUpdateInfo)
{
	if (Delay > 0.0f)
	{
		Delay -= InUpdateInfo.ElapsedGameTime;

		if (Delay <= 0.0f)
		{
			Delay = 0.0f;
			SoundHandle = GfSoundManager::PlayBgm(BgmId, Volume, false, fw::SoundCategory_System);
			Volume = 0.0f;
			BgmId = 0;
		}
	}

	if (SoundHandle and not GfSoundManager::IsPlaying(SoundHandle))
	{
		Stop();
	}
}

void GfArenaJingle::Play(uint32 InBgmId, float InVolume, float InDelay)
{
	if (SoundHandle)
	{
		return;
	}

	Volume = InVolume;
	BgmId = InBgmId;
	Delay = InDelay + 0.001f;

	GfSoundManager::SetCategoryVolume(CategoryHandle, fw::SoundCategory_Bgm, 0.0f, 1.0f);
}

void GfArenaJingle::Stop()
{
	Delay = 0.0f;
	BgmId = 0;

	GfSoundManager::SetCategoryVolume(CategoryHandle, fw::SoundCategory_Bgm, 1.0f, 1.0f);
	GfSoundManager::Stop(SoundHandle, 1.0f);

	SoundHandle = GfSoundHandle();
}
