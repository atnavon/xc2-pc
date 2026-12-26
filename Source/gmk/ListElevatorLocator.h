#pragma once

#include "gmk.h"

#include "ObjElevatorLocator.h"
#include "ObjList.h"

MM_NAMESPACE(gmk)

class ListElevatorLocator : public ObjList<gmk::ObjElevatorLocator, 'CLLE', 2>
{
public:
	explicit ListElevatorLocator(uint32 InFrameUpdateCount);
	virtual ~ListElevatorLocator() override;
};

MM_NAMESPACE_END()
