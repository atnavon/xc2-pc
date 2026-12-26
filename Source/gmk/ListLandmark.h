#pragma once

#include "gmk.h"

#include "ObjLandmark.h"
#include "ObjList.h"

MM_NAMESPACE(gmk)

class ListLandmark : public ObjList<gmk::ObjLandmark, 'KMDL', 2>
{
public:
	explicit ListLandmark(uint32 InFrameUpdateCount);
	virtual ~ListLandmark() override;
};

MM_NAMESPACE_END()
