#pragma once

#include "gmk.h"

#include "ObjList.h"
#include "ObjSe.h"

MM_NAMESPACE(gmk)

class ListSe : public ObjList<gmk::ObjSe, 'EDNS', 2>
{
public:
	explicit ListSe(uint32 InFrameUpdateCount);
	virtual ~ListSe() override;
};

MM_NAMESPACE_END()
