#pragma once

#include "ml.h"

#include "DrPixelPostObj.h"

MM_NAMESPACE(ml)

class DrPixelPostObjSuperResolution : public ml::DrPixelPostObj
{
public:
	explicit DrPixelPostObjSuperResolution(ml::DrManager* InDrawManager, ml::DrPixelManager* InPixelManager, ml::DrPixelPostManager* InPixelPostManager);
	~DrPixelPostObjSuperResolution();
	void InitializeTargets(ml::DrViewResizeState InState);
	void ReleaseUpscale();
	void ReleaseFrameGeneration();
	void Update();
	void Render();
	void RenderFrameGenerationBegin();
	void RenderFrameGenerationEnd();
#ifndef SWITCH2_EDITION
	void RenderMotionVectors();
#endif
	void RenderCloudMotionVectors();
	void RenderResolve();
	bool GetRenderResolution(uint16 InOutputWidth, uint16 InOutputHeight, uint16& OutRenderWidth, uint16& OutRenderHeight) const;
	grlib::ColorTarget* GetMotionVectorsTarget() const;
	grlib::ColorTarget* GetFrameGenerationTarget() const;
	ml::DrUpscaleMethod GetValidUpscaleMethod(ml::DrUpscaleMethod InMethod) const;
	uint32 GetUpscaleQuality() const;
	bool IsEnableUpscale() const;
	bool IsEnableFrameGeneration() const;
	bool IsSupportUpscale() const;
	bool IsSupportFrameGeneration() const;

private:
#ifndef SWITCH2_EDITION
	grlib::ColorTarget* MotionVectorsTarget = nullptr;
#endif
	grlib::ColorTarget* ResolveTarget = nullptr;
	grlib::ColorTarget* HudlessTarget = nullptr;
	grlib::ColorTarget* HudlessSceneTarget = nullptr;
	bool bSupportUpscaleDLSS = false;
	bool bSupportUpscaleFSR = false;
	ml::DrUpscaleMethod UpscaleMethod = ml::DrUpscaleMethod(0);
	uint8 UpscaleQuality = 0;
	uint16 UpscaleOutputWidth = 0;
	uint16 UpscaleOutputHeight = 0;
	uint16 UpscaleRenderWidth = 0;
	uint16 UpscaleRenderHeight = 0;
	bool bSupportFrameGenerationDLSS = false;
	bool bSupportFrameGenerationFSR = false;
	bool bFrameGeneration = false;
	uint16 FrameGenerationOutputWidth = 0;
	uint16 FrameGenerationOutputHeight = 0;
	uint16 FrameGenerationRenderWidth = 0;
	uint16 FrameGenerationRenderHeight = 0;
	uint8 ResizeFrameCounter = 0;
#if GRLIB_FIDELITYFX
	void* UpscaleContext = nullptr;
	void* FrameGenerationContext = nullptr;
	uint64 FrameGenerationFrameId = 0;
#endif
};

MM_NAMESPACE_END()
