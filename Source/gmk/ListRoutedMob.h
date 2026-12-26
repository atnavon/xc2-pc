#pragma once

#include "gmk.h"

#include "ObjList.h"
#include "ObjRoutedMob.h"

MM_NAMESPACE(gmk)

class ListRoutedMob : public ObjList<gmk::ObjRoutedMob, 'BOMR', 6>
{
public:
	explicit ListRoutedMob(uint32 InFrameUpdateCount);
	virtual ~ListRoutedMob() override;
};

MM_NAMESPACE_END()
