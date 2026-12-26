#pragma once

#include "gmk.h"

#include "ObjDmgSe.h"
#include "ObjList.h"

MM_NAMESPACE(gmk)

class ListDmgSe : public ObjList<gmk::ObjDmgSe, 'ESMD', 2>
{
public:
	explicit ListDmgSe(uint32 InFrameUpdateCount);
	virtual ~ListDmgSe() override;
};

MM_NAMESPACE_END()
