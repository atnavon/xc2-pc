#pragma once

#include "gmk.h"

#include "ObjList.h"
#include "ObjSalvageLocator.h"

MM_NAMESPACE(gmk)

class ListSalvageLocator : public ObjList<gmk::ObjSalvageLocator, 'CLLS', 1>
{
public:
	explicit ListSalvageLocator(uint32 InFrameUpdateCount);
	virtual ~ListSalvageLocator() override;
};

MM_NAMESPACE_END()
