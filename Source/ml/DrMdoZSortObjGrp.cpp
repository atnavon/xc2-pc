#include "DrMdoZSortObjGrp.h"

#include "DrMdoCtlGrp.h"

ml::DrMdoZSortObjGrp::DrMdoZSortObjGrp(ml::DrMdoCtlGrp* InController)
	: Controller(InController)
{
}

void ml::DrMdoZSortObjGrp::SetupRender()
{
	Controller->SetupRender();
}

void ml::DrMdoZSortObjGrp::RenderDepthPrepass()
{
	Controller->RenderDepthPrepass();
}

void ml::DrMdoZSortObjGrp::RenderThicknessFirst()
{
	Controller->RenderThickness(true);
}

void ml::DrMdoZSortObjGrp::RenderThicknessSecond()
{
	Controller->RenderThickness(false);
}

void ml::DrMdoZSortObjGrp::RenderOpacity()
{
	Controller->RenderOpacity();
}

void ml::DrMdoZSortObjGrp::RenderGBufferLast()
{
	Controller->RenderGBufferLast();
}

void ml::DrMdoZSortObjGrp::RenderRefraction()
{
	Controller->RenderRefraction();
}

void ml::DrMdoZSortObjGrp::RenderAlpha()
{
	Controller->RenderAlpha();
}

void ml::DrMdoZSortObjGrp::RenderSpAlpha()
{
	Controller->RenderSpAlpha();
}
