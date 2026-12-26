#pragma once

#include "ml.h"

#include "DrMdoZSortObj.h"

MM_NAMESPACE(ml)

class DrMdoZSortObjNomCloudBackAlpha : public DrMdoZSortObj
{
public:
	explicit DrMdoZSortObjNomCloudBackAlpha(ml::DrMdoCtlNom* InController);
	virtual void RenderAlpha() override;

private:
	ml::DrMdoCtlNom* Controller = nullptr;
};

MM_NAMESPACE_END()
