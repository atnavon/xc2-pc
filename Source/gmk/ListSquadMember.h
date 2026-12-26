#pragma once

#include "gmk.h"

#include "ObjList.h"
#include "ObjSquadMember.h"

MM_NAMESPACE(gmk)

class ListSquadMember : public ObjList<gmk::ObjSquadMember, 'BMQS', 1>
{
public:
	explicit ListSquadMember(uint32 InFrameUpdateCount);
	virtual ~ListSquadMember() override;
};

MM_NAMESPACE_END()
