#pragma once

#include "ml.h"

MM_NAMESPACE(ml)

struct DrDrawWorkInfo
{
	uint8 ViewIndex;
	mm::Mat44 InvViewMatrix;
	mm::Mat44 ViewMatrix;
	mm::Mat44 ProjMatrix;
	mm::Mat44 InvProjMatrix;
	mm::Mat44 ProjMatrixNoJitter;
	mm::Mat44 InvProjMatrixNoJitter;
	mm::Vec3 CameraPos;
	mm::Vec3 CameraDir;
	mm::Col3 AmbientColor;
	mm::Col3 SunColor;
	mm::Vec3 SunDirection;
	mm::Vec3 SunViewDirection;
	float SunShadowStrength;
	mm::Col3 FogColor;
	mm::Col3 FogHorizonColor;
	mm::Col3 FogSunColor;
	float FogSkyIntensity;
	float FogHorizonFalloff;
	float FogSunFalloff;
	float FogNear;
	float FogFar;
	float FogFalloff;
	float FogDensity;
	mm::Vec3 FogUpViewDir;
	mm::Vec3 FogSunViewDir;
	mm::Col3 GodRayColor;
	float GodRayFalloff;
	float AspectRatio;
	float Fov;
	float Near;
	float Far;
	uint16 RenderWidth;
	uint16 RenderHeight;
	uint16 OutputWidth;
	uint16 OutputHeight;
	grlib::ColorTarget* OutputTarget;
	grlib::ColorTarget* FrameGenerationTarget = nullptr;
	grlib::ColorTarget* ColorTarget;
	grlib::ColorTarget* PackedDepthTarget;
	grlib::ColorTarget* PackedDepthCopyTarget;
	grlib::ColorTarget* BloomTarget;
	grlib::ColorTarget* DownLinearDepthTarget;
	grlib::ColorTarget* ResponsiveAAMaskTarget;
	grlib::ColorTarget* EffectColorTarget;
	grlib::ColorTarget* EffectBloomTarget;
	grlib::ColorTarget* EffectCaptureTarget;
	grlib::ColorTarget* MotionBlurTarget = nullptr;
	grlib::DepthStencilTarget* DepthStencilTarget;
	grlib::DepthStencilTarget* DownDepthTarget;
	grlib::DepthStencilTarget* ShadowMapDepthTarget[3];
	grlib::DepthStencilTarget* CoverMapDepthTarget;
	mm::Mat44 ShadowMapMatrix[3];
	float ShadowMapDepthBias[3];
	mm::Mat44 CoverMapMatrix;
	float CoverMapDepthBias;
	float TonemapExposure;
	mm::Mat44 SHMatrices[3];
	mm::Mat44 AmbientSHMatrices[3];
	mm::Col3 CloudPlaneColor1;
	mm::Col3 CloudPlaneColor2;
	bool bDebugRender;
};

MM_NAMESPACE_END()
