#pragma once

#include "gmk.h"

#include "ObjDmgGimmick.h"
#include "ObjList.h"

MM_NAMESPACE(gmk)

class ListDmgGimmick : public ObjList<gmk::ObjDmgGimmick, 'MGMD', 1>
{
public:
	explicit ListDmgGimmick(uint32 InFrameUpdateCount);
	virtual ~ListDmgGimmick() override;
};

MM_NAMESPACE_END()
