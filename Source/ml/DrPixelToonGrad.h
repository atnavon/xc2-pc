#pragma once

#include "ml.h"

MM_NAMESPACE(ml)

class DrPixelToonGrad : public mm::NoCopy
{
public:
	explicit DrPixelToonGrad(ml::DrManager* InDrawManager);
	~DrPixelToonGrad();
	void Render();
	grlib::Texture* GetLightGradTexture();
	grlib::Texture* GetDarkGradTexture();

private:
	ml::DrManager* DrawManager = nullptr;
	bool bFirstRender = true;
	grlib::ColorTarget* LightGradTarget_Dbl[2] = {};
	grlib::ColorTarget* DarkGradTarget_Dbl[2] = {};
};

MM_NAMESPACE_END()
