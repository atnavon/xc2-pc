#pragma once

#include "ml.h"

#include "DrPixelPostObj.h"

MM_NAMESPACE(ml)

class DrPixelPostObjDepthOfField : public ml::DrPixelPostObj
{
public:
	explicit DrPixelPostObjDepthOfField(ml::DrManager* InDrawManager, ml::DrPixelManager* InPixelManager, ml::DrPixelPostManager* InPixelPostManager);
	~DrPixelPostObjDepthOfField();
	void InitializeTargets(ml::DrViewResizeState InState);
	void Update();
	void Render();
	void RenderDepthSample();
	void RenderDepthSelect();
	void RenderAutoFocus();
	void RenderDownscale();
	void RenderPass1();
	void RenderPass2();
	void RenderApply();

private:
	grlib::ColorTarget* DepthSampleTarget = nullptr;
	grlib::ColorTarget* DepthSelectTarget = nullptr;
	grlib::ColorTarget* DepthSelectCopyTarget = nullptr;
	grlib::ColorTarget* AutoFocusTarget = nullptr;
	grlib::ColorTarget* DownTarget = nullptr;
	grlib::ColorTarget* Pass1Targets = nullptr;
	grlib::ColorTarget* Pass2Target = nullptr;
	uint32 ScaleLevel = 0;
	float PixelScale = 1.0f;
	bool bAutoFocusReset = true;
};

MM_NAMESPACE_END()
