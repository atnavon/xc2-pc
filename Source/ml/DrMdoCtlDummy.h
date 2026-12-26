#pragma once

#include "ml.h"

#include "DrMdoCtlObj.h"

MM_NAMESPACE(ml)

class DrMdoCtlDummy : public ml::DrMdoCtlObj
{
public:
	explicit DrMdoCtlDummy(const void* InBinData, ml::DrManager* InDrawManager, uint8 InViewIndex);
	virtual ~DrMdoCtlDummy() override;
};

MM_NAMESPACE_END()
