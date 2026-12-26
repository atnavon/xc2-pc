#pragma once

#include "gmk.h"

#include "ObjList.h"
#include "ObjSquadLeader.h"

MM_NAMESPACE(gmk)

class ListSquadLeader : public ObjList<gmk::ObjSquadLeader, 'DLQS', 2>
{
public:
	explicit ListSquadLeader(uint32 InFrameUpdateCount);
	virtual ~ListSquadLeader() override;
};

MM_NAMESPACE_END()
