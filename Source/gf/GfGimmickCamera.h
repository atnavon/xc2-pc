#pragma once

#include "gf.h"

#include "fw/Camera.h"
#include "fw/ColiQuery.h"

#include "mm/InlineVector.h"

MM_NAMESPACE(gf)

enum GfGimmickCameraCoordType : uint32
{
	GfGimmickCameraCoordType_World,
	GfGimmickCameraCoordType_Obj,
	GfGimmickCameraCoordType_Local,
};

enum GfGimmickCameraBlendType : uint8
{
	GfGimmickCameraBlendType_None,
	GfGimmickCameraBlendType_Blend,
};

enum GfGimmickCameraSpeedType : uint8
{
	GfGimmickCameraSpeedType_Linear,
	GfGimmickCameraSpeedType_SlowOut,
	GfGimmickCameraSpeedType_FastOut,
	GfGimmickCameraSpeedType_FastInFastOut,
	GfGimmickCameraSpeedType_SlowInSlowOut,
	GfGimmickCameraSpeedType_LinearNormalized,
};

struct GfGimmickCameraKeyFrame
{
	mm::Vec3 Position;
	mm::Vec3 Rotation;
	float Fov;
	float Time;
	GfGimmickCameraBlendType BlendType;
	GfGimmickCameraSpeedType SpeedType;
	bool bAxisRotate;
};

class GfGimmickCamera : public fw::Camera
{
public:
	MM_RTTI_CHILD(GfGimmickCamera, fw::Camera);

	static GfGimmickCamera* Create(const char* InName);
	static GfGimmickCamera* Create(const char* InName, GfObjHandle InObjHandle);
	static GfGimmickCamera* Create(const char* InName, const mm::Vec3& InPosition, float InRotation);

	GfGimmickCamera();
	virtual ~GfGimmickCamera() override;
	virtual void Update(const fw::UpdateInfo& InUpdateInfo) override;
	void UpdatePlay(const fw::UpdateInfo& InUpdateInfo);
	void UpdateCoordType();
	void UpdateLookAt();
	void SetReadFile(const char* InName);
	void ClearKeyFrames();
	void AddKeyFrame(const GfGimmickCameraKeyFrame& InKeyFrame);
	void Play();
	void SetNearClip(float InNear);
	void SetFarClip(float InFar);
	void SetPause(bool bInEnable);
	void SetAutoPlay(bool bInEnable);
	void SetCollision(bool bInEnable);
	bool IsLoaded() const;
	bool IsPlayStart() const;
	bool IsPlayEnd() const;

private:
	GfGimmickCameraCoordType CoordType = GfGimmickCameraCoordType_World;
	bool bPlay = false;
	bool bPlayStart = false;
	bool bAutoPlay = true;
	bool bPause = false;
	bool bCollision = false;
	bool bLayerSpeed = true;
	float CurFov = 45.0f;
	float KeyFrameTime = 0.0f;
	float Speed = 0.0f;
	float PrevDeltaFrame = 1.0f;
	uint32 KeyFrameIndex = 0;
	mm::Vec3 CurPosition = mm::Vec3::Zero;
	mm::Vec3 CurRotation = mm::Vec3::Zero;
	mm::Vec3 RefPosition = mm::Vec3::Zero;
	float RefRotation = 0.0f;
	GfObjHandle RefObjHandle;
	const gf::bin::GfGimmickCamera* BinCamera = nullptr;
	mm::InlineVector<GfGimmickCameraKeyFrame, 1024> KeyFrames;
	fw::ColiQueryParams CollisionQueryParams;
};

MM_NAMESPACE_END()
