#pragma once

#include "ml.h"

#include "DrMdoZSortObj.h"

MM_NAMESPACE(ml)

class DrMdoZSortObjSeamEnv : public DrMdoZSortObj
{
public:
	explicit DrMdoZSortObjSeamEnv(ml::DrMdoCtlSeam* InController);
	virtual void RenderOpacity() override;
	virtual void RenderGBufferLast() override;
	virtual void RenderRefraction() override;
	virtual void RenderAlpha() override;
	virtual void RenderSpAlpha() override;

private:
	ml::DrMdoCtlSeamAll* Controller = nullptr;
};

MM_NAMESPACE_END()
