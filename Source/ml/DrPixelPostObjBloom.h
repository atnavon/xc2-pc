#pragma once

#include "ml.h"

#include "DrPixelPostObj.h"

MM_NAMESPACE(ml)

class DrPixelPostObjBloom : public ml::DrPixelPostObj
{
public:
	explicit DrPixelPostObjBloom(ml::DrManager* InDrawManager, ml::DrPixelManager* InPixelManager, ml::DrPixelPostManager* InPixelPostManager);
	~DrPixelPostObjBloom();
	void InitializeTargets(ml::DrViewResizeState InState);
	void Render();
	void RenderExtract();
	void RenderCollect();
	void RenderCollectBlur();
	void RenderBloom();
	void RenderDownscale(uint32 InPass);
	void RenderGaussianBlur();
	void RenderDebug();
	grlib::Texture* GetDownTexture();

private:
	static constexpr uint32 BLUR_PASS_COUNT = 5;

	grlib::ColorTarget* DownTarget = nullptr;
	grlib::ColorTarget* DownIntermediateTarget = nullptr;
	grlib::ColorTarget* BlurTargets[BLUR_PASS_COUNT][2];
};

MM_NAMESPACE_END()
