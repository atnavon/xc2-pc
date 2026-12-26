#pragma once

#include "ml.h"

#include "grlib/DepthStencilTarget.h"

MM_NAMESPACE(ml)

enum DrPixelRenderMode : uint32
{
	DrPixelRenderMode_None,
	DrPixelRenderMode_Color,
	DrPixelRenderMode_Refraction,
	DrPixelRenderMode_Thickness,
	DrPixelRenderMode_Light,
	DrPixelRenderMode_SubtractLight,
	DrPixelRenderMode_Sky,
};

enum DrPixelColorTargetType : uint32
{
	DrPixelColorTargetType_Color,
	DrPixelColorTargetType_Etc,
	DrPixelColorTargetType_NormalsAO,
	DrPixelColorTargetType_Velocity,
	DrPixelColorTargetType_PackedDepth,
	DrPixelColorTargetType_HDR,
	DrPixelColorTargetType_Bloom,
	DrPixelColorTargetType_Volume,
	DrPixelColorTargetType_SpecularColor,
	DrPixelColorTargetType_SpecularIBL_Temporal,
	DrPixelColorTargetType_DiffuseIBL,
	DrPixelColorTargetType_SpecularIBL,
	DrPixelColorTargetType_Stencil,
	DrPixelColorTargetType_PackedDepth_Temporal,
	DrPixelColorTargetType_DiffuseIBL_Temporal,
	DrPixelColorTargetType_LightAccum,
	DrPixelColorTargetType_DownColor,
	DrPixelColorTargetType_VelocityWeight,
	DrPixelColorTargetType_ResponsiveAAMask,
	DrPixelColorTargetType_COUNT,
};

enum DrPixelGBufferColorTarget : uint32
{
	DrPixelGBufferColorTarget_Color,
	DrPixelGBufferColorTarget_Etc,
	DrPixelGBufferColorTarget_NormalsAO,
	DrPixelGBufferColorTarget_Velocity,
	DrPixelGBufferColorTarget_PackedDepth,
	DrPixelGBufferColorTarget_SpecularColor,
	DrPixelGBufferColorTarget_HDR,
	DrPixelGBufferColorTarget_Bloom,
	DrPixelGBufferColorTarget_Volume,
	DrPixelGBufferColorTarget_LightAccum,
	DrPixelGBufferColorTarget_ResponsiveAAMask,
	DrPixelGBufferColorTarget_COUNT,
};

enum DrPixelGBufferColorTargetFlags : uint32
{
	DrPixelGBufferColorTargetFlag_None = 0x0,
	DrPixelGBufferColorTargetFlag_Color = 0x1,
	DrPixelGBufferColorTargetFlag_Etc = 0x2,
	DrPixelGBufferColorTargetFlag_NormalsAO = 0x4,
	DrPixelGBufferColorTargetFlag_Velocity = 0x8,
	DrPixelGBufferColorTargetFlag_PackedDepth = 0x10,
	DrPixelGBufferColorTargetFlag_SpecularColor = 0x20,
	DrPixelGBufferColorTargetFlag_HDR = 0x40,
	DrPixelGBufferColorTargetFlag_Bloom = 0x80,
	DrPixelGBufferColorTargetFlag_Volume = 0x100,
	DrPixelGBufferColorTargetFlag_LightAccum = 0x200,
	DrPixelGBufferColorTargetFlag_ResponsiveAAMask = 0x400,
	DrPixelGBufferColorTargetFlag_Base = DrPixelGBufferColorTargetFlag_Color | DrPixelGBufferColorTargetFlag_Etc | DrPixelGBufferColorTargetFlag_NormalsAO | DrPixelGBufferColorTargetFlag_Velocity | DrPixelGBufferColorTargetFlag_PackedDepth,
	DrPixelGBufferColorTargetFlag_Default = 0xFF,
};

enum DrPixelManagerViewFlag : uint8
{
	DrPixelManagerViewFlag_Active,
	DrPixelManagerViewFlag_OffscreenAlpha,
	DrPixelManagerViewFlag_COUNT,
};

MM_ENUM_BITMAP(DrPixelManagerViewFlag, DrPixelManagerViewFlags);

struct DrPixelManagerView
{
	ml::DrPixelShadowManager* ShadowManager = nullptr;
	ml::DrPixelPostManager* PostManager = nullptr;
	ml::DrPixelDeferredManager* DeferredManager = nullptr;
	grlib::ColorTarget* OutputTarget = nullptr;
	grlib::ColorTarget* OutputCopyTarget = nullptr;
	grlib::ColorTarget* PackedDepthCopyTarget = nullptr;
	grlib::ColorTarget* ColorTargets_Dbl[ml::DrPixelColorTargetType_COUNT][2] = {};
	grlib::DepthStencilTarget* DepthStencilTarget_Dbl[2] = {};
	grlib::DepthStencilTarget* DownDepthTarget = nullptr;
	grlib::DepthStencilTarget* UnbranchToDepthMaterialsTarget = nullptr;
	grlib::DepthStencilTarget* UnbranchToDepthTargets[3] = {};
	grlib::ColorTarget* ThicknessTarget = nullptr;
	grlib::ColorTarget* EffectColorTarget = nullptr;
	grlib::ColorTarget* EffectBloomTarget = nullptr;
	grlib::ColorTarget* TonemapTarget = nullptr;
	grlib::ColorTarget* GlobalIBLFadeTarget = nullptr;
	grlib::ColorTarget* GlobalIBLIndexTarget = nullptr;
	grlib::ColorTarget* ActiveColorBufferTarget = nullptr;
	grlib::ColorTarget* LDRColorBufferTarget = nullptr;
	grlib::ColorTarget* HDRColorBufferTarget = nullptr;
	ml::DrPixelManagerViewFlags Flags;
	float TonemapExposure = 0.0f;
	float TonemapAvgLuminance = 0.0f;
	float TonemapAvgLuminanceMin = 0.0f;
	float TonemapAvgLuminanceMax = 0.0f;
	float TonemapBloomStrength = 0.0f;
	float BloomEmissiveStrength = 0.0f;
};

class DrPixelManager : public mm::NoCopy
{
public:
	explicit DrPixelManager(ml::DrManager* InDrawManager);
	~DrPixelManager();
	void EndUpdate();
	void SetActiveView(uint8 InViewIndex);
	void BeginUpdateView();
	void EndUpdateView();
	void BeginRenderView();
	void EndRenderView();
	void BeginRenderOcclusion(bool bInFullResDepth);
	void EndRenderOcclusion();
	void BeginRenderQuery(bool bInFullResDepth);
	void EndRenderQuery();
	void BeginRenderRefraction();
	void EndRenderRefraction();
	void RenderFirst();
	void RenderLast();
	void RenderDeferredFirst();
	void RenderDeferredLast();
	void RenderDownColor();
	void RenderSkydome();
	void RenderGodRay();
	void RenderOffscreenAlpha();
	void RenderCapture(grlib::ColorTarget* InTarget, uint32 InWidth, uint32 InHeight);
	void RenderTonemap(bool bInUpscale, bool bInSRGB);
	void RenderHDROutput(grlib::ColorTarget* InTexture, grlib::ColorTarget* InOutputTarget);
	void RenderDebug();
	void RenderDebugHdr();
	void RenderDebug(grlib::Texture* InTexture, uint32 InX, uint32 InY, uint32 InWidth, uint32 InHeight, uint32 ChannelMask = 0xF, bool bInCombine = false, bool bInExposure = false, float InAlpha = 1.0f, bool bInPointFilter = true);
	void ResizeView(ml::DrViewResizeState InState);
	void AddView(uint8 InViewIndex);
	void RemoveView(uint8 InViewIndex);
	void InitializeTargets(ml::DrViewResizeState InState);
	ml::DrOccQueryManager& GetQueryManager() const;
	ml::DrPixelShadowCacheManager& GetShadowCacheManager() const;
	ml::DrPixelPostManager& GetPostManager(uint8 InViewIndex = NO_INDEX) const;
	ml::DrPixelDeferredManager& GetDeferredManager(uint8 InViewIndex = NO_INDEX) const;
	ml::DrPixelShadowManager& GetShadowManager(uint8 InViewIndex = NO_INDEX) const;
	grlib::ColorTarget* GetOutputTarget(uint8 InViewIndex = NO_INDEX) const;
	grlib::ColorTarget* GetColorTarget(ml::DrPixelColorTargetType InColorTargetType, bool bInOld = false);
	grlib::ColorTarget* GetDiffuseIBLTarget();
	grlib::ColorTarget* GetSpecularIBLTarget();
	grlib::ColorTarget* GetThicknessTarget();
	grlib::ColorTarget* GetEffectColorTarget();
	grlib::ColorTarget* GetEffectBloomTarget();
	grlib::ColorTarget* GetGlobalIBLFadeTarget();
	grlib::ColorTarget* GetGlobalIBLIndexTarget();
	grlib::DepthStencilTarget* GetDepthStencilTarget(bool bInOld = false);
	grlib::DepthStencilTarget* GetDownDepthTarget();
	grlib::DepthStencilTarget* GetUnbranchToDepthMaterialsTarget();
	grlib::DepthStencilTarget* GetUnbranchToDepthTarget(uint8 InScaleLevel);
	grlib::Texture* GetOneTexture();
	grlib::Texture* GetZeroTexture();
	bool IsDoubleBufferColorTarget(ml::DrPixelColorTargetType InColorTargetType);
	grlib::ColorTarget* GetActiveColorBufferTarget();
	grlib::ColorTarget* GetInactiveColorBufferTarget();
	bool IsOffscreenAlpha() const;
	float GetHDRPaperWhite() const;
	float GetHDRPeakRatio() const;
	float GetGamma() const;
	float GetTonemapExposure() const;
	float GetTonemapBloomStrength() const;
	float GetTonemapAvgLuminance() const;
	float GetTonemapAvgLuminanceMin() const;
	float GetTonemapAvgLuminanceMax() const;
	float GetBloomEmissiveStrength() const;
	void SetRenderViewport();
	void SetOutputViewport();
	void SetOutputTarget();
	bool SetColorTargets(ml::DrPixelGBufferColorTargetFlags InFlags);
	void SetGBufferRenderTarget();
	void EndGBufferRenderTarget();
	void SetDepthPrepassRenderTarget();
	void SetThicknessRenderTarget();
	void EndThicknessRenderTarget();
	void SetRefractionRenderTarget();
	void EndRefractionRenderTarget();
	void SetAlphaRenderTarget();
	void SetLightRenderTarget();
	void SetSubtractLightRenderTarget();
	void SetSkyRenderTarget();
	void EndSkyRenderTarget();
	void SetGodRayRenderTarget();
	void ResetRenderTarget();
	void SetHDRColorBufferTarget(grlib::ColorTarget* InColorTarget);
	void SwapColorBufferTargets();
	void SetTonemapStrength(float InExposure, float InBloomStrength, float InAvgLuminance);
	void SetTonemapAvgLuminanceRange(float InMin, float InMax);
	void ClearAccumBuffers();

private:
	ml::DrManager* DrawManager = nullptr;
	ml::DrOccQueryManager* QueryManager = nullptr;
	ml::DrPixelShadowCacheManager* ShadowCacheManager = nullptr;
	ml::DrPixelRenderMode ActiveRenderMode = ml::DrPixelRenderMode_None;
	ml::DrPixelGBufferColorTargetFlags ActiveColorTargetFlags = ml::DrPixelGBufferColorTargetFlag_None;
	uint32 ActiveGBufferTargetFlags = 0;
	ml::DrPixelManagerView* ActiveView = nullptr;
	uint8 ActiveViewIndex = 0;
	ml::DrPixelManagerView Views[ml::RENDER_VIEW_MAX];
	grlib::Texture* OneTexture = nullptr;
	grlib::Texture* ZeroTexture = nullptr;
	float Gamma = 1.0f;
};

MM_NAMESPACE_END()
