#pragma once

#include "ml.h"

MM_NAMESPACE(ml)

class DrPixelSkydome : public mm::NoCopy
{
public:
	explicit DrPixelSkydome(ml::DrManager* InDrawManager);
	~DrPixelSkydome();
	void Update();
	void Render();
	void RenderGodRay();
	void RenderAtmosphere();
	void RenderBackgroundColor(const mm::Col4& InColor);

private:
	ml::DrManager* DrawManager = nullptr;
	ml::DrOccQuery* GodRayOcclusionQuery = nullptr;
	float GodRayIntensity = 0.0f;
	float GodRayMaxIntensityFrameCounter = 0.0f;
};

MM_NAMESPACE_END()
