#pragma once

#include "gf.h"

MM_NAMESPACE(gf)

class GfFieldWeatherEffect : public mm::NoCopy
{
public:
	GfFieldWeatherEffect();
	~GfFieldWeatherEffect();
	void Create(GfWeatherType InWeatherType);
	void Destroy();
	void Update(const fw::UpdateInfo& InUpdateInfo);
	void FadeOut(float InDuration);
	void SetPause(bool bInPause);
	bool IsDestroyEffect() const;
	bool IsCreateEffect() const;

private:
	GfWeatherType WeatherType = GfWeatherType_None;
	bool bFade = false;
	float FadeAlpha = 1.0f;
	fw::EffectHandle EffectHandle;
};

MM_NAMESPACE_END()
