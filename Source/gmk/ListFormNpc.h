#pragma once

#include "gmk.h"

#include "ObjFormNpc.h"
#include "ObjList.h"

MM_NAMESPACE(gmk)

class ListFormNpc : public ObjList<gmk::ObjFormNpc, 'PNRF', 2>
{
public:
	explicit ListFormNpc(uint32 InFrameUpdateCount);
	virtual ~ListFormNpc() override;
};

MM_NAMESPACE_END()
