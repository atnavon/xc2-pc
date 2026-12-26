#include "GfFieldWeatherSound.h"

#include "GfDataMap.h"
#include "GfFieldWeather.h"
#include "GfGameManager.h"
#include "GfSoundManager.h"

#include "fw/SoundCommon.h"

GfFieldWeatherSound::GfFieldWeatherSound()
{
}

GfFieldWeatherSound::~GfFieldWeatherSound()
{
}

void GfFieldWeatherSound::Create(GfWeatherType InWeatherType)
{
	if (WeatherType != InWeatherType)
	{
		bEmpty = false;
	}

	WeatherType = InWeatherType;

	if (InWeatherType != GfWeatherType_None)
	{
		if (not bEmpty and GfFieldWeather::IsDispWeather() and not GfGameManager::IsFadeOut())
		{
			if (const char* SoundName = GfDataMap::GetWeatherSoundName(WeatherType))
			{
				if (not mm::String::IsEmpty(SoundName))
				{
					GfSoundSeParams SeParams;

					SeParams.SoundName = SoundName;
					SeParams.Category = fw::SoundCategory_Weather;

					SoundHandle = GfSoundManager::PlaySe(SeParams);

					if (not SoundHandle)
					{
						bEmpty = true;
					}

					if (const char* BeginSoundName = mm::String::NullIfEmpty(GfDataMap::GetWeatherSoundBeginName(WeatherType)))
					{
						GfSoundSeParams BeginSeParams;

						BeginSeParams.SoundName = BeginSoundName;
						BeginSeParams.Category = fw::SoundCategory_Weather;

						GfSoundManager::PlaySe(BeginSeParams);
					}
				}
				else
				{
					bEmpty = true;
				}
			}
		}
	}
}

void GfFieldWeatherSound::Destroy()
{
	if (SoundHandle)
	{
		GfSoundManager::Stop(SoundHandle, 4.0f);

		SoundHandle = GfSoundHandle();
	}
}

void GfFieldWeatherSound::Update(const fw::UpdateInfo& InUpdateInfo, bool bInWeatherFadeOut, float InWeatherFadeAlpha)
{
	float FadeSpeed;

	if (GfGameManager::IsLeaveGame())
	{
		FadeSpeed = -1.0f;
	}
	else if (IsDestroySound() or GfGameManager::IsRoom())
	{
		FadeSpeed = -0.5f;
	}
	else
	{
		FadeSpeed = 1.0f;
	}

	FadeAlpha += InUpdateInfo.ElapsedGameTime * FadeSpeed;

	float FadeAlphaMin = 0.5f;

	if (IsDestroySound() or not GfGameManager::IsRoom())
	{
		FadeAlphaMin = 0.0f;
	}

	FadeAlpha = mm::Math::Clamp(FadeAlpha, FadeAlphaMin, 1.0f);

	if (SoundHandle)
	{
		if (not GfSoundManager::IsPlaying(SoundHandle))
		{
			SoundHandle = GfSoundHandle();
		}
	}

	if (IsCreateSound(InWeatherFadeAlpha))
	{
		if (not bInWeatherFadeOut)
		{
			Create(WeatherType);
		}
	}
	else
	{
		if ((FadeAlpha * InWeatherFadeAlpha) <= 0.0f)
		{
			FadeAlpha = 0.0f;

			Destroy();
		}
	}

	if (SoundHandle)
	{
		GfSoundManager::SetVolume(SoundHandle, FadeAlpha * InWeatherFadeAlpha, 0.0f);
	}
}

void GfFieldWeatherSound::FadeOut(float InDuration)
{
	if (SoundHandle)
	{
		GfSoundManager::Stop(SoundHandle, InDuration);

		SoundHandle = GfSoundHandle();
	}
}

void GfFieldWeatherSound::SetPause(bool bInPause)
{
}

bool GfFieldWeatherSound::IsDestroySound() const
{
	return not GfFieldWeather::IsDispWeather() or GfGameManager::IsGameStarting() or GfGameManager::IsLeaveGame();
}

bool GfFieldWeatherSound::IsCreateSound(float InWeatherFadeAlpha) const
{
	if (SoundHandle)
	{
		return false;
	}

	return (FadeAlpha * InWeatherFadeAlpha) > 0.0f
		and GfFieldWeather::IsDispWeather()
		and not GfGameManager::IsGameStarting()
		and not GfGameManager::IsLeaveGame();
}

bool GfFieldWeatherSound::IsPlay() const
{
	if (SoundHandle)
	{
		return true;
	}

	return false;
}
