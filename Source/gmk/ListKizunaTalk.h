#pragma once

#include "gmk.h"

#include "ObjKizunaTalk.h"
#include "ObjList.h"

MM_NAMESPACE(gmk)

class ListKizunaTalk : public ObjList<gmk::ObjKizunaTalk, 'TNZK', 1>
{
public:
	explicit ListKizunaTalk(uint32 InFrameUpdateCount);
	virtual ~ListKizunaTalk() override;
};

MM_NAMESPACE_END()
