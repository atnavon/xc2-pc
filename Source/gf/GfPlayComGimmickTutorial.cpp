#include "GfPlayComGimmickTutorial.h"

#include "GfDataFlags.h"
#include "GfFieldGimmickTutorial.h"
#include "GfFlags.h"
#include "GfGameManager.h"
#include "GfGameScene.h"

#include "gmk/Manager.h"
#include "gmk/ObjTutorial.h"

GfPlayComGimmickTutorial* GfPlayComGimmickTutorial::Create(const char* InScriptName, uint32 InId)
{
	return mm::New<GfPlayComGimmickTutorial>(MM_TAG_ALLOC(GfMem_Program), InScriptName, InId);
}

bool GfPlayComGimmickTutorial::IsActive()
{
	return ActiveCount > 0;
}

GfPlayComGimmickTutorial::GfPlayComGimmickTutorial(const char* InScriptName, uint32 InId)
	: GfPlayCom(GfPlayComType_GimmickTutorial, false)
{
	ScriptName = InScriptName;
	Id = InId;
	PlayerPauseHandle = GfGameScene::CreatePlayerPause();

	ActiveCount++;
}

GfPlayComGimmickTutorial::~GfPlayComGimmickTutorial()
{
	ActiveCount--;
}

void GfPlayComGimmickTutorial::Start()
{
	if (not GfFieldGimmickTutorial::IsTimeOut())
	{
		GfFieldGimmickTutorial::Create(ScriptName, Id);
	}
}

void GfPlayComGimmickTutorial::End()
{
	GfFieldGimmickTutorial::Dispose();
	GfGameScene::DestroyPlayerPause(PlayerPauseHandle);
}

bool GfPlayComGimmickTutorial::Update(const fw::UpdateInfo& InUpdateInfo, bool bInExiting)
{
	if (bInExiting or GfFieldGimmickTutorial::IsTimeOut())
	{
		GfFieldGimmickTutorial::Dispose();

		GfGameManager::SetGmkTutorialSequenceOk(false);
		GfGameManager::SetGmkTutorialMoverOk(false);

		gmk::Manager::Get().TraverseObj<gmk::ObjTutorial>([this](gmk::ObjTutorial* IterTutorialObj)
		{
			if (Id == IterTutorialObj->GetTutorialId() and mm::String::Equals(ScriptName, IterTutorialObj->GetScriptName()))
			{
				GfDataFlags::Set(GfFlag1_GmkTutorialStarted_Start, IterTutorialObj->GetId(), false);
			}

			return false;
		});

		return true;
	}

	if (GfFieldGimmickTutorial::IsEnd())
	{
		GfGameManager::SetGmkTutorialSequenceOk(false);
		GfGameManager::SetGmkTutorialMoverOk(false);

		return true;
	}

	return false;
}
