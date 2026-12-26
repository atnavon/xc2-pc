#pragma once

#include "cloud.h"

#include "grlib/Buffer2.h"
#include "grlib/ColorTarget.h"

MM_NAMESPACE(cloud)

class SkyManager : public mm::NoCopy
{
public:
	SkyManager();
	~SkyManager();
	void Update();
	void Render();
	void UpdateModelUniform();
	void UpdateColorUniform();
	void UpdateDetailUniform();
	void RenderDetail();
	void RenderBuffer();
	void RenderOutput();

private:
	grlib::Buffer2 ModelUniformBlock;
	grlib::Buffer2 ColorUniformBlock;
	grlib::Buffer2 DetailUniformBlock;
	grlib::ColorTarget DetailTarget;
	float CurDetailFrequency = 1.0f;
	bool bSkipAdjust = true;
	bool bClearDetailTarget = true;
	mm::Vec3 DetailScrollPos = mm::Vec3::Zero;
	mm::Vec3 ScrollPos = mm::Vec3::Zero;
	uint16 DetailTargetSize = NO_INDEX;
};

MM_NAMESPACE_END()
