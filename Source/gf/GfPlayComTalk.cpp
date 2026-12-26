#include "GfPlayComTalk.h"

#include "GfGameAchievement.h"
#include "GfGameEvent.h"
#include "GfGameManager.h"
#include "GfGameScene.h"
#include "GfManager.h"
#include "GfObjSetupNpc.h"
#include "GfObjUtil.h"
#include "GfQuestManager.h"
#include "GfQuestUtil.h"

GfPlayComTalk* GfPlayComTalk::Create(const GfTalkParams& InParams)
{
	return mm::New<GfPlayComTalk>(MM_TAG_ALLOC(GfMem_Program), InParams);
}

uint32 GfPlayComTalk::GetQuestTargetNpc(uint32 InTaskIndex)
{
	if (QuestTargetTaskIndex == InTaskIndex)
	{
		return QuestTargetNpcId;
	}

	return 0;
}

GfPlayComTalk::GfPlayComTalk(const GfTalkParams& InParams)
	: GfPlayCom(GfPlayComType_Talk, false)
{
	Params = InParams;
	NpcId = InParams.NpcId;
	PlayerPauseHandle = GfGameScene::CreatePlayerPause();
	MapId = GfGameManager::GetMapId();
	QuestTargetNpcId = 0;
	QuestTargetTaskIndex = 0;
}

void GfPlayComTalk::Start()
{
	PrevLastOrderQuestHandle = GfQuestManager::GetLastOrderQuest();

	GfGameTalk::Play(Params);

	if (GfObjSetupNpc* ObjSetup = GfObjUtil::GetSetupNpc(Params.NpcObjHandle))
	{
		NpcId = ObjSetup->Id;

		if (NpcId)
		{
			GfGameAchievement::CheckTalk(NpcId, Params.NpcObjHandle);

			uint32 TaskIndex = GfQuestUtil::GetTalkNpcTaskIndex(GfQuestManager::GetProgressCurrentQuest(), MapId, NpcId);

			if (TaskIndex != NO_INDEX)
			{
				QuestTargetNpcId = NpcId;
				QuestTargetTaskIndex = TaskIndex;
			}
		}
	}
}

void GfPlayComTalk::End()
{
	GfGameScene::DestroyPlayerPause(PlayerPauseHandle);

	if (not GfGameEvent::IsCancel())
	{
		GfQuestHandle LastOrderQuestHandle = GfQuestManager::GetLastOrderQuest();
		GfQuestHandle NewQuestHandle;

		if (LastOrderQuestHandle != PrevLastOrderQuestHandle)
		{
			NewQuestHandle = LastOrderQuestHandle;
		}

		GfQuestUtil::FinishTalkNpc(MapId, NpcId, NewQuestHandle);
	}

	QuestTargetNpcId = 0;
	QuestTargetTaskIndex = 0;
}

bool GfPlayComTalk::Update(const fw::UpdateInfo& InUpdateInfo, bool bInExiting)
{
	if (bInExiting)
	{
		GfGameTalk::End();
	}
	else
	{
		if (GfGameTalk::IsPlaying())
		{
			return false;
		}
	}

	return true;
}
