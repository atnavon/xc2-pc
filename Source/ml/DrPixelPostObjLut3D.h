#pragma once

#include "ml.h"

#include "DrPixelPostObj.h"

MM_NAMESPACE(ml)

class DrPixelPostObjLut3D : public ml::DrPixelPostObj
{
public:
	explicit DrPixelPostObjLut3D(ml::DrManager* InDrawManager, ml::DrPixelManager* InPixelManager, ml::DrPixelPostManager* InPixelPostManager);
	~DrPixelPostObjLut3D();
	void RenderUpdate();
	void RenderApply(bool bInUpscale, bool bInSRGB);

private:
	static constexpr uint32 LUT_SIZE = 16;
	static constexpr float HDR_SCENE_PEAK_RATIO = 16.0f;

	grlib::ColorTarget* NearVolumeTarget = nullptr;
	grlib::ColorTarget* FarVolumeTarget = nullptr;
};

MM_NAMESPACE_END()
