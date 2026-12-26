#pragma once

#include "gf.h"

#include "GfSingleton.h"

MM_NAMESPACE(gf)

enum GfGameSpeedType : uint32
{
	GfGameSpeedType_Global,
	GfGameSpeedType_Play,
	GfGameSpeedType_Field,
	GfGameSpeedType_Game,
	GfGameSpeedType_Stop,
	GfGameSpeedType_Event,
	GfGameSpeedType_UI,
	GfGameSpeedType_COUNT,
};

struct GfGameSpeedLayerInfo
{
	float BaseSpeed = 1.0f;
	float SalvageSpeed = 1.0f;
	float Speed = 1.0f;
	bool bDirty = true;
};

class GfGameSpeed : public GfSingleton<GfGameSpeed>
{
public:
	static void Clear();
	static void Update(const fw::UpdateInfo& InUpdateInfo);
	static void SetSpeed(GfGameSpeedType InType, float InSpeed);
	static void SetIntervalSpeed(float InSpeed, float InDuration);
	static void SetGlobalSpeed(float InSpeed);
	static void SetPlaySpeed(float InSpeed);
	static void SetSalvageSpeed(float InSpeed);
	static void SetSalvageCharacterSpeed(float InSpeed);
	static void SetLayerSpeed(GfObjLayer InLayer, float InSpeed);
	static float GetSpeed(GfGameSpeedType InType);
	static float GetGlobalSpeed();
	static float GetPlaySpeed();
	static float GetLayerSpeed(GfObjLayer InLayer);

	GfGameSpeed();
	virtual ~GfGameSpeed() override;
	void UpdateLayerSpeeds(const fw::UpdateInfo& InUpdateInfo);

private:
	float IntervalSpeed = 1.0f;
	float IntervalRemaining = 0.0f;
	GfGameSpeedLayerInfo Speeds[GfGameSpeedType_COUNT];
};

MM_NAMESPACE_END()
