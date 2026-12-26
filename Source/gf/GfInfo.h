#pragma once

#include "gf.h"

#include "GfSingleton.h"

MM_NAMESPACE(gf)

class GfInfo : public GfSingleton<GfInfo>
{
public:
	static void Update(const fw::UpdateInfo& InUpdateInfo);
	static float GetFrameTime();
	static const mm::Vec2i16& GetScreenSize();
	static const mm::Mat44& GetViewMatrix();
	static const mm::Mat44& GetProjMatrix();
	static const mm::Mat44& GetViewProjMatrix();
	static const mm::Vec3& GetCameraPosition();
	static const mm::Vec3& GetCameraTarget();
	static const mm::Vec2i16& GetCameraSize();
	static float GetCameraFov();

	GfInfo();
	virtual ~GfInfo() override;

private:
	mm::Mat44 ViewMatrix = mm::Mat44::Identity;
	mm::Mat44 ProjMatrix = mm::Mat44::Identity;
	mm::Mat44 ViewProjMatrix = mm::Mat44::Identity;
	mm::Vec3 CameraPosition = mm::Vec3::Zero;
	mm::Vec3 CameraTarget = mm::Vec3::Zero;
	mm::Vec3 CameraRotation = mm::Vec3::Zero;
	mm::Vec2i16 CameraSize = mm::Vec2i16::Zero;
	float CameraFov = 40.0f;
	mm::Vec2i16 ScreenSize = mm::Vec2i16::Zero;
	float FrameTime = 0.0f;
};

MM_NAMESPACE_END()
