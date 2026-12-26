#pragma once

#include "gmk.h"

#include "ObjDmgEffect.h"
#include "ObjList.h"

MM_NAMESPACE(gmk)

class ListDmgEffect : public ObjList<gmk::ObjDmgEffect, 'FEMD', 1>
{
public:
	explicit ListDmgEffect(uint32 InFrameUpdateCount);
	virtual ~ListDmgEffect() override;
};

MM_NAMESPACE_END()
