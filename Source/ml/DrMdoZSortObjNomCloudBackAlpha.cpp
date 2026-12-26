#include "DrMdoZSortObjNomCloudBackAlpha.h"

#include "DrMdoCtlNom.h"

ml::DrMdoZSortObjNomCloudBackAlpha::DrMdoZSortObjNomCloudBackAlpha(ml::DrMdoCtlNom* InController)
	: Controller(InController)
{
}

void ml::DrMdoZSortObjNomCloudBackAlpha::RenderAlpha()
{
	Controller->RenderCloudBackAlpha();
}
