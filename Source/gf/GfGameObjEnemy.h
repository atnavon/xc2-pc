#pragma once

#include "gf.h"

#include "GfSingleton.h"

#include "mm/InlineList.h"
#include "mm/InlineQueue.h"

MM_NAMESPACE(gf)

struct GfGameObjEnemyGenusInfo
{
	uint32 GenusId = 0;
	mm::InlineList<GfObjHandle, 64> ObjHandles;
};

struct GfGameObjEnemyPair
{
	GfObjHandle ObjHandle1;
	GfObjHandle ObjHandle2;
	bool bLineOfSight = false;
	uint16 SearchBoneIndex1 = NO_INDEX;
	uint16 SearchBoneIndex2 = NO_INDEX;
};

class GfGameObjEnemy : public GfSingleton<GfGameObjEnemy>
{
public:
	static void Update();
	static void EnterEnemyObj(GfObjHandle InObjHandle);
	static void LeaveEnemyObj(GfObjHandle InObjHandle);
	static bool IsGenusLink(GfObjHandle InObjHandle);

	GfGameObjEnemy();
	virtual ~GfGameObjEnemy() override;
	void CalcGenusLink(GfGameObjEnemyPair& InPair);

private:
	mm::InlineList<GfGameObjEnemyGenusInfo*, 64> GenusInfos;
	mm::InlineList<GfObjHandle, 256> SourceObjHandles;
	mm::InlineList<GfObjHandle, 256> LinkObjHandles;
	mm::InlineQueue<GfGameObjEnemyPair, 1024> EnemyPairs;
};

MM_NAMESPACE_END()
