#include "GfFieldWeatherEffect.h"

#include "GfDataMap.h"
#include "GfFieldWeather.h"
#include "GfGameManager.h"

#include "fw/EffectManager.h"

GfFieldWeatherEffect::GfFieldWeatherEffect()
{
}

GfFieldWeatherEffect::~GfFieldWeatherEffect()
{
}

void GfFieldWeatherEffect::Create(GfWeatherType InWeatherType)
{
	if (EffectHandle)
	{
		return;
	}

	WeatherType = InWeatherType;

	if (InWeatherType != GfWeatherType_None)
	{
		if (GfGameManager::IsRoom())
		{
			bFade = true;
			FadeAlpha = 0.01f;
		}

		if (const char* EffectName = mm::String::NullIfEmpty(GfDataMap::GetWeatherEffectName(InWeatherType)))
		{
			if (fw::EffectManager* EffectManager = fw::EffectManager::GetPtr())
			{
				if (GfFieldWeather::IsDispWeather())
				{
					fw::EffectParams Params;

					Params.TessLevel = 4;
					Params.bCoverMap = true;

					EffectHandle = EffectManager->Create(EffectName, Params);
				}
			}
		}
	}
}

void GfFieldWeatherEffect::Destroy()
{
	if (EffectHandle)
	{
		fw::EffectManager::Get().Remove(EffectHandle);

		EffectHandle = fw::EffectHandle();
	}
}

void GfFieldWeatherEffect::Update(const fw::UpdateInfo& InUpdateInfo)
{
	fw::EffectManager& EffectManager = fw::EffectManager::Get();

	if (EffectHandle)
	{
		if (IsDestroyEffect())
		{
			bFade = true;
			FadeAlpha = 1.0f;
		}
		else if (not EffectManager.IsAlive(EffectHandle))
		{
			EffectHandle = fw::EffectHandle();
		}
	}

	if (IsCreateEffect())
	{
		bFade = false;

		if (EffectHandle)
		{
			EffectManager.SetAlpha(EffectHandle, 1.0f);
		}
		else
		{
			Create(WeatherType);
		}
	}

	if (bFade)
	{
		if (FadeAlpha > 0.0f)
		{
			FadeAlpha -= InUpdateInfo.ElapsedGameTime * 4.0f;

			if (FadeAlpha < 0.0f)
			{
				FadeAlpha = 0.0f;

				Destroy();
			}

			if (EffectHandle)
			{
				EffectManager.SetAlpha(EffectHandle, FadeAlpha);
			}
		}
	}

	if (EffectHandle)
	{
		EffectManager.SetSpeed(EffectHandle, InUpdateInfo.GameUpdateSpeed);
	}
}

void GfFieldWeatherEffect::FadeOut(float InDuration)
{
	if (EffectHandle)
	{
		fw::EffectManager& EffectManager = fw::EffectManager::Get();

		if (GfGameManager::IsFadeOut())
		{
			EffectManager.Remove(EffectHandle);
		}
		else
		{
			EffectManager.Dead(EffectHandle);
		}

		EffectHandle = fw::EffectHandle();
	}
}

void GfFieldWeatherEffect::SetPause(bool bInPause)
{
}

bool GfFieldWeatherEffect::IsDestroyEffect() const
{
	if (bFade)
	{
		return false;
	}

	if (WeatherType == GfWeatherType_None)
	{
		return false;
	}

	return GfGameManager::IsRoom() or not GfFieldWeather::IsDispWeather();
}

bool GfFieldWeatherEffect::IsCreateEffect() const
{
	if (not bFade)
	{
		return false;
	}

	if (WeatherType == GfWeatherType_None)
	{
		return false;
	}

	return not GfGameManager::IsRoom() and GfFieldWeather::IsDispWeather();
}
