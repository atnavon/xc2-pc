#pragma once

#include "gmk.h"

#include "ObjList.h"
#include "ObjMapObj.h"

MM_NAMESPACE(gmk)

class ListMapObj : public ObjList<gmk::ObjMapObj, 'OPAM', 3>
{
public:
	explicit ListMapObj(uint32 InFrameUpdateCount);
	virtual ~ListMapObj() override;
};

MM_NAMESPACE_END()
