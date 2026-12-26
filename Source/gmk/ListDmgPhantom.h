#pragma once

#include "gmk.h"

#include "ObjDmgPhantom.h"
#include "ObjList.h"

MM_NAMESPACE(gmk)

class ListDmgPhantom : public ObjList<gmk::ObjDmgPhantom, 'HPMD', 2>
{
public:
	explicit ListDmgPhantom(uint32 InFrameUpdateCount);
	virtual ~ListDmgPhantom() override;
};

MM_NAMESPACE_END()
