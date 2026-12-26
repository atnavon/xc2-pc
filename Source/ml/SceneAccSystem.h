#pragma once

#include "ml.h"

#include "DrManager.h"

MM_NAMESPACE(ml)

class SceneAccSystem : public mm::NoCopy
{
public:
	SceneAccSystem();
	explicit SceneAccSystem(ml::SceneRenderer* InSceneRenderer, uint8 InViewIndex);
	void SetDebugRender(ml::DrDebugRenderMode InMode);
	void SetDispPartId(uint16 InId, bool bInEnable);
	void SetTonemap(bool bInEnable);
	void SetDayTime(float InTime);
	void SetWeather(uint32 InWeather);
	void SetCloudPreset(uint32 InPreset);
	void SetWeatherFadeDuration(float InDuration);
	void EndWeatherFade();
	void SetGlobalWindPower(const mm::Vec3& InPower);
	void SetAutoResetScene(bool bInEnable);
	void SetViewRenderSkip(uint8 InViewIndex, bool bInEnable);
	void SetOutputView(uint8 InViewIndex);
	void SetLockViewer(bool bInEnable);
	void SetCameraLight(bool bInEnable);
	void SetForceEvictStreaming();
	void SetSkipModelHighResTextures(bool bInEnable);
	void SetSkipSeamHighResTextures(bool bInEnable);
	void SetReduction(float InScaleX, float InScaleY);
	uint32 AddRenderView(const ml::DrRenderViewParams& InParams);
	void RemoveRenderView(uint32 InIndex);
	bool IsRenderViewReady(uint32 InIndex, uint32 InHandle) const;
	grlib::ColorTarget* GetRenderViewColorTarget(uint32 InIndex) const;
	void SetPersistImage(bool bInEnable);
	void StartCapture(const ml::DrCaptureParams& InParams);
	void SetMovieTexture(uint32 InIndex, const ml::DrMovieTextureParams& InParams);
	void ClearMovieTexture(uint32 InIndex);
	void SetGlassBreak(bool bInEnable, bool bInWait);
	void SetGamma(float InGamma);
	void SetUpscaleParams(const ml::DrUpscaleParams& InParams);
	void SetFrameGeneration(bool bInEnable);
	void SetHDRParams(const ml::DrHDRParams& InParams);
	void SetColorFilterOverride(bool bInEnable);
	void SetColorFilterNear(uint32 InNearId);
	void SetColorFilterFar(uint32 InNearId);
	void SetColorFilterDuration(float InDuration);
	void SetTonemapOverride(float InStrength);
	void SetMotionBlurDefault(bool bInEnable);
	void SetMotionBlurOverride(bool bInEnable);
	void SetMotionBlurEnable(bool bInEnable);
	void SetDepthOfFieldOverride(bool bInEnable);
	void SetDepthOfFieldEnable(bool bInEnable);
	void SetDepthOfFieldHighQuality(bool bInEnable);
	void SetDepthOfFieldDistance(float InDistance);
	void SetDepthOfFieldRange(float InRange);
	void SetDepthOfFieldAutoFocus(bool bInEnable);
	void SetDepthOfFieldFocusIndex(uint32 InIndex);
	void SetDepthOfFieldFocusMin(float InMin);
	void SetDepthOfFieldPixelRatio(float InRatio);
	void SetDepthOfFieldAperture(float InAperture);
	void SetDepthOfFieldStrength(float InStrength);
	void SetDepthOfFieldBlend(float InBlend);
	void SetDepthOfFieldScaleLevel(uint32 InLevel);
	void SetSeamPreload(bool bInEnable);
	void SetSeamPreloadPos(const mm::Vec3& InPos);
	void SetRain(bool bInEnable);
	void SetQualityParams(const ml::DrQualityParams& InParams);
	void ResetScene();
	ml::DrMdoStreamObj* CreateStreamObj(const char* InPath);
	bool IsDispPartId(uint16 InId) const;
	float GetDayTime() const;
	uint32 GetWeather() const;
	float GetWeatherFadeDuration() const;
	bool IsCameraLight() const;
	bool IsGlassBreak() const;
	ml::DrUpscaleParams GetUpscaleParams() const;
	bool IsSupportUpscaleMethod(ml::DrUpscaleMethod InMethod) const;
	bool IsFrameGeneration() const;
	bool IsSupportFrameGeneration() const;
	ml::DrHDRParams GetHDRParams() const;
	bool IsSeamActive() const;
	bool IsSeamRead() const;
	bool IsShadowCacheRender() const;
	bool IsStreamingRead() const;

private:
	ml::DrManager* DrawManager = nullptr;
	ml::DrPostParams* PostParams = nullptr;
};

MM_NAMESPACE_END()
