#pragma once

#include "gmk.h"

#include "ObjBattleChallengeReward.h"
#include "ObjList.h"

MM_NAMESPACE(gmk)

class ListBattleChallengeReward : public ObjList<gmk::ObjBattleChallengeReward, 'WRCB', 3>
{
public:
	explicit ListBattleChallengeReward(uint32 InFrameUpdateCount);
	virtual ~ListBattleChallengeReward() override;
};

MM_NAMESPACE_END()
