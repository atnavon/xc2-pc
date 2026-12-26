#include "DrMdoZSortObjNom.h"

#include "DrMdoCtlNom.h"

ml::DrMdoZSortObjNom::DrMdoZSortObjNom(ml::DrMdoCtlNom* InController)
	: Controller(InController)
{
}

void ml::DrMdoZSortObjNom::SetupRender()
{
	Controller->SetupRender();
}

void ml::DrMdoZSortObjNom::RenderDepthPrepass()
{
	Controller->RenderDepthPrepass();
}

void ml::DrMdoZSortObjNom::RenderThicknessFirst()
{
	Controller->RenderThickness(true);
}

void ml::DrMdoZSortObjNom::RenderThicknessSecond()
{
	Controller->RenderThickness(false);
}

void ml::DrMdoZSortObjNom::RenderOpacity()
{
	Controller->RenderOpacity();
}

void ml::DrMdoZSortObjNom::RenderGBufferLast()
{
	Controller->RenderGBufferLast();
}

void ml::DrMdoZSortObjNom::RenderRefraction()
{
	Controller->RenderRefraction();
}

void ml::DrMdoZSortObjNom::RenderAlpha()
{
	Controller->RenderAlpha();
}

void ml::DrMdoZSortObjNom::RenderSpAlpha()
{
	Controller->RenderSpAlpha();
}
