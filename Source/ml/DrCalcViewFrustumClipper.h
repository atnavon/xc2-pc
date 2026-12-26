#pragma once

#include "ml.h"

MM_NAMESPACE(ml)

class DrCalcViewFrustumClipper : public mm::NoCopy
{
public:
	void SetMatrix(const mm::Mat44& InViewProjMatrix);
	bool ClipTestSphere(const mm::Vec3& InCenter, float InRadius) const;
	bool ClipTestBox(const mm::Vec3& InCenter, const mm::Vec3& InSize) const;
	bool ClipTestPoints(const mm::Vec3* InPoints, uint32 InPointCount) const;

private:
	mm::Plane Planes[5];
};

MM_NAMESPACE_END()
