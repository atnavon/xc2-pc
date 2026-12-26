#pragma once

#include "gmk.h"

#include "ObjJump.h"
#include "ObjList.h"

MM_NAMESPACE(gmk)

class ListJump : public ObjList<gmk::ObjJump, 'PMUJ', 3>
{
public:
	explicit ListJump(uint32 InFrameUpdateCount);
	virtual ~ListJump() override;
};

MM_NAMESPACE_END()
