#include "GfPlayComFieldSkillChallenge.h"

#include "GfFieldSkillChallenge.h"
#include "GfGameScene.h"

GfPlayComFieldSkill* GfPlayComFieldSkill::Create(GfFieldSkillChallenge* InChallenge, GfObjHandle InObjHandle)
{
	return mm::New<GfPlayComFieldSkill>(MM_TAG_ALLOC(GfMem_Program), InChallenge, InObjHandle);
}

GfPlayComFieldSkill::GfPlayComFieldSkill(GfFieldSkillChallenge* InChallenge, GfObjHandle InObjHandle)
	: GfPlayCom(GfPlayComType_FieldSkill, false)
{
	Challenge = InChallenge;
	ObjHandle = InObjHandle;
	PlayerPauseHandle = GfGameScene::CreatePlayerPause();
}

void GfPlayComFieldSkill::Start()
{
	Challenge->Start(ObjHandle);
}

void GfPlayComFieldSkill::End()
{
	Challenge->End();

	GfGameScene::DestroyPlayerPause(PlayerPauseHandle);
}

bool GfPlayComFieldSkill::Update(const fw::UpdateInfo& InUpdateInfo, bool bInExiting)
{
	if (bInExiting)
	{
		return Challenge->Cancel();
	}
	else
	{
		return Challenge->IsEnd();
	}
}
