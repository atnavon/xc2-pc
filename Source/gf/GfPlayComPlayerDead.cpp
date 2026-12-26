#include "GfPlayComPlayerDead.h"

#include "GfDataMap.h"
#include "GfDataObjAcc.h"
#include "GfEventManager.h"
#include "GfFieldManager.h"
#include "GfFieldWeather.h"
#include "GfGameFallDeadCamera.h"
#include "GfGameManager.h"
#include "GfGameParty.h"
#include "GfGameScene.h"
#include "GfGameUtil.h"
#include "GfMessage.h"
#include "GfQuestManager.h"
#include "GfReqCommand.h"
#include "GfSmallComCharDead.h"
#include "GfSmallComFieldVoice.h"
#include "GfVoiceUtil.h"

GfPlayComPlayerDead* GfPlayComPlayerDead::Create(GfDeadType InDeadType)
{
	return mm::New<GfPlayComPlayerDead>(MM_TAG_ALLOC(GfMem_Program), InDeadType);
}

void GfPlayComPlayerDead::SetEventCancel()
{
	if (not This)
	{
		return;
	}

	This->bEventCancel = true;
}

bool GfPlayComPlayerDead::ReplaceDeadType(GfDeadType InDeadType)
{
	if (not This)
	{
		return false;
	}

	if (InDeadType != GfDeadType_FallOut)
	{
		return false;
	}

	if (This->DeadType == GfDeadType_FallOut or This->bMapJumpStarted)
	{
		return false;
	}

	This->SetupForFallOut();

	return true;
}

bool GfPlayComPlayerDead::IsDead()
{
	if (not This)
	{
		return false;
	}

	return This->bDead;
}

GfPlayComPlayerDead::GfPlayComPlayerDead(GfDeadType InDeadType)
	: GfPlayCom(GfPlayComType_PlayerDead, false)
{
	DeadType = InDeadType;

	GfGameScene::SetDeadType(InDeadType);
}

void GfPlayComPlayerDead::Start()
{
	GfEventManager::AddListener(this);

	WaitDuration = 3.0f;

	if (DeadType == GfDeadType_FallOut)
	{
		SetupForFallOut();

		GfSmallComFieldVoice::CreateFallDead(GfGameManager::GetPartyLeader());
	}
}

void GfPlayComPlayerDead::End()
{
	GfGameScene::SetDeadType(GfDeadType_None);

	if (FallDeadCamera)
	{
		FallDeadCamera->Pop(0);

		mm::SafeRelease(FallDeadCamera);
	}

	GfGameParty::SetPartyGauge(0);
	GfEventManager::RemoveListener(this);
}

bool GfPlayComPlayerDead::Update(const fw::UpdateInfo& InUpdateInfo, bool bInExiting)
{
	if (bInExiting)
	{
		return true;
	}

	if (bMapJumpStarted)
	{
		if (not bMapJumpCompleted)
		{
			return false;
		}

		GfSmallComFieldVoice::CreateRestart(DeadType == GfDeadType_Battle ? GfFieldVoiceType_RestartGameOver : GfFieldVoiceType_Restart);

		return true;
	}
	else
	{
		WaitElapsed += InUpdateInfo.ElapsedGameTime;

		if (WaitElapsed < WaitDuration)
		{
			if (This->bEventCancel)
			{
				return true;
			}

			return false;
		}

		if (GfGameManager::IsPlayEnemyVoice() or GfGameManager::IsPlayPartyMemberVoice())
		{
			if (This->bEventCancel)
			{
				return true;
			}

			VoiceWaitRemaining -= InUpdateInfo.ElapsedGameTime;

			if (VoiceWaitRemaining > 0.0f)
			{
				return false;
			}
		}

		GfQuestManager::ResetBattleTaskForPlayerDead();

		GfMapJumpParams MapJumpParams;

		MapJumpParams.Type = GfMapJumpType_PlayerDead;
		MapJumpParams.MapJumpId = GfFieldManager::GetLandmarkMapJumpId();
		MapJumpParams.bLandmarkSpawn = true;

		if (not GfGameUtil::IsEnableSkipTravel(MapJumpParams.MapJumpId))
		{
			if (GfFieldWeather::GetCloudSea(GfDataMap::GetMapId(GfFieldManager::GetLandmarkMapJumpId())) == GfCloudSeaType_High)
			{
				GfDataMap::SetCloudSeaType(GfGameManager::GetMapId(), GfCloudSeaType_Low);
				GfFieldWeather::SetCloudSea(GfCloudSeaType_Low);
			}
		}

		GfReqCommand::ReqMapJump(MapJumpParams);

		bMapJumpStarted = true;

		return false;
	}
}

void GfPlayComPlayerDead::IGfEvent_MapJump(GfEventType InType, const GfMapJumpEventParams& InParams)
{
	switch (InType)
	{
		case GfEventType_MapJumpFadeIn:
			bMapJumpCompleted = true;
			break;
		case GfEventType_MapJumpBeforeCreate:
			bDead = false;
			break;
	}
}

void GfPlayComPlayerDead::SetupForFallOut()
{
	DeadType = GfDeadType_FallOut;
	FallDeadCamera <<= mm::New<GfGameFallDeadCamera>(MM_TAG_ALLOC(GfMem_Program));
	FallDeadCamera->Push(0);

	GfMsgObjNotifyDead NotifyDeadMsg;

	NotifyDeadMsg.Type = DeadType;

	GfSmallComCharDead::Create(GfGameManager::GetPartyLeader(), NotifyDeadMsg);
}
