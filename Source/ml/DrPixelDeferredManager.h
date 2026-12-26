#pragma once

#include "ml.h"

#include "grlib/ColorTarget.h"

MM_NAMESPACE(ml)

class DrPixelDeferredManager : public mm::NoCopy
{
public:
	explicit DrPixelDeferredManager(ml::DrManager* InDrawManager, ml::DrPixelManager* InPixelManager);
	~DrPixelDeferredManager();
	void InitializeTargets(ml::DrViewResizeState InState);
	void RenderDeferredFirst();
	void RenderDeferredLast();
	void RenderSunShadow();
	bool RenderShadowBuffer();
	bool RenderShadowMapBuffer();
	void RenderDebug();
	grlib::Texture* GetShadowBufferOutputTexture();
	grlib::ColorTarget* GetShadowBufferTarget();
	grlib::ColorTarget* GetTemporalShadowBufferTarget(bool bInOld = false);

private:
	ml::DrManager* DrawManager = nullptr;
	ml::DrPixelManager* PixelManager = nullptr;
	grlib::ColorTarget* ShadowBufferTarget;
	grlib::ColorTarget* TemporalShadowBufferTarget_Dbl[2] = {};
	uint32 ShadowBufferWidth = 0;
	uint32 ShadowBufferHeight = 0;
};

MM_NAMESPACE_END()
