#include "GfPlayComWaitPlayerGimmickTutorial.h"

#include "GfFieldGimmickTutorial.h"
#include "GfGameManager.h"

GfPlayComWaitPlayerGimmickTutorial* GfPlayComWaitPlayerGimmickTutorial::Create()
{
	return mm::New<GfPlayComWaitPlayerGimmickTutorial>(MM_TAG_ALLOC(GfMem_Program));
}

GfPlayComWaitPlayerGimmickTutorial::GfPlayComWaitPlayerGimmickTutorial()
	: GfPlayCom(GfPlayComType_WaitPlayerGimmickTutorial, true)
{
}

void GfPlayComWaitPlayerGimmickTutorial::Start()
{
	Elapsed = 0.0f;
}

bool GfPlayComWaitPlayerGimmickTutorial::Update(const fw::UpdateInfo& InUpdateInfo, bool bInExiting)
{
	if (bInExiting)
	{
		return true;
	}

	Elapsed += InUpdateInfo.ElapsedGameTime;

	if (GfGameManager::IsGmkTutorialMoverOk())
	{
		GfFieldGimmickTutorial::SetTimedOut(false);

		return true;
	}

	if (Elapsed <= 3.0f)
	{
		return false;
	}

	GfFieldGimmickTutorial::SetTimedOut(true);

	return true;
}
