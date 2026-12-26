#pragma once

#include "gf.h"

MM_NAMESPACE(gf)

class GfFieldWeatherSound : public mm::NoCopy
{
public:
	GfFieldWeatherSound();
	~GfFieldWeatherSound();
	void Create(GfWeatherType InWeatherType);
	void Destroy();
	void Update(const fw::UpdateInfo& InUpdateInfo, bool bInWeatherFadeOut, float InWeatherFadeAlpha);
	void FadeOut(float InDuration);
	void SetPause(bool bInPause);
	bool IsDestroySound() const;
	bool IsCreateSound(float InWeatherFadeAlpha) const;
	bool IsPlay() const;

private:
	GfWeatherType WeatherType = GfWeatherType_None;
	GfSoundHandle SoundHandle;
	float FadeAlpha = 1.0f;
	bool bEmpty = false;
};

MM_NAMESPACE_END()
