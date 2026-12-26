#include "DrMdoZSortObjSeam.h"

#include "DrMdoCtlSeamAll.h"

ml::DrMdoZSortObjSeam::DrMdoZSortObjSeam(ml::DrMdoCtlSeam* InController)
	: Controller(mm::BaseCast<ml::DrMdoCtlSeamAll>(InController))
{
}

void ml::DrMdoZSortObjSeam::RenderDepthPrepass()
{
	Controller->RenderDepthPrepass();
}

void ml::DrMdoZSortObjSeam::RenderThicknessFirst()
{
	Controller->RenderThickness(true);
}

void ml::DrMdoZSortObjSeam::RenderThicknessSecond()
{
	Controller->RenderThickness(false);
}

void ml::DrMdoZSortObjSeam::RenderOpacity()
{
	Controller->RenderOpacity();
}

void ml::DrMdoZSortObjSeam::RenderGBufferLast()
{
	Controller->RenderGBufferLast();
}

void ml::DrMdoZSortObjSeam::RenderRefraction()
{
	Controller->RenderRefraction();
}

void ml::DrMdoZSortObjSeam::RenderAlpha()
{
	Controller->RenderAlpha();
}

void ml::DrMdoZSortObjSeam::RenderSpAlpha()
{
	Controller->RenderSpAlpha();
}
