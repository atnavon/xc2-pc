#pragma once

#include "ml.h"

#include "DrEnvVolumePack.h"

#include "mm/IntrusiveList.h"

MM_NAMESPACE(ml)

class DrEnvVolumeManager : public mm::NoCopy
{
public:
	explicit DrEnvVolumeManager(ml::DrManager* InDrawManager);
	~DrEnvVolumeManager();
	void Update();
	void UpdateWeatherFade(bool bInWeatherChanged);
	void UpdateCloudFade(bool bInWeatherChanged, bool bInReset);
	void UpdateRainFade(bool bInWeatherChanged);
	void UpdatePostParams(bool bInWeatherChanged);
	void UpdateCloudParams(float InIntervalBlendAlpha, const ml::bin::DrEnvPostParamTimeInterval* InBinCurInterval, const ml::bin::DrEnvPostParamTimeInterval* InBinPrevInterval);
	ml::DrEnvVolumePack* CreateVolumePack(const void* InBinData);
	float GetDayTime() const;
	uint32 GetWeather() const;
	void ParamLerp(float& InOutValue, float InIntervalValue, float InFadeAlpha);
	void ParamLerp(float& InOutValue, float InPrevIntervalValue, float InIntervalValue, float InIntervalAlpha, float InFadeAlpha);
	void ParamLerp(uint32& InOutValue, uint32 InIntervalValue, float InFadeAlpha);
	void ParamLerp(uint32& InOutValue, uint32 InPrevIntervalValue, uint32 InIntervalValue, float InIntervalAlpha, float InFadeAlpha);
	bool Query(ml::DrEnvVolumeQueryResult* OutResult, const mm::Vec3& InPosition, float InRange);
	const ml::DrEnvVolumeQueryResult& GetLastQueryResult() const;

private:
	ml::DrManager* DrawManager = nullptr;
	ml::DrEnvVolumePack* ActivePack = nullptr;
	int32 ActivePostParamId = NO_INDEX;
	uint32 Weather = 0;
	float DayTime = 0.0f;
	float WeatherFadeRemaining = 0.0f;
	float WeatherFadeAlpha = 1.0f;
	float RainFadeRemaining = 0.0f;
	float RainFadeAlpha = 1.0f;
	float CloudFadeRemaining = 0.0f;
	float CloudFadeAlpha = 1.0f;
	mm::IntrusiveList<ml::DrEnvVolumePack> Packs;
	mm::IntrusiveList<ml::DrEnvVolumePack> PendingAddPacks_Dbl[2];
	ml::DrEnvVolumeQueryResult LastQueryResult;
};

MM_NAMESPACE_END()
