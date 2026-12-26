#pragma once

#include "gf.h"

#include "GfFieldWeatherEffect.h"
#include "GfFieldWeatherSound.h"

MM_NAMESPACE(gf)

class GfFieldWeatherInfo : public mm::NoCopy
{
public:
	explicit GfFieldWeatherInfo(GfWeatherType InType, uint32 InMapId, GfWeatherPreset InPreset, float InElapsed, float InDuration, float InFadeDuration);
	~GfFieldWeatherInfo();
	void Reset(float InElapsed, float InDuration, float InFadeDuration);
	void End();
	void FadeOut(float InDuration);
	void SetForceEffect(const char* InName);
	void SetElapsed(float InElapsed);
	void SetDuration(float InDuration);
	void SetMapName(const char* InName);
	void SetPause(bool bInPause);
	void Update(const fw::UpdateInfo& InUpdateInfo, bool bInFadeOut, bool bInPause);
	bool UpdateFadeIn(const fw::UpdateInfo& InUpdateInfo);
	bool UpdateFadeOut(const fw::UpdateInfo& InUpdateInfo);
	void UpdateFadeAlpha();
	GfWeatherType GetType() const;
	GfWeatherPreset GetPreset() const;
	float GetElapsed() const;
	float GetDuration() const;
	float GetFadeAlpha() const;
	uint32 GetMapId();
	const char* GetMapName();
	bool IsTimeUp() const;
	bool IsTimeEnd() const;
	bool IsTimeRangeOk() const;
	bool IsPlaySe() const;

private:
	GfWeatherType Type = GfWeatherType_None;
	uint32 MapId = 0;
	GfWeatherPreset Preset = GfWeatherPreset_None;
	float Elapsed = 0.0f;
	float Duration = 0.0f;
	float FadeTime = 0.0f;
	float FadeDuration = 0.0f;
	float FadeAlpha = 0.0f;
	GfFieldWeatherEffect Effect;
	GfFieldWeatherSound Sound;
	char MapName[8] = { '\0' };
};

MM_NAMESPACE_END()
