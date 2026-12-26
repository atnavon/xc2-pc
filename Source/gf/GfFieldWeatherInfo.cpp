#include "GfFieldWeatherInfo.h"

#include "GfDataMap.h"
#include "GfFieldTime.h"
#include "GfPauseManager.h"

GfFieldWeatherInfo::GfFieldWeatherInfo(GfWeatherType InType, uint32 InMapId, GfWeatherPreset InPreset, float InElapsed, float InDuration, float InFadeDuration)
{
	Type = InType;
	MapId = InMapId;
	Preset = InPreset;
	Elapsed = InElapsed;
	Duration = InDuration;
	FadeDuration = InFadeDuration;

	SetMapName(GfDataMap::GetMapResourceNameByMapId(InMapId));
}

GfFieldWeatherInfo::~GfFieldWeatherInfo()
{
	Effect.Destroy();
	Sound.Destroy();
}

void GfFieldWeatherInfo::Reset(float InElapsed, float InDuration, float InFadeDuration)
{
	Elapsed = InElapsed;
	Duration = InDuration;
	FadeTime = InFadeDuration;
	FadeDuration = InFadeDuration;
	FadeAlpha = 1.0f;
}

void GfFieldWeatherInfo::End()
{
	Elapsed = Duration;
}

void GfFieldWeatherInfo::FadeOut(float InDuration)
{
	Effect.FadeOut(InDuration);
	Sound.FadeOut(InDuration);

	FadeTime = InDuration;
	FadeDuration = InDuration;
}

void GfFieldWeatherInfo::SetForceEffect(const char* InName)
{
}

void GfFieldWeatherInfo::SetElapsed(float InElapsed)
{
	Elapsed = InElapsed;
}

void GfFieldWeatherInfo::SetDuration(float InDuration)
{
	Duration = InDuration;
}

void GfFieldWeatherInfo::SetMapName(const char* InName)
{
	mm::String::Copy(MapName, mm::CountOf(MapName), InName);
}

void GfFieldWeatherInfo::SetPause(bool bInPause)
{
	Effect.SetPause(bInPause);
	Sound.SetPause(bInPause);
}

void GfFieldWeatherInfo::Update(const fw::UpdateInfo& InUpdateInfo, bool bInFadeOut, bool bInPause)
{
	Effect.Update(InUpdateInfo);
	Sound.Update(InUpdateInfo, bInFadeOut, FadeAlpha);

	if (not GfPauseManager::IsPause(GfPauseFlag_Time))
	{
		if (Elapsed < Duration)
		{
			if (not bInPause)
			{
				Elapsed += InUpdateInfo.ElapsedGameTime;
			}

			if (Elapsed > Duration)
			{
				Elapsed = Duration;
			}
		}
	}
}

bool GfFieldWeatherInfo::UpdateFadeIn(const fw::UpdateInfo& InUpdateInfo)
{
	if (InUpdateInfo.ElapsedGameTime > 0.0f and FadeTime == 0.0f)
	{
		Effect.Create(Type);
		Sound.Create(Type);
	}

	if (FadeTime >= FadeDuration)
	{
		return true;
	}

	FadeTime += InUpdateInfo.ElapsedGameTime;

	if (FadeTime >= FadeDuration)
	{
		FadeTime = FadeDuration;
		FadeAlpha = 1.0f;

		return true;
	}

	UpdateFadeAlpha();
	Update(InUpdateInfo, false, false);

	return false;
}

bool GfFieldWeatherInfo::UpdateFadeOut(const fw::UpdateInfo& InUpdateInfo)
{
	if (FadeTime <= 0.0f)
	{
		return true;
	}

	FadeTime -= InUpdateInfo.ElapsedGameTime;

	if (FadeTime <= 0.0f)
	{
		FadeTime = 0.0f;
		FadeAlpha = 0.0f;

		return true;
	}

	UpdateFadeAlpha();
	Update(InUpdateInfo, true, false);

	return false;
}

void GfFieldWeatherInfo::UpdateFadeAlpha()
{
	FadeAlpha = FadeTime / FadeDuration;
}

GfWeatherType GfFieldWeatherInfo::GetType() const
{
	return Type;
}

GfWeatherPreset GfFieldWeatherInfo::GetPreset() const
{
	return Preset;
}

float GfFieldWeatherInfo::GetElapsed() const
{
	return Elapsed;
}

float GfFieldWeatherInfo::GetDuration() const
{
	return Duration;
}

float GfFieldWeatherInfo::GetFadeAlpha() const
{
	return FadeAlpha;
}

uint32 GfFieldWeatherInfo::GetMapId()
{
	return MapId;
}

const char* GfFieldWeatherInfo::GetMapName()
{
	return MapName;
}

bool GfFieldWeatherInfo::IsTimeUp() const
{
	return Elapsed == Duration;
}

bool GfFieldWeatherInfo::IsTimeEnd() const
{
	return Duration > 0.0f and Elapsed >= Duration;
}

bool GfFieldWeatherInfo::IsTimeRangeOk() const
{
	if (mm::OneOf(Preset, GfWeatherPreset_None, GfWeatherPreset_Default))
	{
		return true;
	}

	return GfFieldTime::GetTimeRangeFlags() & GfDataMap::GetWeatherTimeBonus(MapId, Preset);
}

bool GfFieldWeatherInfo::IsPlaySe() const
{
	return Sound.IsPlay();
}
