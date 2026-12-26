#pragma once

#include "gmk.h"

#include "ObjList.h"
#include "ObjRoutedFootPrintPoint.h"

MM_NAMESPACE(gmk)

class ListRoutedFootPrintPoint : public ObjList<gmk::ObjRoutedFootPrintPoint, 'PPFR', 1>
{
public:
	explicit ListRoutedFootPrintPoint(uint32 InFrameUpdateCount);
	virtual ~ListRoutedFootPrintPoint() override;
};

MM_NAMESPACE_END()
