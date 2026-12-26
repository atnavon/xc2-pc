#pragma once

#include "gmk.h"

#include "ObjEffectLocator.h"
#include "ObjList.h"

MM_NAMESPACE(gmk)

class ListEffectLocator : public ObjList<gmk::ObjEffectLocator, 'CLFE', 1>
{
public:
	explicit ListEffectLocator(uint32 InFrameUpdateCount);
	virtual ~ListEffectLocator() override;
};

MM_NAMESPACE_END()
