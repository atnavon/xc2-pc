#include "SceneAccSystem.h"

#include "DrIniManager.h"
#include "DrManager.h"
#include "DrMdoManager.h"
#include "DrPixelManager.h"
#include "DrPixelPostManager.h"
#include "DrPixelPostObjSuperResolution.h"
#include "DrPostParams.h"
#include "DrStreamingManager.h"
#include "SceneRenderer.h"

ml::SceneAccSystem::SceneAccSystem()
{
	DrawManager = ml::DrManager::GetPtr();
	PostParams = &DrawManager->GetPostParams(0);
}

ml::SceneAccSystem::SceneAccSystem(ml::SceneRenderer* InSceneRenderer, uint8 InViewIndex)
{
	DrawManager = InSceneRenderer->GetDrawManager();
	PostParams = &DrawManager->GetPostParams(InViewIndex);
}

void ml::SceneAccSystem::SetDebugRender(ml::DrDebugRenderMode InMode)
{
	DrawManager->SetDebugRenderMode(InMode);
}

void ml::SceneAccSystem::SetDispPartId(uint16 InId, bool bInEnable)
{
	DrawManager->SetHidePartId(InId, not bInEnable);
}

void ml::SceneAccSystem::SetTonemap(bool bInEnable)
{
	PostParams->bTonemap = bInEnable;
}

void ml::SceneAccSystem::SetDayTime(float InTime)
{
	DrawManager->SetDayTime(InTime);
}

void ml::SceneAccSystem::SetWeather(uint32 InWeather)
{
	PostParams->Weather = InWeather;
}

void ml::SceneAccSystem::SetCloudPreset(uint32 InPreset)
{
	PostParams->CloudPreset = InPreset;
}

void ml::SceneAccSystem::SetWeatherFadeDuration(float InDuration)
{
	PostParams->PendingWeatherFadeDuration_Dbl[ml::DrDblNext] = InDuration;
}

void ml::SceneAccSystem::EndWeatherFade()
{
	PostParams->bPendingEndWeatherFade_Dbl[ml::DrDblNext] = true;
}

void ml::SceneAccSystem::SetGlobalWindPower(const mm::Vec3& InPower)
{
	DrawManager->SetGlobalWind(InPower);
}

void ml::SceneAccSystem::SetAutoResetScene(bool bInEnable)
{
	DrawManager->SetAutoResetScene(bInEnable);
}

void ml::SceneAccSystem::SetViewRenderSkip(uint8 InViewIndex, bool bInEnable)
{
	DrawManager->SetViewRenderSkip(InViewIndex, bInEnable);
}

void ml::SceneAccSystem::SetOutputView(uint8 InViewIndex)
{
	DrawManager->SetOutputView(InViewIndex);
}

void ml::SceneAccSystem::SetLockViewer(bool bInEnable)
{
	DrawManager->SetLockViewer(bInEnable);
}

void ml::SceneAccSystem::SetCameraLight(bool bInEnable)
{
	DrawManager->SetCameraLight(bInEnable);
}

void ml::SceneAccSystem::SetForceEvictStreaming()
{
	DrawManager->GetStreamingManager().SetForceEvict();
}

void ml::SceneAccSystem::SetSkipModelHighResTextures(bool bInEnable)
{
	DrawManager->SetSkipModelHighResTextures(bInEnable);
}

void ml::SceneAccSystem::SetSkipSeamHighResTextures(bool bInEnable)
{
	DrawManager->SetSkipSeamHighResTextures(bInEnable);
}

void ml::SceneAccSystem::SetReduction(float InScaleX, float InScaleY)
{
	PostParams->RenderScale = mm::Vec2(InScaleX, InScaleY);
}

uint32 ml::SceneAccSystem::AddRenderView(const ml::DrRenderViewParams& InParams)
{
	return DrawManager->AddRenderView(InParams);
}

void ml::SceneAccSystem::RemoveRenderView(uint32 InIndex)
{
	DrawManager->RemoveRenderView(InIndex);
}

bool ml::SceneAccSystem::IsRenderViewReady(uint32 InIndex, uint32 InHandle) const
{
	return DrawManager->IsRenderViewReady(InIndex, InHandle);
}

grlib::ColorTarget* ml::SceneAccSystem::GetRenderViewColorTarget(uint32 InIndex) const
{
	return DrawManager->GetRenderViewColorTarget(InIndex);
}

void ml::SceneAccSystem::SetPersistImage(bool bInEnable)
{
	DrawManager->SetPersistImage(bInEnable);
}

void ml::SceneAccSystem::StartCapture(const ml::DrCaptureParams& InParams)
{
	DrawManager->StartCapture(InParams);
}

void ml::SceneAccSystem::SetMovieTexture(uint32 InIndex, const ml::DrMovieTextureParams& InParams)
{
	DrawManager->SetMovieTexture(InIndex, InParams);
}

void ml::SceneAccSystem::ClearMovieTexture(uint32 InIndex)
{
	DrawManager->ClearMovieTexture(InIndex);
}

void ml::SceneAccSystem::SetGlassBreak(bool bInEnable, bool bInWait)
{
	PostParams->bGlassBreak = bInEnable;

	if (bInEnable)
	{
		PostParams->GlassBreakLightIntensity = 1.0f;
		PostParams->GlassBreakLightRange = 1.0f;
		PostParams->GlassBreakLightFalloff = 0.0f;
		PostParams->GlassBreakLightDir = mm::Vec3(0.0f, 10.0f, 1.0f);
		PostParams->GlassBreakOffset = mm::Vec2::Zero;
		PostParams->GlassBreakHorSpeed = 2.0f;
		PostParams->GlassBreakVertSpeed = 3.0f;
		PostParams->GlassBreakMovementSpeed = 8.0f;
		PostParams->GlassBreakRotationSpeed = 6.0f;
		PostParams->GlassBreakCrackDuration = 1.0f;
		PostParams->GlassBreakCrackSpeed = 0.05f;

		if (bInWait)
		{
			PostParams->GlassBreakWaitDuration = 30.0f;
		}
		else
		{
			PostParams->GlassBreakWaitDuration = 0.0f;
		}
	}
}

void ml::SceneAccSystem::SetGamma(float InGamma)
{
	DrawManager->SetGamma(InGamma);
}

void ml::SceneAccSystem::SetUpscaleParams(const ml::DrUpscaleParams& InParams)
{
	DrawManager->SetUpscaleParams(InParams);
}

void ml::SceneAccSystem::SetFrameGeneration(bool bInEnable)
{
	PostParams->bFrameGeneration = bInEnable;

	DrawManager->GetIniManager().GetDefaultPostParams().bFrameGeneration = bInEnable;
}

void ml::SceneAccSystem::SetHDRParams(const ml::DrHDRParams& InParams)
{
	DrawManager->SetHDRParams(InParams);
}

void ml::SceneAccSystem::SetColorFilterOverride(bool bInEnable)
{
	PostParams->Override_Dbl[ml::DrDblNext].bOverrideColorFilter = bInEnable;
}

void ml::SceneAccSystem::SetColorFilterNear(uint32 InNearId)
{
	PostParams->Override_Dbl[ml::DrDblNext].ColorFilterIdNear = InNearId;
}

void ml::SceneAccSystem::SetColorFilterFar(uint32 InNearId)
{
	PostParams->Override_Dbl[ml::DrDblNext].ColorFilterIdFar = InNearId;
}

void ml::SceneAccSystem::SetColorFilterDuration(float InDuration)
{
	PostParams->Override_Dbl[ml::DrDblNext].ColorFilterFadeDuration = InDuration;
}

void ml::SceneAccSystem::SetTonemapOverride(float InStrength)
{
	PostParams->Override_Dbl[ml::DrDblNext].bOverrideTonemapStrength = true;
	PostParams->Override_Dbl[ml::DrDblNext].TonemapStrength = InStrength;
}

void ml::SceneAccSystem::SetMotionBlurDefault(bool bInEnable)
{
	DrawManager->GetIniManager().GetDefaultPostParams().bMotionBlur = bInEnable;
}

void ml::SceneAccSystem::SetMotionBlurOverride(bool bInEnable)
{
	PostParams->Override_Dbl[ml::DrDblNext].bOverrideMotionBlur = bInEnable;
}

void ml::SceneAccSystem::SetMotionBlurEnable(bool bInEnable)
{
	PostParams->Override_Dbl[ml::DrDblNext].bMotionBlur = bInEnable;
}

void ml::SceneAccSystem::SetDepthOfFieldOverride(bool bInEnable)
{
	PostParams->Override_Dbl[ml::DrDblNext].bOverrideDepthOfField = bInEnable;
}

void ml::SceneAccSystem::SetDepthOfFieldEnable(bool bInEnable)
{
	PostParams->Override_Dbl[ml::DrDblNext].bDepthOfField = bInEnable;
}

void ml::SceneAccSystem::SetDepthOfFieldHighQuality(bool bInEnable)
{
	PostParams->Override_Dbl[ml::DrDblNext].bDepthOfFieldHighQuality = bInEnable;
}

void ml::SceneAccSystem::SetDepthOfFieldDistance(float InDistance)
{
	PostParams->Override_Dbl[ml::DrDblNext].DepthOfFieldDistance = InDistance;
}

void ml::SceneAccSystem::SetDepthOfFieldRange(float InRange)
{
	PostParams->Override_Dbl[ml::DrDblNext].DepthOfFieldRange = InRange;
}

void ml::SceneAccSystem::SetDepthOfFieldAutoFocus(bool bInEnable)
{
	PostParams->Override_Dbl[ml::DrDblNext].bDepthOfFieldAutoFocus = bInEnable;
}

void ml::SceneAccSystem::SetDepthOfFieldFocusIndex(uint32 InIndex)
{
	if (InIndex > 11)
	{
		InIndex = 0;
	}

	PostParams->Override_Dbl[ml::DrDblNext].DepthOfFieldFocusIndex = InIndex;
}

void ml::SceneAccSystem::SetDepthOfFieldFocusMin(float InMin)
{
	PostParams->Override_Dbl[ml::DrDblNext].DepthOfFieldFocusMin = InMin;
}

void ml::SceneAccSystem::SetDepthOfFieldPixelRatio(float InRatio)
{
	PostParams->Override_Dbl[ml::DrDblNext].DepthOfFieldPixelRatio = InRatio;
}

void ml::SceneAccSystem::SetDepthOfFieldAperture(float InAperture)
{
	PostParams->Override_Dbl[ml::DrDblNext].DepthOfFieldAperture = InAperture;
}

void ml::SceneAccSystem::SetDepthOfFieldStrength(float InStrength)
{
	PostParams->Override_Dbl[ml::DrDblNext].DepthOfFieldStrength = InStrength;
}

void ml::SceneAccSystem::SetDepthOfFieldBlend(float InBlend)
{
	PostParams->Override_Dbl[ml::DrDblNext].DepthOfFieldBlend = InBlend;
}

void ml::SceneAccSystem::SetDepthOfFieldScaleLevel(uint32 InLevel)
{
	if (InLevel > 2)
	{
		InLevel = 0;
	}

	PostParams->Override_Dbl[ml::DrDblNext].DepthOfFieldScaleLevel = InLevel;
}

void ml::SceneAccSystem::SetSeamPreload(bool bInEnable)
{
	DrawManager->SetSeamPreload(bInEnable);
}

void ml::SceneAccSystem::SetSeamPreloadPos(const mm::Vec3& InPos)
{
	DrawManager->SetSeamPreloadPos(InPos);
}

void ml::SceneAccSystem::SetRain(bool bInEnable)
{
	PostParams->bRain = bInEnable;
}

void ml::SceneAccSystem::SetQualityParams(const ml::DrQualityParams& InParams)
{
	DrawManager->SetQualityParams(InParams);
}

void ml::SceneAccSystem::ResetScene()
{
	PostParams->bPendingSceneReset_Dbl[ml::DrDblNext] = true;
}

ml::DrMdoStreamObj* ml::SceneAccSystem::CreateStreamObj(const char* InPath)
{
	return DrawManager->GetModelManager().CreateStreamObj(InPath);
}

bool ml::SceneAccSystem::IsDispPartId(uint16 InId) const
{
	return not DrawManager->IsPartIdHide(InId);
}

float ml::SceneAccSystem::GetDayTime() const
{
	return DrawManager->GetDayTime();
}

uint32 ml::SceneAccSystem::GetWeather() const
{
	return PostParams->Weather;
}

float ml::SceneAccSystem::GetWeatherFadeDuration() const
{
	return PostParams->PendingWeatherFadeDuration_Dbl[ml::DrDblNow];
}

bool ml::SceneAccSystem::IsCameraLight() const
{
	return DrawManager->IsCameraLight();
}

bool ml::SceneAccSystem::IsGlassBreak() const
{
	return PostParams->bGlassBreak;
}

ml::DrUpscaleParams ml::SceneAccSystem::GetUpscaleParams() const
{
	return DrawManager->GetUpscaleParams();
}

bool ml::SceneAccSystem::IsSupportUpscaleMethod(ml::DrUpscaleMethod InMethod) const
{
	return DrawManager->GetPixelManager().GetPostManager(0).GetSuperResolution().GetValidUpscaleMethod(InMethod) == InMethod;
}

bool ml::SceneAccSystem::IsFrameGeneration() const
{
	return PostParams->bFrameGeneration;
}

bool ml::SceneAccSystem::IsSupportFrameGeneration() const
{
	return DrawManager->GetPixelManager().GetPostManager(0).GetSuperResolution().IsSupportFrameGeneration();
}

ml::DrHDRParams ml::SceneAccSystem::GetHDRParams() const
{
	return DrawManager->GetHDRParams();
}

bool ml::SceneAccSystem::IsSeamActive() const
{
	return DrawManager->IsSeamActive();
}

bool ml::SceneAccSystem::IsSeamRead() const
{
	return DrawManager->IsSeamRead();
}

bool ml::SceneAccSystem::IsShadowCacheRender() const
{
	return DrawManager->IsShadowCacheRender();
}

bool ml::SceneAccSystem::IsStreamingRead() const
{
	return DrawManager->IsStreamingRead();
}
