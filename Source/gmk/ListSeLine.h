#pragma once

#include "gmk.h"

#include "ObjList.h"
#include "ObjSeLine.h"

MM_NAMESPACE(gmk)

class ListSeLine : public ObjList<gmk::ObjSeLine, 'NLES', 2>
{
public:
	explicit ListSeLine(uint32 InFrameUpdateCount);
	virtual ~ListSeLine() override;
};

MM_NAMESPACE_END()
