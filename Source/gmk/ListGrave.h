#pragma once

#include "gmk.h"

#include "ObjGrave.h"
#include "ObjList.h"

MM_NAMESPACE(gmk)

class ListGrave : public ObjList<gmk::ObjGrave, 'VARG', 4>
{
public:
	explicit ListGrave(uint32 InFrameUpdateCount);
	virtual ~ListGrave() override;
};

MM_NAMESPACE_END()
