#pragma once

#include "ml.h"

#include "DrMdoZSortObj.h"

MM_NAMESPACE(ml)

class DrMdoZSortObjGrp : public DrMdoZSortObj
{
public:
	explicit DrMdoZSortObjGrp(ml::DrMdoCtlGrp* InController);
	virtual void SetupRender() override;
	virtual void RenderDepthPrepass() override;
	virtual void RenderThicknessFirst() override;
	virtual void RenderThicknessSecond() override;
	virtual void RenderOpacity() override;
	virtual void RenderGBufferLast() override;
	virtual void RenderRefraction() override;
	virtual void RenderAlpha() override;
	virtual void RenderSpAlpha() override;

private:
	ml::DrMdoCtlGrp* Controller = nullptr;
};

MM_NAMESPACE_END()
