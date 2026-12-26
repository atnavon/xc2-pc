#pragma once

#include "gf.h"

#include "GfSingleton.h"
#include "IGfEvent.h"

#include "mm/InlineList.h"
#include "mm/InlineQueue.h"

MM_NAMESPACE(gf)

class GfFieldWeather : public GfSingleton<GfFieldWeather>
{
public:
	static void Update(const fw::UpdateInfo& InUpdateInfo);
	static void Event_Pause(GfPauseFlags InRemovedFlags, GfPauseFlags InAddedFlags);
	static void Event_MapJump(GfEventType InType, const GfMapJumpEventParams& InParams);
	static void UpdateEvent(const fw::UpdateInfo& InUpdateInfo);
	static void UpdateWeather(const fw::UpdateInfo& InUpdateInfo);
	static void UpdateCloudSea();
	static void SetupGame();
	static void Clear();
	static void ClearWeatherList();
	static void SetDispWeather(bool bInEnable);
	static void SetWeatherPreset(GfWeatherPreset InPreset);
	static void SetWeatherType(GfWeatherType InType, bool bTimed);
	static void SetWeatherTypeForEvent(GfWeatherType InType, const char* InEffectName);
	static void CreateWeather(const GfWeatherData& InData, float InFadeDuration);
	static void CreateWeather(uint32 InMapId, GfWeatherPreset InPreset, float InFadeDuration);
	static void CreateWeatherForce(GfWeatherType InType, float InFadeDuration, const char* InEffectName);
	static void ChangeMapWeather(uint32 InPrevMapId, uint32 InMapId);
	static void ChangeWeather(uint32 InMapId);
	static void ChangeWeather(const GfWeatherData& InWeatherData);
	static void ChangeCloudSea(uint32 InMapId);
	static void ApplyMapWeather(uint32 InMapId, float InFadeDuration);
	static void ApplyWeather(float InFadeDuration);
	static void SaveMapWeather(uint32 InMapId);
	static void CreateCloudSeaCondition();
	static void DestroyCloudSeaCondition();
	static void CreateCloudSeaDefault();
	static void DestroyCloudSeaDefault();
	static void SetCloudSea(GfCloudSeaType InType);
	static float CalcWeatherDuration(uint32 InMapId, GfWeatherPreset InPreset);
	static uint32 GetWeatherPopRateTimeBonus(GfTimeRangeFlags InTimeRangeMask);
	static GfFieldWeatherInfo* GetNoFadeWeatherInfo();
	static GfFieldWeatherInfo* GetFadeInWeatherInfo();
	static GfFieldWeatherInfo* GetFadeOutWeatherInfo();
	static GfFieldWeatherInfo* GetCurrentWeatherInfo();
	static GfFieldWeatherInfo* GetSingleWeatherInfo();
	static GfWeatherType GetCurrentWeatherType();
	static const char* GetCurrentWeatherName();
	static GfWeatherPreset GetCurrentWeatherPreset();
	static uint32 GetCurrentWeatherMapId();
	static GfWeatherPresetFlags GetCurrentWeatherPresetFlags();
	static void EndCurrentWeather();
	static bool IsCurrentWeatherEnd();
	static void DestroyFadeWeatherInfo();
	static bool IsDispWeather();
	static bool IsWeatherSe();
	static GfCloudSeaType GetCurrentCloudSea();
	static GfCloudSeaType GetCloudSea(uint32 InMapId);
	static bool IsCloud2Condition(uint32 InMapId);
	static bool IsCloud2Condition(uint32 InMapId, uint32 InScenario);

	GfFieldWeather();
	virtual ~GfFieldWeather() override;

private:
	static constexpr float DEFAULT_FADE_DURATION = 4.0f;

	bool bMapReady = false;
	bool bInfiniteTime = false;
	bool bDispWeather = true;
	GfWeatherPreset TempWeatherPreset = GfWeatherPreset_None;
	uint32 DefaultCloudSeaType = 0;
	uint32 DefaultCloudSeaHandle = 0;
	uint32 ConditionCloudSeaHandle = 0;
	mm::InlineList<GfFieldWeatherInfo*, 16> WeatherInfos;
	GfMapJumpEventParams MapJumpParams;
	mm::InlineQueue<GfEventType, 16> MapJumpEvents;
};

MM_NAMESPACE_END()
