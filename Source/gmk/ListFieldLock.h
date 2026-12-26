#pragma once

#include "gmk.h"

#include "ObjFieldLock.h"
#include "ObjList.h"

MM_NAMESPACE(gmk)

class ListFieldLock : public ObjList<gmk::ObjFieldLock, 'CLDF', 2>
{
public:
	explicit ListFieldLock(uint32 InFrameUpdateCount);
	virtual ~ListFieldLock() override;
};

MM_NAMESPACE_END()
