#pragma once

#include "ml.h"

#include "DrMdoZSortObj.h"

MM_NAMESPACE(ml)

class DrMdoZSortObjSeam : public DrMdoZSortObj
{
public:
	explicit DrMdoZSortObjSeam(ml::DrMdoCtlSeam* InController);
	virtual void RenderDepthPrepass() override;
	virtual void RenderThicknessFirst() override;
	virtual void RenderThicknessSecond() override;
	virtual void RenderOpacity() override;
	virtual void RenderGBufferLast() override;
	virtual void RenderRefraction() override;
	virtual void RenderAlpha() override;
	virtual void RenderSpAlpha() override;

private:
	ml::DrMdoCtlSeamAll* Controller = nullptr;
};

MM_NAMESPACE_END()
