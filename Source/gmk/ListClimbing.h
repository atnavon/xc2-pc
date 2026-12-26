#pragma once

#include "gmk.h"

#include "ObjClimbing.h"
#include "ObjList.h"

MM_NAMESPACE(gmk)

class ListClimbing : public ObjList<gmk::ObjClimbing, 'BMLC', 2>
{
public:
	explicit ListClimbing(uint32 InFrameUpdateCount);
	virtual ~ListClimbing() override;
};

MM_NAMESPACE_END()
