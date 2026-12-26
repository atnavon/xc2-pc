#pragma once

#include "ml.h"

#include "DrCalcLightFrustumClipper.h"
#include "DrPixelShadowObj.h"

MM_NAMESPACE(ml)

class DrPixelShadowObjDirectional : public ml::DrPixelShadowObj
{
public:
	explicit DrPixelShadowObjDirectional(ml::DrManager* InDrawManager, ml::DrLightObjDirectional* InLightObj);
	virtual ~DrPixelShadowObjDirectional() override;
	virtual void BeginUpdateView() override;
	virtual void EndUpdateView() override;
	virtual bool ClipTest(const mm::Vec3& InCenter, float InRadius) const override;
	void UpdateMatrices(const mm::Vec3& InBoundsMin, const mm::Vec3& InBoundsMax, float InViewNear, float InViewFar);
	bool AddCaster(const mm::Vec3& InBoundsCenter, float InBoundsRadius);
	const mm::Plane& GetCasterClipPlane() const;

private:
	float LightDistance = 30.0f;
	ml::DrCalcLightFrustumClipper FrustumClipper;
	float CasterMaxSize = 5.0f;
	mm::Vec3 CasterBoundsMin = mm::Vec3::Zero;
	mm::Vec3 CasterBoundsMax = mm::Vec3::Zero;
	float CasterViewNear = 0.0f;
	float CasterViewFar = 0.0f;
	uint32 CasterViewDepthBitmap = 0;
	mm::Plane CameraPlane = mm::Plane::Zero;
	mm::Plane CasterClipPlane = mm::Plane::Zero;
	mm::Vec3 Direction = mm::Vec3::Zero;
};

MM_NAMESPACE_END()
