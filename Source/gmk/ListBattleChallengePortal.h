#pragma once

#include "gmk.h"

#include "ObjBattleChallengePortal.h"
#include "ObjList.h"

MM_NAMESPACE(gmk)

class ListBattleChallengePortal : public ObjList<gmk::ObjBattleChallengePortal, 'PRCB', 3>
{
public:
	explicit ListBattleChallengePortal(uint32 InFrameUpdateCount);
	virtual ~ListBattleChallengePortal() override;
};

MM_NAMESPACE_END()
