#pragma once

#include "gf.h"

#include "GfEventModel.h"

MM_NAMESPACE(gf)

class GfEventModelNpc : public GfEventModel
{
public:
	static GfEventModelNpc* Create(GfObjParamsNpc& InParams);

	explicit GfEventModelNpc(GfObjParamsNpc& InParams);
	virtual ~GfEventModelNpc() override;
};

MM_NAMESPACE_END()
