#include "GfSmallComBattleTaskReset.h"

#include "GfQuestManager.h"
#include "GfReqSmallComManager.h"

GfSmallComHandle GfSmallComBattleTaskReset::Create()
{
	if (GfSmallComBattleTaskReset::GetPtr())
	{
		return GfSmallComHandle();
	}

	return GfReqSmallComManager::AddRequest(mm::New<GfSmallComBattleTaskReset>(MM_TAG_ALLOC(GfMem_Program)));
}

GfSmallComBattleTaskReset::GfSmallComBattleTaskReset()
	: GfSmallCom(GfSmallComType_BattleTaskReset)
{
}

bool GfSmallComBattleTaskReset::Update(const fw::UpdateInfo& InUpdateInfo)
{
	WaitFrameCount--;

	if (WaitFrameCount > 0)
	{
		return false;
	}

	GfQuestManager::ResetBattleTaskForBattleEnd();

	return true;
}
