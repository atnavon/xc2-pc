#pragma once

#include "gmk.h"

#include "ObjBattleLock.h"
#include "ObjList.h"

MM_NAMESPACE(gmk)

class ListBattleLock : public ObjList<gmk::ObjBattleLock, 'CLTB', 3>
{
public:
	explicit ListBattleLock(uint32 InFrameUpdateCount);
	virtual ~ListBattleLock() override;
};

MM_NAMESPACE_END()
