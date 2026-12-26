#pragma once

#include "gmk.h"

#include "ObjDoor.h"
#include "ObjList.h"

MM_NAMESPACE(gmk)

class ListDoor : public ObjList<gmk::ObjDoor, 'ROOD', 2>
{
public:
	explicit ListDoor(uint32 InFrameUpdateCount);
	virtual ~ListDoor() override;
};

MM_NAMESPACE_END()
