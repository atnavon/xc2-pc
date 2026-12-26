#pragma once

#include "gf.h"

#include "fw/CameraPlugin.h"

#include "mm/PtrSingleton.h"

MM_NAMESPACE(gf)

class GfShipRollCamPlugin : public fw::CameraPlugin, public mm::PtrSingleton<GfShipRollCamPlugin>
{
public:
	MM_RTTI_CHILD(GfShipRollCamPlugin, fw::CameraPlugin);

	static void SetEnable(bool bInRoll, bool bInPitch);

	explicit GfShipRollCamPlugin(mm::MemHandle InMemHandle);
	virtual ~GfShipRollCamPlugin() override;
	virtual void Update(const fw::UpdateInfo& InUpdateInfo, fw::Camera* InCamera) override;
	void UpdateRollTarget(const GfPlayerCameraParams* InCameraParams);
	void UpdatePitchTarget(const GfPlayerCameraParams* InCameraParams);

private:
	bool bRoll = false;
	bool bPitch = false;
	bool bRollDir = false;
	bool bPitchDir = false;
	float Roll = 0.0f;
	float RollTarget = 0.0f;
	float RollAlpha = 0.0f;
	float Pitch = 0.0f;
	float PitchTarget = 0.0f;
	float PitchAlpha = 0.0f;
};

MM_NAMESPACE_END()
