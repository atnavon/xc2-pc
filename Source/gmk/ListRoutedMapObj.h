#pragma once

#include "gmk.h"

#include "ObjList.h"
#include "ObjRoutedMapObj.h"

MM_NAMESPACE(gmk)

class ListRoutedMapObj : public ObjList<gmk::ObjRoutedMapObj, 'OPMR', 7>
{
public:
	explicit ListRoutedMapObj(uint32 InFrameUpdateCount);
	virtual ~ListRoutedMapObj() override;
};

MM_NAMESPACE_END()
