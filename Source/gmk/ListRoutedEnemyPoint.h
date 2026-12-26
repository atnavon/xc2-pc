#pragma once

#include "gmk.h"

#include "ObjList.h"
#include "ObjRoutedEnemyPoint.h"

MM_NAMESPACE(gmk)

class ListRoutedEnemyPoint : public ObjList<gmk::ObjRoutedEnemyPoint, 'PRNE', 4>
{
public:
	explicit ListRoutedEnemyPoint(uint32 InFrameUpdateCount);
	virtual ~ListRoutedEnemyPoint() override;
};

MM_NAMESPACE_END()
