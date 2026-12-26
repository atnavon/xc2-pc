#include "DrMdoZSortObjNomLateAlpha.h"

#include "DrMdoCtlNom.h"

ml::DrMdoZSortObjNomLateAlpha::DrMdoZSortObjNomLateAlpha(ml::DrMdoCtlNom* InController)
	: Controller(InController)
{
}

void ml::DrMdoZSortObjNomLateAlpha::RenderAlpha()
{
	Controller->RenderLateAlpha();
}
