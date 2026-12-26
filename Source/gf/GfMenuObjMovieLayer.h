#pragma once

#include "gf.h"

#include "GfMenuObj.h"

MM_NAMESPACE(gf)

class GfMenuObjMovieLayer : public GfMenuObj
{
public:
	static ui::ObjHandle CreateMovieLayer(uint32 InWidth, uint32 InHeight, uint32 InRenderIndex);

	explicit GfMenuObjMovieLayer(ui::ObjHandle InRootHandle);
	virtual ~GfMenuObjMovieLayer() override;
	virtual void Initialize() override;
	virtual void Finalize() override;

private:
};

MM_NAMESPACE_END()
