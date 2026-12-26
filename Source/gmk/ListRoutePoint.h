#pragma once

#include "gmk.h"

#include "ObjList.h"
#include "ObjRoutePoint.h"

MM_NAMESPACE(gmk)

class ListRoutePoint : public ObjList<gmk::ObjRoutePoint, 'TPTC', 2>
{
public:
	explicit ListRoutePoint(uint32 InFrameUpdateCount);
	virtual ~ListRoutePoint() override;
};

MM_NAMESPACE_END()
