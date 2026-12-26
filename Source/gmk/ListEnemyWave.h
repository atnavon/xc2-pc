#pragma once

#include "gmk.h"

#include "ObjEnemyWave.h"
#include "ObjList.h"

MM_NAMESPACE(gmk)

class ListEnemyWave : public ObjList<gmk::ObjEnemyWave, 'WENE', 2>
{
public:
	explicit ListEnemyWave(uint32 InFrameUpdateCount);
	virtual ~ListEnemyWave() override;
	virtual void Dispose() override;
};

MM_NAMESPACE_END()
