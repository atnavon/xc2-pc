#pragma once

#include "ml.h"

#include "DrPixelPostObj.h"

MM_NAMESPACE(ml)

class DrPixelPostObjMotionBlur : public ml::DrPixelPostObj
{
public:
	explicit DrPixelPostObjMotionBlur(ml::DrManager* InDrawManager, ml::DrPixelManager* InPixelManager, ml::DrPixelPostManager* InPixelPostManager);
	~DrPixelPostObjMotionBlur();
	void InitializeTargets(ml::DrViewResizeState InState);
	void Render();
	void RenderVelocity();
	void RenderGaussianBlur();
	void RenderMaxVelocity();
	void RenderMask();
	void RenderBlur();
	void RenderApply();

private:
	grlib::ColorTarget* VelocityTarget = nullptr;
	grlib::ColorTarget* VelocityTempTarget = nullptr;
	grlib::ColorTarget* MaxVelocityTempTarget = nullptr;
	grlib::ColorTarget* MaxVelocityTarget = nullptr;
	grlib::ColorTarget* MaskTarget = nullptr;
	grlib::ColorTarget* BlurTarget = nullptr;
	grlib::VertexBuffer* VertexBuffer_Dbl[2] = {};
	uint32 VertexBufferDblNow = 0;
};

MM_NAMESPACE_END()
