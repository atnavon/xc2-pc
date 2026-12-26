#include "GfSmallComEnemyBookBossTime.h"

#include "GfDataObjAcc.h"
#include "GfGameManager.h"
#include "GfGameUtil.h"
#include "GfReqSmallComManager.h"

GfSmallComHandle GfSmallComEnemyBookBossTime::Create(GfObjHandle InObjHandle, uint32 InTime)
{
	return GfReqSmallComManager::AddRequestParallel(mm::New<GfSmallComEnemyBookBossTime>(MM_TAG_ALLOC(GfMem_Program), GfDataObjAcc(InObjHandle).GetId(), InTime));
}

GfSmallComEnemyBookBossTime::GfSmallComEnemyBookBossTime(uint32 InArrangeId, uint32 InTime)
	: GfSmallCom(GfSmallComType_EnemyBookBossTime)
{
	ArrangeId = InArrangeId;
	Time = InTime;
}

bool GfSmallComEnemyBookBossTime::Update(const fw::UpdateInfo& InUpdateInfo)
{
	GfGameUtil::SetClearNamedTime(ArrangeId, Time, GfGameManager::GetBattleDifficulty());

	return true;
}
