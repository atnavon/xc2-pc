#include "GfSmallComEnemyBookInBattle.h"

#include "GfDataEnemyBook.h"
#include "GfDataObjAcc.h"
#include "GfReqSmallComManager.h"

GfSmallComHandle GfSmallComEnemyBookInBattle::Create(GfObjHandle InObjHandle)
{
	return GfReqSmallComManager::AddRequestParallel(mm::New<GfSmallComEnemyBookInBattle>(MM_TAG_ALLOC(GfMem_Program), GfDataObjAcc(InObjHandle).GetId()));
}

GfSmallComEnemyBookInBattle::GfSmallComEnemyBookInBattle(uint32 InArrangeId)
	: GfSmallCom(GfSmallComType_EnemyBookInBattle)
{
	ArrangeId = InArrangeId;
}

bool GfSmallComEnemyBookInBattle::Update(const fw::UpdateInfo& InUpdateInfo)
{
	GfDataEnemyBook::SetAttackFlag(ArrangeId);

	return true;
}
