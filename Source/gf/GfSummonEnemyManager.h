#pragma once

#include "gf.h"

#include "GfSingleton.h"

#include "mm/InlineVector.h"

MM_NAMESPACE(gf)

class GfSummonEnemyManager : public GfSingleton<GfSummonEnemyManager>
{
public:
	static void Update(float InDeltaTime);
	static bool ExecAbsoluteSummon(GfObjHandle InObjHandle, float InRadius, uint32 InGenusId, uint32 InSummonIndex);
	static bool ExecRelativeSummon(GfObjHandle InParentObjHandle, uint32 InSummonId);
	static uint32 GetSummonCount();
	static GfRelativeSummonEnemy* GetSummon(uint32 InIndex);

	GfSummonEnemyManager();
	virtual ~GfSummonEnemyManager() override;

private:
	mm::InlineVector<GfRelativeSummonEnemy*, 40> Summons;
};

MM_NAMESPACE_END()
