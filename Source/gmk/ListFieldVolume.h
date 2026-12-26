#pragma once

#include "gmk.h"

#include "ObjFieldVolume.h"
#include "ObjList.h"

MM_NAMESPACE(gmk)

class ListFieldVolume : public ObjList<gmk::ObjFieldVolume, 'MLVF', 2>
{
public:
	explicit ListFieldVolume(uint32 InFrameUpdateCount);
	virtual ~ListFieldVolume() override;
};

MM_NAMESPACE_END()
