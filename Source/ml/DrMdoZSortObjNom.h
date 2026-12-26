#pragma once

#include "ml.h"

#include "DrMdoZSortObj.h"

MM_NAMESPACE(ml)

class DrMdoZSortObjNom : public DrMdoZSortObj
{
public:
	explicit DrMdoZSortObjNom(ml::DrMdoCtlNom* InController);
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
	ml::DrMdoCtlNom* Controller = nullptr;
};

MM_NAMESPACE_END()
