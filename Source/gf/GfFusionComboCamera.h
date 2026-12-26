#pragma once

#include "gf.h"

#include "fw/Camera.h"
#include "fw/ColiQuery.h"

#include "mm/InlineVector.h"

MM_NAMESPACE(gf)

enum GfFusionComboCameraFlags : uint32
{
	GfFusionComboCameraFlag_None = 0x0,
	GfFusionComboCameraFlag_CollisionEnable = 0x1,
	GfFusionComboCameraFlag_SpeedEnable = 0x2,
};

struct GfFusionComboCameraParams
{
	float ZoomFrame;
	float ZoomStartDistance;
	float ZoomEndDistance;
	float ZoomBaseWidth;
	float ZoomAddWidth;
	float ZoomBaseHeight;
	float ZoomAddHeight;
	uint32 ZoomMode;
	float AroundFrame;
	float AroundStartDistance;
	float AroundEndDistance;
	float AroundRotate;
	float AroundAddYaw;
	float AroundAddPitch;
	uint32 AroundMode;
	GfFusionComboCameraFlags Flags;
};

enum GfFusionComboCameraMode : uint8
{
	GfFusionComboCameraMode_Zoom,
	GfFusionComboCameraMode_Around,
};

class GfFusionComboCamera : public fw::Camera
{
public:
	MM_RTTI_CHILD(GfFusionComboCamera, fw::Camera);

	static GfFusionComboCamera* Create(GfObjHandle InTargetObjHandle);
	static GfFusionComboCamera* Create(GfObjHandle InObjHandle, GfObjHandle InTargetObjHandle);

	explicit GfFusionComboCamera(GfObjHandle InObjHandle, GfObjHandle InTargetObjHandle, GfFusionComboCameraMode InMode, const GfFusionComboCameraParams* InParams);
	virtual ~GfFusionComboCamera() override;
	virtual void Update(const fw::UpdateInfo& InUpdateInfo) override;
	float GetYaw(const mm::Vec3& InDirection);
	bool IsPlayEnd() const;

private:
	const GfFusionComboCameraParams* Params = nullptr;
	mm::Vec3 EyeStart = mm::Vec3::Zero;
	mm::Vec3 EyeEnd = mm::Vec3::Zero;
	mm::Vec3 AroundAxis = mm::Vec3::Zero;
	mm::Vec3 CurEye = mm::Vec3::Zero;
	mm::Vec3 CurAt = mm::Vec3::Zero;
	float DurationFrame = 0.0f;
	float ElapsedFrame = 0.0f;
	float AroundAngle = 0.0f;
	GfFusionComboCameraMode Mode = GfFusionComboCameraMode_Zoom;
	bool bCollision = false;
	bool bSpeed = false;
	fw::ColiQueryParams CollisionQueryParams;
};

MM_NAMESPACE_END()
