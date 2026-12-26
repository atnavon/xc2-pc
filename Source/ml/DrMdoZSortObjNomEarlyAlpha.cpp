#include "DrMdoZSortObjNomEarlyAlpha.h"

#include "DrMdoCtlNom.h"

ml::DrMdoZSortObjNomEarlyAlpha::DrMdoZSortObjNomEarlyAlpha(ml::DrMdoCtlNom* InController)
	: Controller(InController)
{
}

void ml::DrMdoZSortObjNomEarlyAlpha::RenderAlpha()
{
	Controller->RenderEarlyAlpha();
}
