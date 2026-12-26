#pragma once

#include "ml.h"

#include "DrMdoZSortObj.h"

MM_NAMESPACE(ml)

class DrMdoZSortObjNomEarlyAlpha : public DrMdoZSortObj
{
public:
	explicit DrMdoZSortObjNomEarlyAlpha(ml::DrMdoCtlNom* InController);
	virtual void RenderAlpha() override;

private:
	ml::DrMdoCtlNom* Controller = nullptr;
};

MM_NAMESPACE_END()
