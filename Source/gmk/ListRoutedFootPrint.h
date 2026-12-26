#pragma once

#include "gmk.h"

#include "ObjList.h"
#include "ObjRoutedFootPrint.h"

MM_NAMESPACE(gmk)

class ListRoutedFootPrint : public ObjList<gmk::ObjRoutedFootPrint, 'TPFR', 2>
{
public:
	explicit ListRoutedFootPrint(uint32 InFrameUpdateCount);
	virtual ~ListRoutedFootPrint() override;
};

MM_NAMESPACE_END()
