#pragma once

#include "gmk.h"

#include "ObjFormNpcEvent.h"
#include "ObjList.h"

MM_NAMESPACE(gmk)

class ListFormNpcEvent : public ObjList<gmk::ObjFormNpcEvent, 'PNRF', 2>
{
public:
	explicit ListFormNpcEvent(uint32 InFrameUpdateCount);
	virtual ~ListFormNpcEvent() override;
};

MM_NAMESPACE_END()
