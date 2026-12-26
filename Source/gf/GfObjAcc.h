#pragma once

#include "gf.h"

MM_NAMESPACE(gf)

class GfObjAcc : public mm::NoCopy
{
public:
	explicit GfObjAcc(GfObj* InObj);
	explicit GfObjAcc(GfObjHandle InHandle);
	void SetUserData(GfObjUserDataType InType, void* InUserData);
	void* GetUserData(GfObjUserDataType InType) const;
	bool SetFlag(GfObjFlag InFlag, bool bInValue);
	bool TestFlag(GfObjFlag InFlag, bool bInPrev = false) const;
	void SetAttribute(GfObjAttributeFlag InFlag, bool bInValue);
	bool TestAttribute(GfObjAttributeFlag InFlag) const;
	GfObjLayer GetLayer() const;
	uint8 GetViewIndex() const;
	GfObjHandle GetHandle() const;
	GfObj* GetObj() const;
	GfObjInfo* GetObjInfo() const;
	GfObjSetup* GetObjSetup() const;
	GfObjType GetType() const;
	uint32 GetId() const;
	GfAssetHandle GetAssetHandle() const;
	uint32 GetMultiBindId() const;
	uint32 GetBladeId() const;
	uint32 GetEnemyResourceId() const;
	uint32 GetPartyIndex() const;
	void AddApplyParam();
	bool GetObjPosRot(mm::Vec3& OutPosition, float& OutRotation) const;
	const fw::Transform& GetWorldTransform() const;
	const fw::Transform& GetWorldTransformNoSync() const;
	uint16 GetBoneIndex(const char* InName) const;
	bool GetBoneTransformByIndex(fw::Transform& OutTransform, uint16 InIndex) const;
	bool GetBoneTransformByName(fw::Transform& OutTransform, const char* InName) const;
	bool IsLayerPause() const;
	bool IsValidModel() const;
	bool IsValidTransform() const;
	bool IsMasterObjValid() const;
	bool IsLoadedWaitOk() const;
	void SetModelScale(float InScale);
	void SetModelScaleForMenu(const mm::Vec3& InScale);
	float GetModelScale() const;
	mm::Vec3 GetModelScale3D() const;
	float GetModelRadius() const;
	float GetModelAlpha() const;
	void SetModelSpeed(float InSpeed);
	void SetupExtraParts();
	void ApplyDisp();
	void ApplyAlpha();
	void ApplyClip();
	void ApplyClipGpu();
	void SetGpuClip(bool bInEnable);
	void SetCameraFade(bool bInEnable);
	void SetModelCameraFadeEnable(bool bInEnable);
	void SetModelCameraClipEnable(bool bInEnable);
	bool IsModelCameraClip() const;
	bool IsCameraFadeAllOk() const;
	bool IsDisp(GfObjDispFlag InFlag) const;
	bool IsDispAny() const;
	bool IsDispChanged() const;
	void SetDisp(GfObjDispFlag InFlag, bool bInEnable);
	void SetAlpha(GfObjAlphaType InType, float InAlpha);
	void SetAlphaNormal(float InAlpha);
	void SetAlphaFade(float InAlpha);
	void SetAlphaCamera(float InAlpha);
	void SetAlphaEvent(float InAlpha);
	void SetAlphaLife(float InAlpha);
	void SetAlphaEventGroup(float InAlpha);
	float GetAlpha() const;
	float GetAlpha(GfObjAlphaType InType) const;
	float GetAlphaNormal() const;
	float GetAlphaFade() const;
	float GetAlphaCamera() const;
	float GetAlphaEvent() const;
	float GetAlphaLife() const;
	void SetPartAlpha(uint32 InIndex, float InAlpha);
	bool IsAlphaChanged() const;
	void SetCollisionChar(bool bInEnable);
	void SetCollisionGround(bool bInEnable);
	float GetVolumeFadeRatio(uint32 InMeshIndex = 0) const;
	void SetVolumeFadeRatio(uint32 InMeshIndex, float InFadeRatio);
	void SetVolumeFadeParams(uint32 InMeshIndex, const ml::DrMdoVolumeFadeParams& InParams);
	uint32 GetPartCount() const;
	uint32 GetPartIndex(const char* InName);
	const char* GetPartName(uint32 InIndex) const;
	uint32 GetEtcParamIndex(const char* InName) const;
	void ResetEtcParam(uint32 InIndex, float InValue);
	GfObjHandle GetTarget() const;
	float GetTargetSearchOffset() const;
	bool IsRebuild() const;
	bool IsDestroy() const;
	bool IsPartyObj() const;
	bool IsBattle() const;
	bool IsEnemyBlade() const;
	bool HasParent() const;
	bool IsMultiBindWaiting() const;

	MM_FORCEINLINE explicit operator bool() const
	{
		return Obj;
	}

private:
	GfObjInfo* ObjInfo = nullptr;
	GfObj* Obj = nullptr;
};

MM_NAMESPACE_END()
