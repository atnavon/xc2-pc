#pragma once

#include "event.h"

#include "IManager.h"

#include "mm/Singleton.h"

MM_NAMESPACE(event)

enum DepthOfFieldAxisType : uint32
{
	DepthOfFieldAxisType_None,
	DepthOfFieldAxisType_Pos,
	DepthOfFieldAxisType_Say,
	DepthOfFieldAxisType_CharaStart,
};

enum DepthOfFieldManagerFlag : uint8
{
	DepthOfFieldManagerFlag_Enable,
	DepthOfFieldManagerFlag_AutoDistance,
	DepthOfFieldManagerFlag_COUNT,
};

MM_ENUM_BITMAP(DepthOfFieldManagerFlag, DepthOfFieldManagerFlags);

class DepthOfFieldManager : public event::IManager, public mm::Singleton<event::DepthOfFieldManager>
{
public:
	DepthOfFieldManager();
	virtual ~DepthOfFieldManager() override;
	virtual void IManager_OnMessage(event::MessageType InType) override;
	void Update();
	void Play(event::DepthOfFieldAxisType InAxisType, uint32 InPresetId);
	void Play(event::DepthOfFieldAxisType InAxisType, float InAxisDistance, float InRange, float InPixelRatio, float InAperture, float InStrength, float InBlend, uint32 InScaleLevel, bool bInHighQuality);
	void PlaySimple(uint32 InFocusIndex, uint32 InPresetId);
	void PlaySimple(uint32 InFocusIndex, float InFocusMin, float InPixelRatio, float InAperture, float InStrength, float InBlend, uint32 InScaleLevel, bool bInHighQuality);
	void Stop();
	void UpdateDistance();

private:
	event::DepthOfFieldManagerFlags Flags;
	event::DepthOfFieldAxisType AxisType = event::DepthOfFieldAxisType_Pos;
	float AxisDistance = 0.0f;
	float Distance = 0.0f;
	float Range = 5.0f;
	bool bAutoFocus = false;
	uint32 FocusIndex = 0;
	float FocusMin = 0.1f;
	float PixelRatio = 5.0f;
	float Aperture = 0.6f;
	float Strength = 4.0f;
	float Blend = 1.0f;
	uint32 ScaleLevel = 0;
	bool bHighQuality = false;
};

MM_NAMESPACE_END()
