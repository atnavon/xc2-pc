#pragma once

#include "ml.h"

MM_NAMESPACE(ml)

enum DrCalcShadowClipType : uint8
{
	DrCalcShadowClipType_Outside,
	DrCalcShadowClipType_Inside,
	DrCalcShadowClipType_Intersect,
};

class DrCalcShadowFrustumClipper : public mm::NoCopy
{
public:
	void SetMatrix(const mm::Mat44& InViewProjMatrix);
	bool ClipTestSphere(const mm::Vec3& InCenter, float InRadius) const;
	ml::DrCalcShadowClipType ClipTestSphereEx(const mm::Vec3& InCenter, float InRadius) const;
	bool ClipTestBox(const mm::Vec3& InCenter, const mm::Vec3& InSize) const;
	bool ClipTestPoints(const mm::Vec3* InPoints, uint32 InPointCount) const;

private:
	mm::Plane Planes[4];
};

MM_NAMESPACE_END()
