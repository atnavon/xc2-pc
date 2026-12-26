#pragma once

#include "gmk.h"

#include "ObjCollection.h"
#include "ObjList.h"

MM_NAMESPACE(gmk)

class ListCollection : public ObjList<gmk::ObjCollection, 'TCLC', 5>
{
public:
	explicit ListCollection(uint32 InFrameUpdateCount);
	virtual ~ListCollection() override;
};

MM_NAMESPACE_END()
