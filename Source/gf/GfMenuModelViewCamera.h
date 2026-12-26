#pragma once

#include "gf.h"

#include "fw/Camera.h"

MM_NAMESPACE(gf)

class GfMenuModelViewCamera : public fw::Camera
{
public:
	MM_RTTI_CHILD(GfMenuModelViewCamera, fw::Camera);

	explicit GfMenuModelViewCamera(const mm::Vec3& InPosition, const mm::Vec3& InRotation);
	virtual ~GfMenuModelViewCamera() override;
	void UpdateLookAt();
	void SetPosition(const mm::Vec3& InPosition);
	void SetYaw(float InYaw);
	const mm::Vec3& GetPosition() const;
	const mm::Vec3& GetRotation() const;

private:
	mm::Vec3 Position = mm::Vec3::Zero;
	mm::Vec3 Rotation = mm::Vec3::Zero;
};

MM_NAMESPACE_END()
