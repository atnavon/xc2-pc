#pragma once

#include "gmk.h"

#include "ObjList.h"
#include "ObjRoutedNpc.h"

MM_NAMESPACE(gmk)

class ListRoutedNpc : public ObjList<gmk::ObjRoutedNpc, 'CPNR', 6>
{
public:
	explicit ListRoutedNpc(uint32 InFrameUpdateCount);
	virtual ~ListRoutedNpc() override;
};

MM_NAMESPACE_END()
