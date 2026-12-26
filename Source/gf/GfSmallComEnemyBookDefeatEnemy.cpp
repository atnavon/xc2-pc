#include "GfSmallComEnemyBookDefeatEnemy.h"

#include "GfDataEnemyBook.h"
#include "GfDataObjAcc.h"
#include "GfReqSmallComManager.h"

GfSmallComHandle GfSmallComEnemyBookDefeatEnemy::Create(GfObjHandle InObjHandle)
{
	return GfReqSmallComManager::AddRequestParallel(mm::New<GfSmallComEnemyBookDefeatEnemy>(MM_TAG_ALLOC(GfMem_Program), GfDataObjAcc(InObjHandle).GetId()));
}

GfSmallComEnemyBookDefeatEnemy::GfSmallComEnemyBookDefeatEnemy(uint32 InArrangeId)
	: GfSmallCom(GfSmallComType_EnemyBookDefeatEnemy)
{
	ArrangeId = InArrangeId;
}

bool GfSmallComEnemyBookDefeatEnemy::Update(const fw::UpdateInfo& InUpdateInfo)
{
	GfDataEnemyBook::IncDefeatCount(ArrangeId);

	return true;
}
