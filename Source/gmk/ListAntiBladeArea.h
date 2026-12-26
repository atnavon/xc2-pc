#pragma once

#include "gmk.h"

#include "ObjAntiBladeArea.h"
#include "ObjList.h"

MM_NAMESPACE(gmk)

class ListAntiBladeArea : public ObjList<gmk::ObjAntiBladeArea, 'ALBA', 2>
{
public:
	explicit ListAntiBladeArea(uint32 InFrameUpdateCount);
	virtual ~ListAntiBladeArea() override;
};

MM_NAMESPACE_END()
