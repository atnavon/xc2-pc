#pragma once

#include "gmk.h"

#include "ObjList.h"
#include "ObjPrecious.h"

MM_NAMESPACE(gmk)

class ListPrecious : public ObjList<gmk::ObjPrecious, 'SCRP', 2>
{
public:
	explicit ListPrecious(uint32 InFrameUpdateCount);
	virtual ~ListPrecious() override;
};

MM_NAMESPACE_END()
