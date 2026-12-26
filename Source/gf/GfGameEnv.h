#pragma once

#include "gf.h"

#include "GfSingleton.h"

#include "mm/Counter.h"
#include "mm/InlineQueue.h"

MM_NAMESPACE(gf)

struct GfTempWeatherInfo
{
	GfWeatherPreset Preset;
	uint32 Priority;
	uint32 Handle;
};

struct GfCloudSeaInfo
{
	GfCloudSeaType Type;
	uint32 Priority;
	uint32 Handle;
};

struct GfColorFilterInfo
{
	uint32 NearId;
	uint32 FarId;
	float Duration;
	uint32 Priority;
	uint32 Handle;
};

class GfGameEnv : public GfSingleton<GfGameEnv>
{
public:
	static void Clear();
	static void Update(const fw::UpdateInfo& InUpdateInfo);
	static void Event_GameState(GfGameStateType InPrevState, GfGameStateType InState);
	static void Event_PlayEvent(GfEventType InType, uint32 InEventId);
	static void Event_MapJump(GfEventType InType, const GfMapJumpEventParams& InParams);
	static void SetMapId(uint32 InMapId, uint32 InMapJumpId);
	static uint32 CreateTempWeather(GfWeatherPreset InPreset, uint32 InPriority);
	static void DestroyTempWeather(uint32 InHandle);
	static uint32 CreateCloudSea(GfCloudSeaType InType, uint32 InPriority);
	static void DestroyCloudSea(uint32 InHandle);
	static void SetCloudSea(uint32 InHandle, GfCloudSeaType InType);
	static void ApplyCloudSea();
	static uint32 CreateColorFilter(uint32 InNearId, uint32 InFarId, float InDuration, uint32 InPriority);
	static void DestroyColorFilter(uint32 InHandle);
	static void SetColorFilter(uint32 InHandle, uint32 InNearId, uint32 InFarId, float InDuration);
	static void ApplyColorFilter();
	static GfWeatherPreset GetTempWeatherPreset();
	static uint32 GetMapId();
	static uint32 GetMapJumpId();
	static GfCloudSeaType GetCloudSea(uint32 InHandle);
	static GfCloudSeaType GetCurrentCloudSea();
	static bool IsMapJump();
	static bool IsMapJumpFade();
	static bool IsMapJumpWithSaveData();
	static bool IsRoom();

	GfGameEnv();
	virtual ~GfGameEnv() override;
	void UpdateRoom();

private:
	uint32 MapId = 0;
	uint32 MapJumpId = 0;
	bool bMapJump = false;
	bool bMapJumpWithSaveData = false;
	bool bMapJumpFade = false;
	int32 RoomCounter = 0;
	mm::InlineQueue<GfCloudSeaInfo, 16> CloudSeaQueue;
	mm::FixedCounter<uint32, 1, UINT32_MAX> CloudSeaHandleCounter;
	mm::InlineQueue<GfTempWeatherInfo, 16> TempWeatherQueue;
	mm::FixedCounter<uint32, 1, UINT32_MAX> TempWeatherHandleCounter;
	mm::InlineQueue<GfColorFilterInfo, 16> ColorFilterQueue;
	mm::FixedCounter<uint32, 1, UINT32_MAX> ColorFilterHandleCounter;
};

MM_NAMESPACE_END()
