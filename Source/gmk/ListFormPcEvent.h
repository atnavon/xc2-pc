#pragma once

#include "gmk.h"

#include "ObjFormPcEvent.h"
#include "ObjList.h"

MM_NAMESPACE(gmk)

class ListFormPcEvent : public ObjList<gmk::ObjFormPcEvent, 'CPRF', 3>
{
public:
	explicit ListFormPcEvent(uint32 InFrameUpdateCount);
	virtual ~ListFormPcEvent() override;
};

MM_NAMESPACE_END()
