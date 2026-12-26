#pragma once

#include "gf.h"

#include "GfChainAttackCamera.h"

#include "fw/ColiQuery.h"

#include "mm/Singleton.h"

MM_NAMESPACE(gf)

enum GfChainAttackCameraSpeedType : uint8
{
	GfChainAttackCameraSpeedType_Rate,
	GfChainAttackCameraSpeedType_Duration,
};

enum GfChainAttackCameraLookType : uint8
{
	GfChainAttackCameraLookType_Self,
	GfChainAttackCameraLookType_Target,
};

struct GfChainAttackCameraParams
{
	GfChainAttackCameraSpeedType SpeedType;
	GfChainAttackCameraMoveType MoveType;
	GfChainAttackCameraLookType StartLookType;
	GfChainAttackCameraLookType EndLookType;
	float Speed;
	mm::Vec3 StartAt;
	mm::Vec3 StartEye;
	mm::Vec3 EndAt;
	mm::Vec3 EndEye;
};

class GfChainAttackCameraManager : public mm::Singleton<GfChainAttackCameraManager>
{
public:
	static void Setup(GfObjHandle InObjHandle, GfObjHandle InTargetObjHandle);
	static void Change(GfObjHandle InObjHandle);
	static void End();
	static uint32 Lottery(uint32 InType);
	static GfChainAttackCameraParams GetParams(uint32 InId);
	static void UpdateParams(GfChainAttackCameraParams& InOutParams, const fw::Transform& InTransform, const mm::Vec3& InLookPos, const mm::Vec3& InTargetLookPos);
	static void SetParams(const GfChainAttackCameraParams& InParams);

	GfChainAttackCameraManager();
	virtual ~GfChainAttackCameraManager() override;

private:
	GfObjHandle TargetObjHandle;
	uint32 TargetSizeBitmap = 0;
	GfChainAttackCameraParams Params;
	fw::ColiQueryParams CollisionQueryParams;
	mm::Ref<GfChainAttackCamera> Camera;
};

MM_NAMESPACE_END()
