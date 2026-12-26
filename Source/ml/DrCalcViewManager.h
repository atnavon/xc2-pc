#pragma once

#include "ml.h"

#include "DrCalcFrustumLineClipper.h"
#include "DrCalcViewFrustumClipper.h"

#include "grlib/Buffer2.h"

MM_NAMESPACE(ml)

class DrCalcViewManager : public mm::NoCopy
{
public:
	explicit DrCalcViewManager(ml::DrManager* InDrawManager, uint8 InViewIndex);
	void BeginUpdateView();
	void EndUpdateView();
	void EndRenderView();
	void ShadowBegin(const mm::Mat44& InLightViewMatrix);
	void ShadowEnd();
	void SetIsCloudPlane(bool bInEnable);
	void SetIsCloudHole(bool bInEnable);
	void SetCloudPlaneHeight(float InHeight);
	const ml::DrCalcViewFrustumClipper& GetFrustumClipper() const;
	const ml::DrCalcFrustumLineClipper& GetFrustumLineClipper() const;
	float GetNear() const;
	float GetFar() const;
	float GetFov() const;
	float GetAspect() const;
	mm::Vec2 GetPixelJitter() const;
	mm::Vec2 GetHalfPixelJitter() const;
	mm::Vec2 GetPrevHalfPixelJitter() const;
	const mm::Vec3& GetCameraPos() const;
	const mm::Vec3& GetCameraDir() const;
	const mm::Vec3& GetViewUp() const;
	const mm::Vec3& GetDepthChange() const;
	const mm::Mat44& GetViewMatrix() const;
	const mm::Mat44& GetPrevViewMatrix() const;
	const mm::Mat44& GetInvViewMatrix() const;
	const mm::Mat44& GetPrevInvViewMatrix() const;
	const mm::Mat44& GetProjMatrix(bool bNoJitter = false) const;
	const mm::Mat44& GetInvProjMatrix(bool bNoJitter = false) const;
	const mm::Mat44& GetViewProjMatrix(bool bNoJitter = false) const;
	const mm::Mat44& GetViewToPrevProjMatrix(bool bNoJitter = false) const;
	const mm::Mat44& GetViewRotationMatrix() const;
	const mm::Mat44& GetTSSAODitherMatrix() const;
	mm::Vec2 GetTemporalJitterOffset(uint32 InIndex) const;
	grlib::Buffer2* GetStaticUniformBlock();
	grlib::Buffer2* GetFogUniformBlock();
	grlib::Buffer2* GetToonUniformBlock();
	grlib::Buffer2* GetToon2UniformBlock();
	grlib::Buffer2* GetLightUniformBlock();
	grlib::Buffer2* GetMpfUniformBlock();
	grlib::Buffer2* GetDitherUniformBlock();
	grlib::Buffer2* GetInvDitherUniformBlock();
	bool IsSceneReset() const;
	bool IsSceneAutoReset() const;
	bool IsCameraPosResetSmall() const;
	bool IsCameraPosResetLarge() const;
	bool IsMpfAlphaReset() const;
	bool IsCloudPlane() const;
	bool IsCloudHole() const;
	float GetCloudPlaneHeight() const;
	float GetMotionBlurStrength() const;

private:
	ml::DrManager* DrawManager = nullptr;
	uint8 ViewIndex;
	mm::Vec3 CameraPos = mm::Vec3::Zero;
	mm::Vec3 PrevCameraPos = mm::Vec3(100000.0f, 10000.0f, 10000.0f);
	mm::Vec3 CameraDir = mm::Vec3::Zero;
	mm::Vec3 PrevCameraDir = mm::Vec3::UnitZ;
	mm::Vec3 ViewUp = mm::Vec3::UnitY;
	float CameraPosChange = 0.0f;
	float CameraPosSpeed = 0.0f;
	float PrevCameraPosChange = 0.0f;
	float SmoothCameraPosSpeed = 0.0f;
	float CameraDirSimilarity = 0.0f;
	mm::Mat44 ViewMatrix = mm::Mat44::Identity;
	mm::Mat44 PrevViewMatrix = mm::Mat44::Identity;
	mm::Mat44 InvViewMatrix = mm::Mat44::Identity;
	mm::Mat44 PrevInvViewMatrix = mm::Mat44::Identity;
	mm::Mat44 ProjMatrix = mm::Mat44::Identity;
	mm::Mat44 ProjMatrixNoJitter = mm::Mat44::Identity;
	mm::Mat44 InvProjMatrix = mm::Mat44::Identity;
	mm::Mat44 InvProjMatrixNoJitter = mm::Mat44::Identity;
	mm::Mat44 ViewProjMatrix = mm::Mat44::Identity;
	mm::Mat44 ViewProjMatrixNoJitter = mm::Mat44::Identity;
	mm::Mat44 PrevViewCurrentProjMatrix = mm::Mat44::Identity;
	mm::Mat44 ViewToPrevProjMatrix = mm::Mat44::Identity;
	mm::Mat44 ViewToPrevProjMatrixNoJitter = mm::Mat44::Identity;
	mm::Mat44 ViewRotationMatrix = mm::Mat44::Identity;
	mm::Mat44 BillboardMatrix = mm::Mat44::Identity;
	mm::Mat44 PrevBillboardMatrix = mm::Mat44::Identity;
	mm::Mat44 BillboardUpMatrix = mm::Mat44::Identity;
	mm::Mat44 BillboardMatrixCopy = mm::Mat44::Identity;
	float Fov;
	float Near;
	float Far;
	float AspectRatio;
	mm::Vec3 DepthChange;
	mm::Vec2 PixelJitter = mm::Vec2::Zero;
	mm::Vec2 PrevPixelJitter = mm::Vec2::Zero;
	mm::Vec2 HalfPixelJitter = mm::Vec2::Zero;
	mm::Vec2 PrevHalfPixelJitter = mm::Vec2::Zero;
	mm::Vec4 DitherJitter = mm::Vec4::Zero;
	mm::Vec2 JitterOffsets[72];
	uint32 JitterOffsetIndex = 0;
	grlib::Buffer2 StaticUniformBlock;
	grlib::Buffer2 FogUniformBlock;
	grlib::Buffer2 ToonUniformBlock;
	grlib::Buffer2 Toon2UniformBlock;
	grlib::Buffer2 LightUniformBlock;
	grlib::Buffer2 MpfUniformBlock;
	grlib::Buffer2 DitherUniformBlock;
	grlib::Buffer2 InvDitherUniformBlock;
	float DitherParam1 = 0.0f;
	float DitherParam2 = 0.0f;
	float DitherMatrix[64];
	float InvDitherMatrix[64];
	mm::Mat44 TSSAODitherMatrix;
	float MotionBlurStrength = 0.0f;
	bool bFirstRender = true;
	bool bSceneReset = true;
	bool bSceneAutoReset = false;
	bool bCameraPosResetSmall = true;
	bool bCameraPosResetLarge = true;
	bool bLockCameraPos = false;
	bool bCloudPlane = false;
	bool bCloudHole = false;
	float CloudPlaneHeight = 0.0f;
	float MpfAlphaResetRemaining = 0.0f;
	ml::DrCalcViewFrustumClipper FrustumClipper;
	ml::DrCalcFrustumLineClipper FrustumLineClipper;
	mm::Vec3 LockCameraPos;
};

MM_NAMESPACE_END()
