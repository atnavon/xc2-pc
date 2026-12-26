#pragma once

#include "ml.h"

#include "DrMdoAfterImage.h"

MM_NAMESPACE(ml)

class SceneAccModel : public mm::NoCopy
{
public:
	explicit SceneAccModel(ml::SceneObjModel* InSceneObjModel);
	void SetAlpha(float InAlpha);
	void SetWorldMatrix(const mm::Mat44& InWorldMatrix);
	void SetCameraOverlapClipEnable(bool bInEnable);
	void SetCameraOverlapFadeEnable(bool bInEnable);
	void SetGpuClip(bool bInEnable);
	void SetOcclusionQuery(bool bInEnable);
	void SetDoubleBufferAlpha(bool bInEnable);
	void SetForceMidResTextures(bool bInEnable);
	void SetForceHighResTextures(bool bInEnable);
	void CreateAfterImage(const ml::DrMdoAfterImageParams& InParams);
	void RemoveAfterImage();
	bool IsSeam() const;
	float GetAlpha() const;
	const mm::Mat44& GetWorldMatrix() const;
	bool IsCameraOverlapClip() const;
	bool IsCameraOverlapClipEnable() const;
	bool IsCameraOverlapFadeEnable() const;

private:
	ml::DrMdoCtlObj* Model = nullptr;
};

MM_NAMESPACE_END()
