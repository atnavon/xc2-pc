#pragma once

#include "gf.h"

#include "fw/Camera.h"

MM_NAMESPACE(gf)

class GfMenuBladeCreateCamera : public fw::Camera
{
public:
	MM_RTTI_CHILD(GfMenuBladeCreateCamera, fw::Camera);

	GfMenuBladeCreateCamera();
	virtual ~GfMenuBladeCreateCamera() override;
	virtual void Update(const fw::UpdateInfo& InUpdateInfo) override;
	void SetDefault(const mm::Vec3& InPosition, const mm::Vec3& InRotation);
	void SetYaw(float InYaw, bool bInForward, float InDuration);
	void SetYawOffset(float InOffset);

private:
	mm::Vec3 DefaultPos = mm::Vec3::Zero;
	mm::Vec3 DefaultRot = mm::Vec3::Zero;
	mm::Vec3 CurrentPos = mm::Vec3::Zero;
	mm::Vec3 CurrentRot = mm::Vec3::Zero;
	float YawAnimDuration = 0.0f;
	float YawAnimElapsed = 0.0f;
	float YawOffset = 0.0f;
	float Yaw = 0.0f;
	float YawAnimTarget = 0.0f;
	float YawAnimStart = 0.0f;
};

MM_NAMESPACE_END()
