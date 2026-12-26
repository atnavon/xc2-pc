#pragma once

#include "gf.h"

#include "fw/Camera.h"

#include "mm/PtrSingleton.h"

MM_NAMESPACE(gf)

class GfScriptCamera : public fw::Camera, public mm::PtrSingleton<GfScriptCamera>
{
public:
	MM_RTTI_CHILD(GfScriptCamera, fw::Camera);

	static void Start(const mm::Vec3& InPosition, const mm::Vec3& InRotation, float InBlendDuration);
	static void End(float InBlendDuration);
	static void Move(const mm::Vec3& InPosition, const mm::Vec3& InRotation, float InDuration);

	explicit GfScriptCamera(const mm::Vec3& InPosition, const mm::Vec3& InRotation);
	virtual ~GfScriptCamera() override;
	virtual void Update(const fw::UpdateInfo& InUpdateInfo) override;
	void UpdateLookAt();

private:
	mm::Vec3 StartPosition = mm::Vec3::Zero;
	mm::Vec3 StartRotation = mm::Vec3::Zero;
	mm::Vec3 EndPosition = mm::Vec3::Zero;
	mm::Vec3 EndRotation = mm::Vec3::Zero;
	mm::Vec3 Position = mm::Vec3::Zero;
	mm::Vec3 Rotation = mm::Vec3::Zero;
	float Duration = 0.0f;
	float Elapsed = 0.0f;
};

MM_NAMESPACE_END()
