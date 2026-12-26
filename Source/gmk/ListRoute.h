#pragma once

#include "gmk.h"

#include "ObjList.h"
#include "ObjRoute.h"

MM_NAMESPACE(gmk)

class ListRoute : public ObjList<gmk::ObjRoute, 'VRUC', 5>
{
public:
	explicit ListRoute(uint32 InFrameUpdateCount);
	virtual ~ListRoute() override;
};

MM_NAMESPACE_END()
