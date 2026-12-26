#pragma once

#include "gmk.h"

#include "ObjFormPc.h"
#include "ObjList.h"

MM_NAMESPACE(gmk)

class ListFormPc : public ObjList<gmk::ObjFormPc, 'CPRF', 3>
{
public:
	explicit ListFormPc(uint32 InFrameUpdateCount);
	virtual ~ListFormPc() override;
};

MM_NAMESPACE_END()
