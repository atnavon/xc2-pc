#pragma once

#include "gmk.h"

#include "ObjList.h"
#include "ObjNpc.h"

MM_NAMESPACE(gmk)

class ListNpc : public ObjList<gmk::ObjNpc, 'CPN', 4>
{
public:
	explicit ListNpc(uint32 InFrameUpdateCount);
	virtual ~ListNpc() override;
};

MM_NAMESPACE_END()
