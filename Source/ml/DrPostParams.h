#pragma once

#include "ml.h"

MM_NAMESPACE(ml)

struct DrPostParamsOverride
{
	bool bOverrideTonemapStrength = false;
	bool bOverrideTonemap = false;
	bool bOverrideGodRay = false;
	bool bOverrideTSSAO = false;
	bool bOverrideMotionBlur = false;
	bool bOverrideDepthOfField = false;
	bool bOverrideColorFilter = false;
	bool bOverrideShadowMap = false;
	bool bOverrideRain = false;
	float TonemapStrength;
	float TonemapScale;
	float TonemapStrengthMin;
	float TonemapStrengthMax;
	float TonemapFallSpeed;
	float TonemapRiseSpeed;
	float TonemapBloomScale;
	float TonemapBloomStrengthMin;
	float TonemapBloomStrengthMax;
	float TonemapHistogramLow;
	float TonemapHistogramHigh;
	float GodRayWeight;
	float GodRayDecay;
	float GodRayStrength;
	float TSSAORadius;
	float TSSAOPostBlurStrength;
	float TSSAOIntensityMul;
	float TSSAOIntensityPow;
	float TSSAOOutputStrength;
	bool bMotionBlur;
	bool bDepthOfField;
	bool bDepthOfFieldHighQuality;
	bool bDepthOfFieldAutoFocus;
	uint32 DepthOfFieldScaleLevel;
	float DepthOfFieldStrength;
	float DepthOfFieldBlend;
	float DepthOfFieldDistance;
	float DepthOfFieldRange;
	float DepthOfFieldPixelRatio;
	float DepthOfFieldAperture;
	uint32 DepthOfFieldFocusIndex;
	float DepthOfFieldFocusRatio;
	float DepthOfFieldFocusMin;
	uint32 ColorFilterIdNear;
	uint32 ColorFilterIdFar;
	float ColorFilterFadeDuration;
	float ColorFilterDepthBlendNear;
	float ColorFilterDepthBlendFar;
	float ColorFilterDepthBlendFalloff;
	float ColorFilterDepthBlendStrength;
	float ShadowMapAngle;
	float ShadowMapTileSize[3];
	float ShadowMapDepthBias[3];
	float RainStrengthMax;
	float RainDarkness;
	float RainSpeed;
	float RainPitch;
	float RainYaw;
	float RainWindStrength;
	mm::Col4 RainLayerColor[3];
	float RainLayerRange[3];
	float RainLayerFrequencyHor[3];
	float RainLayerFrequencyVert[3];
	float RainLayerRotation[3];
	float RainLayerSpeed[3];
};

enum DrDebugRenderMode : uint32
{
	DrDebugRenderMode_None,
	DrDebugRenderMode_GBufferOverview,
	DrDebugRenderMode_GBufferAlbedo,
	DrDebugRenderMode_GBufferEtc,
	DrDebugRenderMode_GBufferNormals,
	DrDebugRenderMode_GBufferAO,
	DrDebugRenderMode_GBufferSpecular,
	DrDebugRenderMode_GBufferVelocity,
	DrDebugRenderMode_GBufferVelocityWeight,
	DrDebugRenderMode_GBufferPackedDepth,
	DrDebugRenderMode_GBufferPackedDepthTemporal,
	DrDebugRenderMode_GBufferBloom,
	DrDebugRenderMode_GBufferVolume,
	DrDebugRenderMode_DiffuseIBL,
	DrDebugRenderMode_SpecularIBL,
	DrDebugRenderMode_DiffuseIBLTemporal,
	DrDebugRenderMode_SpecularIBLTemporal,
	DrDebugRenderMode_Depth,
	DrDebugRenderMode_ShadowBuffer,
	DrDebugRenderMode_ShadowBufferTemporal,
	DrDebugRenderMode_ShadowRaytraceRayMarch,
	DrDebugRenderMode_ShadowRaytraceBlur,
	DrDebugRenderMode_ShadowRaytraceTemporal,
	DrDebugRenderMode_TSSAOSource,
	DrDebugRenderMode_TSSAOTemporal,
	DrDebugRenderMode_TSSAOBlur,
	DrDebugRenderMode_TSSAOUpscale,
	DrDebugRenderMode_SSRRayMarch,
	DrDebugRenderMode_SSRTemporal,
	DrDebugRenderMode_BloomCollect,
	DrDebugRenderMode_BloomBlurPass1,
	DrDebugRenderMode_BloomBlurPass2,
	DrDebugRenderMode_BloomBlurPass3,
	DrDebugRenderMode_BloomBlurPass4,
	DrDebugRenderMode_BloomBlurPass5,
	DrDebugRenderMode_Hdr,
};

struct DrPostParams
{
	bool bSRGB = true;
	float Gamma = 2.2f;
	bool bHDR = false;
	bool bHDRAuto = true;
	float HDRPaperWhite = 0.0f;
	float HDRPeakLuminance = 0.0f;
	float HDRHighlightScale = 1.0f;
	bool bTonemap = false;
	bool bTonemapPause = false;
	bool bFixedTonemapStrength = false;
	bool bTonemapReset = false;
	float FixedTonemapStrength = 1.0f;
	float TonemapScale = 0.2f;
	float TonemapStrengthMin = 1.0f;
	float TonemapStrengthMax = 5.0f;
	float TonemapFallSpeed = 0.05f;
	float TonemapRiseSpeed = 0.05f;
	float TonemapBloomScale = 0.2f;
	float TonemapBloomStrengthMin = 1.0f;
	float TonemapBloomStrengthMax = 5.0f;
	float TonemapHistogramLow = 0.75f;
	float TonemapHistogramHigh = 0.85f;
	bool bBloom = true;
	bool bBloom2PassExtract = true;
	bool bBloomBlurCollect = true;
	bool bBloomNormalizeWeights = false;
	float BloomEmissiveStrength = 0.0f;
	float BloomEmissiveTonemapScale = 1.0f;
	float BloomEmissiveStrengthMin = 0.01f;
	float BloomEmissiveStrengthMax = 20.0f;
	float BloomBorderStrength = 0.079f;
	float BloomBorderThreshold = 0.74f;
	float BloomBorderStrength2 = 0.01f;
	float BloomBorderThreshold2 = 0.1f;
	float BloomWeight[5] = { 0.039f, 0.315f, 0.197f, 0.0f, 0.0f };
	float BloomSaturation[5] = { 0.0f, 0.1f, 0.2f, 0.3f, 0.4f };
	float BloomBlurStrength[5] = { 1.0f, 1.0f, 1.0f, 1.0f, 1.0f };
	float BloomBlurOffset[5] = { 1.0f, 1.0f, 1.0f, 1.0f, 1.0f };
	float BloomBlurDeviation[5] = { 1.0f, 1.0f, 1.0f, 1.0f, 1.0f };
	uint32 BloomBlurKernelSize = 5;
	uint8 BloomScaleLevel = 2;
	bool bGodRay = true;
	float GodRayWeight = 0.95f;
	float GodRayDecay = 0.99f;
	float GodRayStrength = 0.7f;
	bool bMotionBlur = false;
	bool bMotionBlurHighQuality = true;
	bool bMotionBlurGaussianBlur = true;
	float MotionBlurStrength = 10.0f;
	float MotionBlurThreshold = 0.1f;
	float MotionBlurObjectScale = 1.0f;
	float MotionBlurCameraScale = 1.0f;
	float MotionBlurRange = 0.7f;
	float MotionBlurPixelRange = 20.0f;
	bool bDepthOfField = false;
	bool bDepthOfFieldHighQuality = false;
	bool bDepthOfFieldAutoFocus = false;
	uint32 DepthOfFieldScaleLevel = 0;
	float DepthOfFieldStrength = 4.0f;
	float DepthOfFieldBlend = 1.0f;
	float DepthOfFieldDistance = 20.0f;
	float DepthOfFieldRange = 10.0f;
	float DepthOfFieldPixelRatio = 5.0f;
	float DepthOfFieldAperture = 0.6f;
	uint32 DepthOfFieldFocusIndex = 0;
	float DepthOfFieldFocusRatio = 0.5f;
	float DepthOfFieldFocusMin = 6.0f;
	bool bFrameGeneration = false;
	bool bTMAA = false;
	bool bTMAASampleBloom = false;
	bool bTMAAReset = false;
	bool bTMAASharpenAwareUpscale = false;
	ml::DrUpscaleMethod TMAAUpscaleMethod = ml::DrUpscaleMethod(0);
	uint32 TMAAUpscaleQuality = 5;
	float TMAAVelocityThreshold = 100.0f;
	float TMAACenterWeight = 0.5f;
	float TMAASharpness[5] = { 0.5f, 0.5f, 0.5f, 0.5f, 0.5f };
	float TMAAUpscaleSharpenFactor = 1.98f;
	float TMAABloomThreshold = 4.0f;
	bool bTSSAO = true;
	bool bTSSAONormalsQuarter = true;
	bool bTSSAOSelectiveFiltering = false;
	float TSSAORadius = 1.5f;
	float TSSAOPreBlurStrength = 0.7f;
	float TSSAOPostBlurStrength = 0.119f;
	float TSSAOIntensityMul = 1.0f;
	float TSSAOIntensityPow = 0.1f;
	float TSSAOWeakenRatio = 0.0f;
	float TSSAOOutputStrength = 0.5f;
	float TSSAOContinuityThreshold = 0.15f;
	bool bShadowCacheDistAlpha = false;
	bool bShadowCacheReset = false;
	uint32 ShadowMapQuality = 2;
	float ShadowMapAngle = 15.5f;
	float ShadowMapLightRange[3] = { 1522.0f, 1522.0f, 1522.0f };
	float ShadowMapLightOffset[3] = { -1054.0f, -1074.0f, -1365.0f };
	float ShadowMapTileSize[3] = { 16.0f, 80.0f, 434.0f };
	float ShadowMapDepthBias[3] = { 50.0f, 15.0f, 1.0f };
	float ShadowMapTargetScale[3] = { 4.0f, 4.0f, 4.0f };
	float CoverMapLightRange = 400.0f;
	float CoverMapLightOffset = -200.0f;
	float CoverMapDepthBias = 0.0f;
	bool bShadowCharacter = true;
	uint32 ShadowCharacterQuality = 2;
	float ShadowCharacterParam = 31.5f;
	float ShadowHalfLambertParam = 3.0f;
	bool bShadowRaytrace = true;
	uint8 ShadowRaytraceScaleLevel = 2;
	uint32 ShadowRaytraceType = 1;
	float ShadowRaytracePitch = 44.01f;
	float ShadowRaytraceAngle = -6.57f;
	float ShadowRaytraceDistance = 0.15f;
	float ShadowRaytraceMaxDepth = 8.0f;
	float ShadowRaytraceDepthBias = 0.73f;
	bool bIBLShadowHalfRes = true;
	bool bIBLShadowTemporal = true;
	uint8 IBLPrepassMode = 0;
	bool bSSR = true;
	bool bSSRReflectFarMax = false;
	uint8 SSRScaleLevel = 2;
	float SSRStrength = 1.0f;
	float SSRGroundness = 0.73f;
	float SSRFadeAlpha = 1.0f;
	float SSRFadeDuration = 0.0f;
	bool bColorFilter = false;
	bool bColorFilterDepthBlend = false;
	uint32 ColorFilterIdNear = 0;
	uint32 ColorFilterIdFar = 0;
	uint32 ColorFilterPrevIdNear = 0;
	uint32 ColorFilterPrevIdFar = 0;
	float ColorFilterBlendAlpha = 1.0f;
	float ColorFilterFadeRemaining = -1.0f;
	float ColorFilterFadeAlpha = 1.0f;
	float ColorFilterDepthBlendNear = 8.0f;
	float ColorFilterDepthBlendFar = 50.0f;
	float ColorFilterDepthBlendFalloff = 1.0f;
	float ColorFilterDepthBlendStrength = 1.0f;
	bool bSkyRender = true;
	float SkyLuminanceAmbientIntensity = 1.0f / MM_PI;
	float SkyLuminanceSunIntensity = 0.2f;
	float SunShadowStrength = 1.0f;
	mm::Col3 SunShadowColor = mm::Col3::Black;
	float LeafSpecularShininessMin = 0.5f;
	float LeafSpecularShininessMax = 0.5f;
	float LeafSpecularRatio = 0.5f;
	bool bToonDirPointSpot = true;
	bool bToonDirIndoor = true;
	float ToonIBLScale = 1.0f;
	float ToonShadowAlpha = 0.0f;
	float ToonCharShadowAlpha = 0.5f;
	float ToonCharShadowMin = 0.5f;
	uint32 ToonDirType = 0;
	float ToonDirBackBrightness = 1.0f;
	float ToonDirPointSpotRatio = 0.0f;
	float ToonDirIndoor = 0.0f;
	float ToonDirIndoorMin = 0.0f;
	float ToonDirElevation = 0.1f;
	bool bToonDirLightScale = true;
	float ToonDirLightScale = 1.0f;
	bool bToonOutline = true;
	float ToonOutlineWidth = 0.0f;
	float ToonOutlineFullscreenShare = 20.0f;
	float ToonOutlineOffScreenShare = 10.0f;
	uint32 ToonAmbientType = 3;
	float ToonAmbientShadowStrength = 0.0f;
	float WetnessStrength = 0.0f;
	float WetnessPuddlesStrength = 0.0f;
	float WetnessOutdoorStrength = 0.0f;
	float WetnessOutdoorFadeAlpha = 0.0f;
	float WetnessShininessMax = 0.5f;
	float WetnessDarkness = 0.5f;
	float WetnessShininessScale = 0.46f;
	float WetnessOutdoorFadeTime = 1.0f;
	float WetnessIndoorFadeTime = 1.0f;
	bool bRain = true;
	bool bRainHalfRes = true;
	bool bRainIndoorOcclusion = true;
	float RainStrength = 0.0f;
	float RainStrengthMax = 0.0f;
	float RainDarkness = 0.69f;
	float RainSpeed = 2.49f;
	float RainPitch = 28.88f;
	float RainYaw = -0.000004f;
	float RainWindStrength = 0.0f;
	mm::Col4 RainLayerColor[3] = { mm::Col4(0.675f, 0.7005f, 0.75f, 0.6f), mm::Col4(0.63059f, 0.66015f, 0.67f, 0.76f), mm::Col4(0.50648f, 0.56761f, 0.62f, 0.88f) };
	float RainLayerRange[3] = { 0.94f, 12.69f, 15.67f };
	float RainLayerFrequencyHor[3] = { 9.7f, 22.39f, 25.37f };
	float RainLayerFrequencyVert[3] = { 6.64f, 7.31f, 10.0f };
	float RainLayerRotation[3] = { -3.36f, -2.69f, 3.36f };
	float RainLayerSpeed[3] = { 2.25f, 0.9f, 0.47f };
	uint32 RainFadeDuration = 60;
	bool bGlassBreak = false;
	float GlassBreakLightIntensity = 1.0f;
	float GlassBreakLightRange = 1.0f;
	float GlassBreakLightFalloff = 0.0f;
	mm::Vec3 GlassBreakLightDir = mm::Vec3::UnitY;
	mm::Vec2 GlassBreakOffset = mm::Vec2::Zero;
	float GlassBreakHorSpeed = 2.0f;
	float GlassBreakVertSpeed = 3.0f;
	float GlassBreakMovementSpeed = 8.0f;
	float GlassBreakRotationSpeed = 6.0f;
	float GlassBreakRepeatDuration = 10000.0f;
	float GlassBreakCrackDuration = 1.0f;
	float GlassBreakCrackSpeed = 0.05f;
	float GlassBreakWaitDuration = 30.0f;
	float MpfDistanceScale = 1.0f;
	float DepthBias = 0.31f;
	bool bUnbranchToDepth = true;
	bool bIndoor = false;
	uint32 CloudPreset = 0;
	uint32 Weather = 0;
	float PendingWeatherFadeDuration_Dbl[2] = { 60.0f, 60.0f };
	bool bPendingEndWeatherFade_Dbl[2] = {};
	uint32 LightZoneId = 0;
	uint32 GPURenderSampleCount = 64;
	bool bSceneReset = false;
	bool bPendingSceneReset_Dbl[2] = {};
	bool bViewReset = false;
	mm::Vec2 RenderScale = mm::Vec2::One;
	ml::DrPostParamsOverride Override_Dbl[2];
};

MM_NAMESPACE_END()
