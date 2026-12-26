#pragma once

#include "gmk.h"

#include "ObjElevator.h"
#include "ObjList.h"

MM_NAMESPACE(gmk)

class ListElevator : public ObjList<gmk::ObjElevator, 'TVLE', 2>
{
public:
	explicit ListElevator(uint32 InFrameUpdateCount);
	virtual ~ListElevator() override;
};

MM_NAMESPACE_END()
