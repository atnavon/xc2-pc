#pragma once

#include "gmk.h"

#include "ObjBlade.h"
#include "ObjList.h"

MM_NAMESPACE(gmk)

class ListBlade : public ObjList<gmk::ObjBlade, 'DALB', 4>
{
public:
	explicit ListBlade(uint32 InFrameUpdateCount);
	virtual ~ListBlade() override;
};

MM_NAMESPACE_END()
