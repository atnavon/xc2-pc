#pragma once

#include "gf.h"

MM_NAMESPACE(gf)

class GfDataMap : public mm::NoInstance
{
public:
	static GfWeatherData& GetWeatherData(uint32 InMapId);
	static GfWeatherData& GetEmptyWeatherData();
	static uint32 GetMapId(uint32 InMapJumpId);
	static uint32 GetMapJumpId(uint32 InMapId);
	static uint32 GetEventMapJumpId(uint32 InMapId);
	static uint32 GetZoneId(uint32 InMapId);
	static uint32 GetDevelopZoneId(uint32 InMapId);
	static const char* GetMapResourceName(uint32 InMapJumpId);
	static const char* GetMapResourceNameByMapId(uint32 InMapId);
	static const char* GetWeatherName(GfWeatherType InWeatherType);
	static const char* GetWeatherEffectName(GfWeatherType InWeatherType);
	static const char* GetWeatherSoundName(GfWeatherType InWeatherType);
	static const char* GetWeatherSoundBeginName(GfWeatherType InWeatherType);
	static GfWeatherPreset GetWeatherPreset(uint32 InMapId, GfWeatherType InWeatherType);
	static GfWeatherType GetWeatherType(uint32 InMapId, GfWeatherPreset InPreset);
	static uint32 GetWeatherPopRate(uint32 InMapId, GfWeatherPreset InPreset);
	static uint32 GetWeatherTimeEnd(uint32 InMapId, GfWeatherPreset InPreset);
	static GfTimeRangeFlags GetWeatherTimeBonus(uint32 InMapId, GfWeatherPreset InPreset);
	static uint32 GetWeatherForceOnCondition(uint32 InMapId, GfWeatherPreset InPreset);
	static uint32 GetWeatherForceOffCondition(uint32 InMapId, GfWeatherPreset InPreset);
	static GfCloudSeaType GetCloudSeaType(uint32 InMapId);
	static void SetCloudSeaType(uint32 InMapId, GfCloudSeaType InType);
	static ui::Str GetName(uint32 InMapId);
	static bool IsArcadiaDestroy();
	static bool IsMapComplete(uint32 InMapId);
	static void SetMapComplete(uint32 InMapId);
};

MM_NAMESPACE_END()
