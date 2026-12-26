#pragma once

#include "gf.h"

#include "GfPlayerCameraPad.h"

#include "fw/Camera.h"
#include "fw/ColiQuery.h"

#include "mm/InlineVector.h"

MM_NAMESPACE(gf)

enum GfPlayerCameraSide : uint8
{
	GfPlayerCameraSide_Left,
	GfPlayerCameraSide_Center,
	GfPlayerCameraSide_Right,
	GfPlayerCameraSide_COUNT,
};

enum GfPlayerCameraControlType : uint8
{
	GfPlayerCameraControlType_Field,
	GfPlayerCameraControlType_Battle,
};

enum GfPlayerCameraFlags : uint32
{
	GfPlayerCameraFlag_None = 0x0,
	GfPlayerCameraFlag_SlopeRevise = 0x10,
	GfPlayerCameraFlag_HorizontalReverse = 0x20,
	GfPlayerCameraFlag_VerticalReverse = 0x40,
	GfPlayerCameraFlag_SemiManual = 0x80,
	GfPlayerCameraFlag_ShipCurve = 0x100,
	GfPlayerCameraFlag_ShipRandom = 0x200,
};

struct GfPlayerCameraParams
{
	float FieldOfView;
	float CollisionSize;
	float DistanceMin;
	float DistanceMax;
	float DistanceDefault;
	float CameraHeight;
	float LookHeight;
	float HeightMin;
	float HeightMax;
	float PitchLimitUpper;
	float PitchLimitLower;
	float DampReviseHorz;
	float DampReviseVert;
	float ZoomSpeed;
	float YawSpeed;
	float PitchSpeed;
	float HeightSpeed;
	float RotateRevise;
	float RotateReviseManual;
	float RotateReviseReset;
	float RotateReviseSlope;
	float DistanceRevise;
	float TargetRangeWidth;
	float TargetRangeHeight;
	float TargetRangeOffsetY;
	GfPlayerCameraFlags Flags;
	uint32 Type;
	float ShipRollMin;
	float ShipRollMax;
	float ShipRollMove;
	float ShipPitchMin;
	float ShipPitchMax;
	float ShipPitchMove;
	int32 LookBone;
	float SideDistanceMin;
	float SideDistanceMax;
	float SideDistance[GfPlayerCameraSide_COUNT];
};

struct GfPlayerCameraLevelParam
{
	float ZoomSpeed = 0.0f;
	float YawRotationSpeed = 0.0f;
	float PitchRotationSpeed = 0.0f;
	float RotateReviseReset = 0.0f;
	float RotateReviseAuto = 0.0f;
};

class GfPlayerCamera : public fw::Camera
{
public:
	MM_RTTI_CHILD(GfPlayerCamera, fw::Camera);

	static GfPlayerCamera* Create();
	static void SetOnceOff();

	explicit GfPlayerCamera(const GfPlayerCameraParams* InParams);
	virtual ~GfPlayerCamera() override;
	virtual void OnActivate() override;
	virtual void Update(const fw::UpdateInfo& InUpdateInfo) override;
	virtual void UpdateViewMatrix() override;
	void UpdateTracking(const fw::UpdateInfo& InUpdateInfo, bool bInWall, bool bInBigJump);
	void UpdateCollision(mm::Vec3& InOutEye, mm::Vec3& InOutAt);
	void UpdateCollisionSide(mm::Vec3& InOutEye, mm::Vec3& InOutAt);
	void UpdateCollisionUp(const mm::Vec3& InFromAt, mm::Vec3& InOutEye, mm::Vec3& InOutAt);
	void UpdatePadControl(const fw::UpdateInfo& InUpdateInfo, const fw::Transform& InTransform);
	void UpdateTarget(const fw::Transform& InTransform, bool bInForce);
	void UpdateSlope();
	void Reset();
	void ResetLoad();
	void ResetClimb();
	void ResetClimb(float InDuration);
	void ResetBattleWarp();
	void SetTarget(GfObjHandle InObjHandle);
	bool GetHitPosition(const fw::ColiQueryParams& InQueryParams, const mm::Vec3& InQueryStart, const mm::Vec3& InQueryEnd, mm::Vec3& OutHitPosition);
	float GetYaw(const mm::Vec3& InDirection, const mm::Vec3& InForward = mm::Vec3::UnitZ) const;
	float GetPitch(const mm::Vec3& InDirection, const mm::Vec3& InForward = mm::Vec3::UnitZ) const;
	float ClampPitch(float InPitch) const;
	float GetRotateRevise() const;
	float GetYaw() const;
	float GetPitch() const;
	float GetDistance() const;
	float GetHeight() const;
	uint8 GetSide() const;
	bool IsManual() const;
	bool IsTargetLock() const;
	bool IsResetClimb() const;
	const GfPlayerCameraParams* GetParams() const;

private:
	static inline bool bActivateReset = false;

	const GfPlayerCameraParams* Params = nullptr;
	float CurYaw = 0.0f;
	float GoalYaw = 0.0f;
	float CurPitch = 0.0f;
	float GoalPitch = 0.0f;
	float PitchOffset = 0.0f;
	float GoalRoll = 0.0f;
	float CurDistance = 0.0f;
	float GoalDistance = 0.0f;
	float CurHeight = 0.0f;
	float GoalHeight = 0.0f;
	float CurSideDistance = 0.0f;
	float GoalSideDistance = 0.0f;
	float RotateReviseTargeting = 0.0f;
	float TrackingHeight = 0.0f;
	float ResetClimbTime = 0.0f;
	float SemiManualTime = 0.0f;
	float IgnoreInputTime = 0.0f;
	float AspectRatio = 1.0f;
	float CollisionSideDistance = 0.0f;
	float CollisionUpDistance = 0.0f;
	GfPlayerCameraSide Side = GfPlayerCameraSide_Center;
	GfPlayerCameraControlType ControlType = GfPlayerCameraControlType_Field;
	bool bManual = false;
	bool bResetting = false;
	bool bTargeting = false;
	bool bSlope = false;
	bool bResetClimb = false;
	bool bAir = false;
	bool bSemiManual = false;
	bool bTrackingMode = false;
	bool bTrackingBlend = false;
	mm::Vec3 CurAt = mm::Vec3::Zero;
	mm::Vec3 GoalAt = mm::Vec3::Zero;
	mm::Vec3 LevelEye = mm::Vec3::Zero;
	mm::Vec3 CollisionSide[2][2];
	mm::Vec3 CollisionForward[4][2];
	fw::ColiQueryParams HorzCollisionQueryParams;
	fw::ColiQueryParams VertCollisionQueryParams;
	fw::ColiQueryResult CollisionQueryResult;
	GfObjHandle TargetObjHandle;
	GfPlayerCameraPad Pad;
	uint8 ZoomSpeedMaxLevel = 0;
	uint8 RotationSpeedMaxLevel = 0;
	uint8 ReviseResetMaxLevel = 0;
	uint8 ReviseAutoMaxLevel = 0;
	mm::InlineVector<GfPlayerCameraLevelParam, 10> LevelParams;
};

MM_NAMESPACE_END()
