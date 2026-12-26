#pragma once

#include "ml.h"

MM_NAMESPACE(ml)

class DrEnvTime : public mm::NoCopy
{
public:
	void Initialize(const ml::bin::DrEnvTimeData* InBinData);
	void Update(ml::DrManager* InDrawManager, uint8 InViewIndex, bool bInZoneChanged);
	void UpdateLight(mm::Col3& OutColor, float& OutShadowStrength, int32 InTimeGroupIndex, float InIntensity);
	void UpdateFog(ml::DrFogObj* InFogObj, const ml::bin::DrEnvFog* InBinFog);
	bool IsWeatherFade();
	float GetWeatherFadeAlpha();
	float GetWeatherFadeRemaining();

private:
	const ml::bin::DrEnvTimeData* BinData = nullptr;
	const ml::bin::DrEnvTimeGroup* BinGroups = nullptr;
	uint32 GroupCount = 0;
	float DayTime = 0.0f;
	uint32 Weather = 0;
	float WeatherFadeRemaining = 0.0f;
	float WeatherFadeAlpha = 1.0f;
};

MM_NAMESPACE_END()
