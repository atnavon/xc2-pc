#pragma once

#include "gmk.h"

#include "ObjBattleChallenge.h"
#include "ObjList.h"

MM_NAMESPACE(gmk)

class ListBattleChallenge : public ObjList<gmk::ObjBattleChallenge, 'LCTB', 2>
{
public:
	explicit ListBattleChallenge(uint32 InFrameUpdateCount);
	virtual ~ListBattleChallenge() override;
};

MM_NAMESPACE_END()
