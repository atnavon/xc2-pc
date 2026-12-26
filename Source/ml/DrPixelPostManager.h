#pragma once

#include "ml.h"

MM_NAMESPACE(ml)

enum DrPixelPostManagerFlag : uint8
{
	DrPixelPostManagerFlag_Volume,
	DrPixelPostManagerFlag_DownDepth,
	DrPixelPostManagerFlag_Refraction,
	DrPixelPostManagerFlag_ClearHistory,
	DrPixelPostManagerFlag_COUNT,
};

MM_ENUM_BITMAP(DrPixelPostManagerFlag, DrPixelPostManagerFlags);

class DrPixelPostManager : public mm::NoCopy
{
public:
	explicit DrPixelPostManager(ml::DrManager* InDrawManager, ml::DrPixelManager* InPixelManager);
	~DrPixelPostManager();
	void InitializeTargets(ml::DrViewResizeState InState);
	void BeginUpdateView();
	void EndUpdateView();
	void BeginRenderView();
	void RenderRefractionBegin();
	void RenderRefractionEnd();
	void RenderFirst();
	void RenderLast();
	void RenderDeferredFirst();
	void RenderTemporalIBL();
	void RenderDownDepth(bool bInExportNonLinearDepth, bool bInExportStencil, bool bInEncodeSimilarity);
	void RenderSkydome();
	void RenderGodRay();
	void RenderRefractionMap(bool bInGlass, bool bInSSR);
	void SetRenderDownDepth();
	void SetRenderRefraction();
	ml::DrPixelPostObjLuminance& GetLuminance();
	ml::DrPixelPostObjCubeMapMultiIBL& GetCubeMapMultiIBL();
	ml::DrPixelPostObjCubeMapIBL& GetCubeMapIBL();
	ml::DrPixelPostObjHistogram& GetHistogram();
	ml::DrPixelPostObjRain& GetRain();
	ml::DrPixelPostObjTMAA& GetTMAA();
	ml::DrPixelPostObjSuperResolution& GetSuperResolution();
	ml::DrPixelPostObjBloom& GetBloom();
	ml::DrPixelPostObjVolume& GetVolume();
	ml::DrPixelPostObjDepthOfField& GetDepthOfField();
	ml::DrPixelPostObjShadowRaytrace& GetShadowRaytrace();
	ml::DrPixelPostObjSSR& GetSSR();
	ml::DrPixelPostObjTSSAO& GetTSSAO();
	ml::DrPixelPostObjGlassBreak& GetGlassBreak();
	ml::DrPixelPostObjPersist& GetPersist();
	grlib::ColorTarget* GetDownLinearDepthTarget(bool bInOld = false);
	grlib::ColorTarget* GetDepthSimilarityTarget();
	grlib::ColorTarget* GetGlassRefractionTarget();
	grlib::Texture* GetGlassRefractionTexture();
	grlib::Texture* GetSSRRefractionTexture();
	grlib::Texture* GetToonLightGradTexture();
	grlib::Texture* GetToonDarkGradTexture();
	bool IsRenderDownDepth() const;
	bool IsRenderRefraction() const;
	bool IsRenderVolume() const;
	bool IsRenderSSR() const;
	float GetRefractionAlpha() const;

private:
	ml::DrManager* DrawManager = nullptr;
	ml::DrPixelManager* PixelManager = nullptr;
	ml::DrPixelPostManagerFlags Flags;
	ml::DrPixelPostObjLut3D* Lut3D = nullptr;
	ml::DrPixelPostObjLuminance* Luminance = nullptr;
	ml::DrPixelPostObjBloom* Bloom = nullptr;
	ml::DrPixelPostObjVolume* Volume = nullptr;
	ml::DrPixelPostObjDepthOfField* DepthOfField = nullptr;
	ml::DrPixelPostObjCubeMapMultiIBL* CubeMapMultiIBL = nullptr;
	ml::DrPixelPostObjCubeMapIBL* CubeMapIBL = nullptr;
	ml::DrPixelPostObjMotionBlur* MotionBlur = nullptr;
	ml::DrPixelPostObjHistogram* Histogram = nullptr;
	ml::DrPixelPostObjShadowRaytrace* ShadowRaytrace = nullptr;
	ml::DrPixelSkydome* Skydome = nullptr;
	ml::DrPixelToonGrad* ToonGrad = nullptr;
	ml::DrPixelPostObjRain* Rain = nullptr;
	ml::DrPixelPostObjTMAA* TMAA = nullptr;
	ml::DrPixelPostObjSuperResolution* SuperResolution = nullptr;
	ml::DrPixelPostObjSSR* SSR = nullptr;
	ml::DrPixelPostObjTSSAO* TSSAO = nullptr;
	ml::DrPixelPostObjGlassBreak* GlassBreak = nullptr;
	ml::DrPixelPostObjPersist* Persist = nullptr;
	ml::DrPixelPostObjUnbranchToDepth* UnbranchToDepth = nullptr;
	grlib::ColorTarget* DownLinearDepthTarget_Dbl[2] = {};
	grlib::ColorTarget* DepthSimilarityTarget = nullptr;
	grlib::ColorTarget* SSRRefractionTarget = nullptr;
	grlib::ColorTarget* GlassRefractionTarget = nullptr;
	ml::DrOccQuery* RefractionOcclusionQuery;
	float RefractionAlpha = 0.0f;
};

MM_NAMESPACE_END()
