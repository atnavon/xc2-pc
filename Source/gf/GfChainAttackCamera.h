#pragma once

#include "gf.h"

#include "fw/Camera.h"
#include "fw/ColiQuery.h"

MM_NAMESPACE(gf)

enum GfChainAttackCameraMoveType : uint8
{
	GfChainAttackCameraMoveType_Linear,
	GfChainAttackCameraMoveType_SlowInSlowOut,
	GfChainAttackCameraMoveType_FastOut,
	GfChainAttackCameraMoveType_SlowOut,
};

class GfChainAttackCamera : public fw::Camera
{
public:
	MM_RTTI_CHILD(GfChainAttackCamera, fw::Camera);

	static GfChainAttackCamera* Create();

	GfChainAttackCamera();
	virtual ~GfChainAttackCamera() override;
	virtual void Update(const fw::UpdateInfo& InUpdateInfo) override;
	void SetPlayTimeRate(float InRate);
	void SetPlayTimeDuration(float InDuration);
	void SetMoveType(GfChainAttackCameraMoveType InType);
	void SetPoint(const mm::Vec3& InStartEye, const mm::Vec3& InStartAt, const mm::Vec3& InEndEye, const mm::Vec3& InEndAt);

private:
	GfChainAttackCameraMoveType MoveType = GfChainAttackCameraMoveType_Linear;
	float PlayTimeRate = 0.0f;
	float PlayTimeDuration = 0.0f;
	float PlayTimeElapsed = 0.0f;
	mm::Vec3 StartEye = mm::Vec3::Zero;
	mm::Vec3 StartAt = mm::Vec3::Zero;
	mm::Vec3 EndEye = mm::Vec3::Zero;
	mm::Vec3 EndAt = mm::Vec3::Zero;
	mm::Vec3 CurEye = mm::Vec3::Zero;
	mm::Vec3 CurAt = mm::Vec3::Zero;
	fw::ColiQueryParams CollisionQueryParams;
};

MM_NAMESPACE_END()
