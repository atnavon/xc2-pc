#pragma once

#include "ml.h"

MM_NAMESPACE(ml)

class DrCalcFrustumLineClipper : public mm::NoCopy
{
public:
	void SetParams(const mm::Mat44& InViewMatrix, float InFov, float InAspectRatio, const mm::Vec3& InCameraPos);
	void CreateLineNormal(mm::Vec3& OutNormal, const mm::Vec3& InStartPoint, const mm::Vec3& InVector, const mm::Vec3& InPlanePoint);
	bool ClipTest(const mm::Vec3& InRayStart, const mm::Vec3& InRayDir, float InRayRadius, float InMaxDistance = 2000.0f) const;

private:
	mm::Vec3 CameraPos = mm::Vec3::Zero;
	mm::Plane Planes[4];
	mm::Vec3 CornerRays[4];
	mm::Vec3 CornerNormals[4][2];
};

MM_NAMESPACE_END()
