#pragma once

#include "event.h"

#include "EnvTransferEvent.h"
#include "EnvTransferField.h"
#include "IManager.h"

#include "mm/Singleton.h"

MM_NAMESPACE(event)

enum EnvColorFilterType : uint32
{
	EnvColorFilterType_None,
	EnvColorFilterType_FadeIn,
	EnvColorFilterType_FadeOut,
};

enum EnvCloudSeaType : uint32
{
	EnvCloudSeaType_Default,
	EnvCloudSeaType_High,
	EnvCloudSeaType_Low,
};

enum EnvManagerFlag : uint8
{
	EnvManagerFlag_ClockStop,
	EnvManagerFlag_AutoResetScene,
	EnvManagerFlag_WeatherType,
	EnvManagerFlag_GimmickPopWait,
	EnvManagerFlag_MotionBlurDisable,
	EnvManagerFlag_Tonemap,
	EnvManagerFlag_COUNT,
};

MM_ENUM_BITMAP(EnvManagerFlag, EnvManagerFlags);

class EnvManager : public event::IManager, public mm::Singleton<event::EnvManager>
{
public:
	EnvManager();
	virtual ~EnvManager() override;
	virtual void IManager_OnMessage(event::MessageType InType) override;
	void Login();
	void Clear();
	void Update();
	void SetClock(float InClock);
	void SetClock(const char* InClock);
	void SetClockStop(bool bInClockStop);
	void SetWeatherPreset(GfWeatherPreset InPreset, float InFadeDuration);
	void SetWeatherType(GfWeatherType InType);
	void ClearWeatherType();
	void StartGimmickPopWait();
	void EndGimmickPopWait();
	void SetAutoResetScene(bool bInEnable);
	void ResetScene();
	void SetTonemap(bool bInEnable, float InStrength);
	void UpdateTonemap();
	void SetMotionBlurDisable(bool bInDisable);
	void UpdateMotionBlur();
	void SetCloudSea(event::EnvCloudSeaType InType);
	void SetColorFilter(event::EnvColorFilterType InType, uint32 InNearId, uint32 InFarId, float InDuration);
	void UpdateColorFilter();
	void PlayVignette(int32 InNearId, int32 InFarId);
	void StopVignette();
	void SaveTransferEnvironment(uint32 InEventId);
	bool HasTransferEnvironment(uint32 InEventId) const;
	void LoadTransferEnvironment(uint32 InEventId);
	void LoadFieldEnvironment();
	bool IsGimmickPopWaiting() const;

private:
	event::EnvManagerFlags Flags;
	int32 ClockHour = -1;
	int32 ClockMinute = -1;
	float TonemapStrength = 0.0f;
	event::EnvCloudSeaType CloudSeaType = event::EnvCloudSeaType_Default;
	event::EnvColorFilterType ColorFilterType = event::EnvColorFilterType_None;
	uint32 ColorFilterNearId = NO_INDEX;
	uint32 ColorFilterFarId = NO_INDEX;
	float ColorFilterDuration = 0.0f;
	float ColorFilterElapsed = 0.0f;
	fw::EffectHandle VignetteEffectHandle;
	event::EnvTransferEvent TransferEvent;
	event::EnvTransferField TransferField;
};

MM_NAMESPACE_END()
