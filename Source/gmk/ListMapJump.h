#pragma once

#include "gmk.h"

#include "ObjList.h"
#include "ObjMapJump.h"

MM_NAMESPACE(gmk)

class ListMapJump : public ObjList<gmk::ObjMapJump, 'PJPM', 2>
{
public:
	explicit ListMapJump(uint32 InFrameUpdateCount);
	virtual ~ListMapJump() override;
};

MM_NAMESPACE_END()
