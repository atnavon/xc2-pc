#pragma once

#include "gmk.h"

#include "ObjList.h"
#include "ObjWarp.h"

MM_NAMESPACE(gmk)

class ListWarp : public ObjList<gmk::ObjWarp, 'PRAW', 1>
{
public:
	explicit ListWarp(uint32 InFrameUpdateCount);
	virtual ~ListWarp() override;
};

MM_NAMESPACE_END()
