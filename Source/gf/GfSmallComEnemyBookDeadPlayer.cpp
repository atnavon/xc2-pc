#include "GfSmallComEnemyBookDeadPlayer.h"

#include "GfDataEnemyBook.h"
#include "GfDataObjAcc.h"
#include "GfReqSmallComManager.h"

GfSmallComHandle GfSmallComEnemyBookDeadPlayer::Create(GfObjHandle InObjHandle)
{
	return GfReqSmallComManager::AddRequestParallel(mm::New<GfSmallComEnemyBookDeadPlayer>(MM_TAG_ALLOC(GfMem_Program), GfDataObjAcc(InObjHandle).GetId()));
}

GfSmallComEnemyBookDeadPlayer::GfSmallComEnemyBookDeadPlayer(uint32 InArrangeId)
	: GfSmallCom(GfSmallComType_EnemyBookDeadPlayer)
{
	ArrangeId = InArrangeId;
}

bool GfSmallComEnemyBookDeadPlayer::Update(const fw::UpdateInfo& InUpdateInfo)
{
	GfDataEnemyBook::IncDeadCount(ArrangeId);

	return true;
}
