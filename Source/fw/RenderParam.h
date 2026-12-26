#pragma once

#include "fw.h"

MM_NAMESPACE(fw)

class RenderParam : public mm::NoInstance
{
public:
	static void ResetScene(uint8 InViewIndex);
	static void SetGlobalWindPower(const mm::Vec3& InPower, uint8 InViewIndex);
	static void SetTime(uint32 InHour, uint32 InMinute, uint8 InViewIndex);
	static void SetWeather(uint32 InIndex, float InFadeDuration, uint8 InViewIndex);
	static void SetCloudSea(uint32 InIndex, uint8 InViewIndex);
	static void SetMotionBlur(bool bInEnable, uint8 InViewIndex);
	static void SetColorFilter(uint32 InNearId, uint32 InFarId, float InDuration, uint8 InViewIndex);
	static void EndWeatherFade(uint8 InViewIndex);
	static bool IsSeamMapRead();
	static bool IsShadowCacheRender();
	static bool IsRoom(const mm::Vec3& InPosition, uint8 InViewIndex);
	static uint32 GetWindIndex(uint8 InViewIndex);
};

MM_NAMESPACE_END()
