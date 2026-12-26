#pragma once

#include "gmk.h"

#include "ObjList.h"
#include "ObjTrigger.h"

MM_NAMESPACE(gmk)

class ListTrigger : public ObjList<gmk::ObjTrigger, 'RGRT', 2>
{
public:
	explicit ListTrigger(uint32 InFrameUpdateCount);
	virtual ~ListTrigger() override;
};

MM_NAMESPACE_END()
