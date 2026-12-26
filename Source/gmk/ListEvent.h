#pragma once

#include "gmk.h"

#include "ObjEvent.h"
#include "ObjList.h"

MM_NAMESPACE(gmk)

class ListEvent : public ObjList<gmk::ObjEvent, 'TNVE', 4>
{
public:
	explicit ListEvent(uint32 InFrameUpdateCount);
	virtual ~ListEvent() override;
};

MM_NAMESPACE_END()
