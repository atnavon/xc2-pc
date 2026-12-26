#include "GfSmallComLevelUpDevelop.h"

#include "GfGameManager.h"
#include "GfGameUtil.h"
#include "GfReqSmallComManager.h"

GfSmallComHandle GfSmallComLevelUpDevelop::Create()
{
	return GfReqSmallComManager::AddRequestParallel(mm::New<GfSmallComLevelUpDevelop>(MM_TAG_ALLOC(GfMem_Program)));
}

GfSmallComLevelUpDevelop::GfSmallComLevelUpDevelop()
	: GfSmallCom(GfSmallComType_LevelUpDevelop)
{
}

bool GfSmallComLevelUpDevelop::Update(const fw::UpdateInfo& InUpdateInfo)
{
	if (not GfGameManager::IsControlFree())
	{
		return false;
	}

	GfGameUtil::ExecDevelopLevelUp();

	return true;
}
