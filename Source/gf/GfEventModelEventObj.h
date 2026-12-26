#pragma once

#include "gf.h"

#include "GfEventModel.h"

MM_NAMESPACE(gf)

class GfEventModelEventObj : public GfEventModel
{
public:
	static GfEventModelEventObj* Create(GfObjParamsEventObj& InParams);

	explicit GfEventModelEventObj(GfObjParamsEventObj& InParams);
	virtual ~GfEventModelEventObj() override;
};

MM_NAMESPACE_END()
