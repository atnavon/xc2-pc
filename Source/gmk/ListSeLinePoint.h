#pragma once

#include "gmk.h"

#include "ObjList.h"
#include "ObjSeLinePoint.h"

MM_NAMESPACE(gmk)

class ListSeLinePoint : public ObjList<gmk::ObjSeLinePoint, 'TPLS', 1>
{
public:
	explicit ListSeLinePoint(uint32 InFrameUpdateCount);
	virtual ~ListSeLinePoint() override;
};

MM_NAMESPACE_END()
