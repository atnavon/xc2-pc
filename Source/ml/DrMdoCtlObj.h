#pragma once

#include "ml.h"

#include "DrMdoCtlRender.h"

MM_NAMESPACE(ml)

class DrMdoCtlObj : public ml::DrMdoCtlRender
{
public:
	explicit DrMdoCtlObj(uint8 InViewIndex);
	virtual ~DrMdoCtlObj() override;
	void SetWorldMatrix(const mm::Mat44& InMatrix);
	void SetAlpha(float InAlpha);
	void SetSpeed(float InSpeed);
	void SetVolumeClip(bool bInEnable);
	void SetCameraOverlapClipEnable(bool bInEnable);
	void SetCameraOverlapFadeEnable(bool bInEnable);
	void SetGpuClip(bool bInEnable);
	void SetOcclusionQuery(bool bInEnable);
	void SetDoubleBufferAlpha(bool bInEnable);
	void SetForceMidResTextures(bool bInEnable);
	void SetForceHighResTextures(bool bInEnable);
	void SetUserParamColor(uint32 InIndex, const mm::Col3& InColor);
	void SetUserParamValue(uint32 InIndex, float InValue);
	float GetAlpha() const;
	const mm::Mat44& GetWorldMatrix() const;
	const mm::Vec3& GetBoundsMin() const;
	const mm::Vec3& GetBoundsMax() const;
	float GetBoundsRadius() const;
	bool IsCameraOverlapClip() const;
	bool IsCameraOverlapClipEnable() const;
	bool IsCameraOverlapFadeEnable() const;
	bool IsRenderList() const;
	bool IsReady() const;
	bool IsGpuRender() const;

private:
	MM_INTRUSIVE_LIST_OBJ_CHILD(ml::DrMdoCtlObj);
};

MM_NAMESPACE_END()
