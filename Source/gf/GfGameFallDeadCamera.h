#pragma once

#include "gf.h"

#include "fw/Camera.h"

MM_NAMESPACE(gf)

class GfGameFallDeadCamera : public fw::Camera
{
public:
	MM_RTTI_CHILD(GfGameFallDeadCamera, fw::Camera);

	GfGameFallDeadCamera();
	virtual ~GfGameFallDeadCamera() override;
	virtual void OnActivate() override;
	virtual void Update(const fw::UpdateInfo& InUpdateInfo) override;

private:
	mm::Vec3 Position = mm::Vec3::Zero;
	mm::Vec3 Target = mm::Vec3::Zero;
	mm::Vec3 Offset = mm::Vec3::Zero;
};

MM_NAMESPACE_END()
