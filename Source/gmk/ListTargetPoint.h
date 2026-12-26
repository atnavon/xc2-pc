#pragma once

#include "gmk.h"

#include "ObjList.h"
#include "ObjTargetPoint.h"

MM_NAMESPACE(gmk)

class ListTargetPoint : public ObjList<gmk::ObjTargetPoint, 'TPGT', 1>
{
public:
	explicit ListTargetPoint(uint32 InFrameUpdateCount);
	virtual ~ListTargetPoint() override;
};

MM_NAMESPACE_END()
