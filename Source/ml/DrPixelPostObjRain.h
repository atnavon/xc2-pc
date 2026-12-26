#pragma once

#include "ml.h"

#include "DrPixelPostObj.h"

MM_NAMESPACE(ml)

class DrPixelPostObjRain : public ml::DrPixelPostObj
{
public:
	explicit DrPixelPostObjRain(ml::DrManager* InDrawManager, ml::DrPixelManager* InPixelManager, ml::DrPixelPostManager* InPixelPostManager);
	~DrPixelPostObjRain();
	void Render();

private:
	float LayerOffsets[3] = { 0.0f, 0.1f, 0.2f };
};

MM_NAMESPACE_END()
