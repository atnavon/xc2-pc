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
	void RenderSource();
	void RenderDownscaleSource();
	void RenderDownscale();
	void RenderDownscaleBlur();
	void RenderGaussianBlur();
	void RenderBlur(grlib::ColorTarget* InInputTarget, grlib::ColorTarget* InOutputTarget, mm::Vec4(&InOffsets)[5], bool bInWide, const mm::Vec4& InSize);
	void RenderDebug();
	grlib::Texture* GetDownTexture();

private:
	static constexpr uint32 DOWN_SOURCE_MAX = 4;
	static constexpr uint32 EXTRACT_PASS_COUNT = 2;
	static constexpr uint32 BLUR_PASS_COUNT = 5;

	uint32 SizeScale = 1;
	uint32 DownSourceCount = 0;
	grlib::ColorTarget* DownSourceTargets[DOWN_SOURCE_MAX];
	grlib::ColorTarget* DownTarget = nullptr;
	grlib::ColorTarget* DownIntermediateTarget = nullptr;
	grlib::ColorTarget* ExtractTargets[EXTRACT_PASS_COUNT];
	grlib::ColorTarget* BlurTargets[BLUR_PASS_COUNT][2];
};

MM_NAMESPACE_END()
