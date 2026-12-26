#pragma once

#include "ml.h"

#include "AttrTransform.h"
#include "SceneObj.h"
#include "ThreadValue.h"

MM_NAMESPACE(ml)

struct SceneObjCameraRenderInfo
{
	ml::AttrTransform Transform;
	mm::Mat44 ProjMatrix;
	mm::Mat44 DeviceMatrix;
	float Fov;
	float TanHalfFovRcp;
	float AspectRatio;
	float Left;
	float Right;
	float Bottom;
	float Top;
	float Near;
	float Far;
	uint32 ScreenWidth;
	uint32 ScreenHeight;
	float TargetDistance;
	mm::Vec3 TargetPosition;
};

class SceneObjCamera : public ml::SceneObj
{
public:
	static ml::SceneObjCamera* Create(ml::Scene* InScene, uint8 InViewIndex);

	explicit SceneObjCamera(ml::Scene* InScene, uint8 InViewIndex);
	virtual void Update() override;
	uint8 GetViewIndex();
	void SetDefaults();
	void SetFov(float InFov);
	void SetNearFar(float InNear, float InFar);
	void SetLookAt(const mm::Vec3& InEye, const mm::Vec3& InAt, float InRoll);
	void SetViewMatrix(const mm::Mat44& InViewMatrix);
	void SetPosition(const mm::Vec3& InPosition);
	void SetRotation(const mm::Vec3& InRotation);
	void SetDistance(float InDistance);
	void SetScreenSize(uint32 InWidth, uint32 InHeight);
	void UpdateFovNearFar();
	void UpdateViewMatrix(bool bInSkipUpdateTarget);
	const ml::SceneObjCameraRenderInfo& GetRenderInfo(bool bInNext = false) const;
	bool Project(mm::Vec2& OutScreenPos, const mm::Vec3& InWorldPos, bool bInNext = false) const;
	void Unproject(mm::Vec3& OutWorldPos, mm::Vec3& OutWorldVec, const mm::Vec2& InScreenPos, bool bInNext = false) const;
	mm::Vec3 ViewToDevice(const mm::Vec3& InView, bool bInNext = false) const;
	mm::Vec3 DeviceToView(const mm::Vec3& InDevice, bool bInNext = false) const;

private:
	uint8 ViewIndex;
	ml::ThreadValue<ml::SceneObjCameraRenderInfo> RenderInfos;
};

MM_NAMESPACE_END()
