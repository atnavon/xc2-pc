#pragma once

#include "ml.h"

#include "DrPixelPostObj.h"

MM_NAMESPACE(ml)

class DrPixelPostObjUnbranchToDepth : public ml::DrPixelPostObj
{
public:
	explicit DrPixelPostObjUnbranchToDepth(ml::DrManager* InDrawManager, ml::DrPixelManager* InPixelManager, ml::DrPixelPostManager* InPixelPostManager);
	void Render();
	void RenderMaterials();
	void Render(uint32 InScaleLevel);
};

MM_NAMESPACE_END()
