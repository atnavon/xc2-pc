#pragma once

#include "gmk.h"

#include "ObjAreaBgm.h"
#include "ObjList.h"

MM_NAMESPACE(gmk)

class ListAreaBgm : public ObjList<gmk::ObjAreaBgm, 'RAGB', 2>
{
public:
	explicit ListAreaBgm(uint32 InFrameUpdateCount);
	virtual ~ListAreaBgm() override;
};

MM_NAMESPACE_END()
