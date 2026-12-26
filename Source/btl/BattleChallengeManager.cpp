#include "BattleChallengeManager.h"

#include "BalanceAccess.h"
#include "BattleGlobal.h"
#include "BladeChangeManager.h"
#include "ChainAttackManager.h"
#include "CharacterManager.h"
#include "CharacterParameter.h"
#include "DataManager.h"
#include "TalkManager.h"
#include "UIManager.h"
#include "Utility.h"

#include "fw/PadManager.h"

#include "gf/GfBdat_BTL_ChBtl.h"
#include "gf/GfBdat_BTL_ChBtlScore.h"
#include "gf/GfFieldObjDropItem.h"
#include "gf/GfGameArena.h"
#include "gf/GfGameManager.h"
#include "gf/GfGameUtil.h"
#include "gf/GfMenuCommon.h"
#include "gf/GfMenuManager.h"
#include "gf/GfMenuObjBattleChallengeTelop.h"
#include "gf/GfMenuObjBattleTime.h"
#include "gf/GfMenuObjSalvage.h"
#include "gf/GfMenuReference.h"
#include "gf/GfSmallComAddEtherCube.h"
#include "gf/GfSmallComAddScore.h"
#include "gf/GfSmallComBattleArena.h"
#include "gf/GfSmallComBattleArenaJingle.h"

#include "gmk/ObjBattleChallenge.h"

enum State : uint8
{
	State_None,
	State_Start,
	State_StartWaitFade,
	State_StartWaitBattle,
	State_Battle_START,
	State_Battle,
	State_Interval_START,
	State_Interval,
	State_IntervalWaitRevive,
	State_IntervalReady,
	State_IntervalContinue,
	State_Result_START,
	State_ResultFailStart,
	State_ResultFailWait,
	State_ResultFailTutorial,
	State_ResultFailDialog,
	State_ResultFailWaitDialog,
	State_ResultFail,
	State_ResultWinStart,
	State_ResultWinTutorial,
	State_ResultWinWait,
	State_ResultWinWalk,
	State_ResultWin,
	State_Exit_START,
	State_ExitRetry,
	State_Exit,
};

void btl::BattleChallengeManager::PreUpdate(const fw::UpdateInfo& InUpdateInfo)
{
	if (This->State == State_None)
	{
		return;
	}

	if (UpdateWaveData())
	{
		if (This->WaveIndex > 1)
		{
			btl::BattleGlobal::Tutorial(btl::TutorialType_BattleChallengeNextWave);
		}

		btl::CharacterManager::NotifyChallengeNextWave();
	}

	This->ChallengeId = GfGameArena::GetMenuInfo().ChallengeId;
	This->ChallengeType = GfGameArena::GetMenuInfo().Type;
}

void btl::BattleChallengeManager::Update(const fw::UpdateInfo& InUpdateInfo)
{
	uint8 NewState = This->State;
	bool bSuspend = false;
	bool bOperate = true;

	switch (This->State)
	{
		case State_Start:
		{
			ResetPlayerAttackData();

			GfMenuObjBattleTime::OpenFromBattleChallenge();

			This->ChallengeTime = 0.0f;
			This->bTimeUp = false;
			This->bFailed = false;

			bOperate = false;
			NewState = State_StartWaitFade;

			break;
		}
		case State_StartWaitFade:
		{
			This->ChallengeTime = 0.0f;
			This->bTimeUp = false;
			This->bFailed = false;

			bOperate = false;

			if (not GfGameManager::IsFadeClear())
			{
				break;
			}

			NewState = State_StartWaitBattle;

			break;
		}
		case State_StartWaitBattle:
		{
			This->ChallengeTime = 0.0f;
			This->bTimeUp = false;
			This->bFailed = false;

			bOperate = false;

			if (not GfGameArena::IsBattleExec())
			{
				break;
			}

			NewState = State_Battle;

			break;
		}
		case State_Battle:
		{
			if (CheckChallengeFailure())
			{
				NewState = State_ResultFailStart;
			}
			else if (This->ChallengeType == GfArenaChallengeType_ThirdParty)
			{
				if (GfGameArena::GetMenuInfo().Score >= BTL_ChBtl_NeedDefeat(This->ChallengeId))
				{
					NewState = State_ResultWinStart;
				}
			}
			else if (This->ChallengeType == GfArenaChallengeType_LevelUp)
			{
				if (not btl::CharacterManager::IsExistBattleChallengeEnemy())
				{
					NewState = State_ResultWinStart;
				}
			}
			else
			{
				if (not btl::CharacterManager::IsExistBattleChallengeEnemy())
				{
					if (IsWaveFinished())
					{
						NewState = State_ResultWinStart;
					}
					else
					{
						NewState = State_Interval;
					}
				}
			}

			break;
		}
		case State_Interval:
		{
			if (CheckChallengeFailure())
			{
				NewState = State_ResultFailStart;
			}
			else
			{
				bSuspend = true;
				NewState = State_IntervalWaitRevive;
			}

			break;
		}
		case State_IntervalWaitRevive:
		{
			bSuspend = true;

			if (CheckChallengeFailure())
			{
				NewState = State_ResultFailStart;
			}
			else
			{
				if (This->ElapsedRealTime < 10.0f)
				{
					if (btl::CharacterManager::GetCharacterCount(GfObjHandle(), btl::CharacterListMode_Player, btl::CharacterListSkipFlag_Alive) > 0)
					{
						break;
					}
				}

				NewState = State_IntervalReady;
			}

			break;
		}
		case State_IntervalReady:
		{
			bSuspend = true;

			if (CheckChallengeFailure())
			{
				NewState = State_ResultFailStart;
			}
			else
			{
				NewState = State_IntervalContinue;
			}

			break;
		}
		case State_IntervalContinue:
		{
			if (CheckChallengeFailure())
			{
				NewState = State_ResultFailStart;
			}
			else if (btl::CharacterManager::IsExistBattleEnemy())
			{
				NewState = State_Battle;
			}
			else if (IsWaveFinished() and This->ElapsedRealTime >= 5.0f)
			{
				NewState = State_ResultWinStart;
			}

			break;
		}
		case State_ResultFailStart:
		{
			bOperate = false;

			if (not IsEnableResultProgress())
			{
				break;
			}

			CreateTelop(false);

			GfSmallComBattleArenaJingle::Create(GfBgmId_LoseJingle, 1.0f, 0.2f);

			DropLoseEtherCube();

			GfSmallComBattleArena::CreateLoseStart();

			NewState = State_ResultFailWait;

			break;
		}
		case State_ResultFailWait:
		{
			bOperate = false;

			if (not IsEnableResultProgress())
			{
				break;
			}

			if (This->ElapsedRealTime < 2.5f)
			{
				break;
			}

			if (This->ElapsedRealTime <= 3.5 and This->TelopCallContext)
			{
				break;
			}

			if (This->TelopCallContext)
			{
				mm::SafeRelease(This->TelopCallContext);
			}

			NewState = State_ResultFailTutorial;

			break;
		}
		case State_ResultFailTutorial:
		{
			bOperate = false;

			if (not IsEnableResultProgress())
			{
				break;
			}

			btl::BattleGlobal::Tutorial(btl::TutorialType_BattleChallengeLose);

			NewState = State_ResultFailDialog;

			break;
		}
		case State_ResultFailDialog:
		{
			bOperate = false;

			if (not IsEnableResultProgress())
			{
				break;
			}

			if (btl::BattleGlobal::IsTutorialMenu())
			{
				break;
			}

			if (btl::UIManager::IsTutorialUI())
			{
				break;
			}

			if (This->FailType != btl::BattleChallengeFailType_None)
			{
				NewState = State_ResultFail;
			}
			else
			{
				btl::TalkManager::PlayNarrationVoice(btl::TalkNarrationType_BattleChallenge, 3, 0);

				GfMenuManager::OpenCommonWindow(GfMenuCommonWindowId_BattleChallengeRetry);

				NewState = State_ResultFailWaitDialog;
			}

			break;
		}
		case State_ResultFailWaitDialog:
		{
			bOperate = false;

			if (GfMenuManager::IsOpenCommonWindow())
			{
				break;
			}

			if (GfMenuManager::GetCommonWindowResult() != 0)
			{
				This->FailType = btl::BattleChallengeFailType_Lose;
			}
			else
			{
				This->FailType = btl::BattleChallengeFailType_Retry;
			}

			NewState = State_ResultFail;

			[[fallthrough]];
		}
		case State_ResultFail:
		{
			bOperate = false;

			if (not IsEnableResultProgress())
			{
				break;
			}

			if (not btl::Utility::IsEnableEventStart())
			{
				break;
			}

			GfMenuObjBattleTime::CloseAll();

			if (This->FailType == btl::BattleChallengeFailType_GiveUp)
			{
				GfSmallComBattleArena::CreateGiveUp();

				NewState = State_Exit;
			}
			else if (This->FailType == btl::BattleChallengeFailType_Retry)
			{
				GfSmallComBattleArena::CreateRetry();

				NewState = State_ExitRetry;
			}
			else
			{
				GfSmallComBattleArena::CreateLose();

				NewState = State_Exit;
			}

			break;
		}
		case State_ResultWinStart:
		{
			uint32 ClearTime = mm::Math::Min(This->ChallengeTime, btl::CLEAR_TIME_MAX);

			GfMenuObjSalvage::SetBattleChallengeNewRecord(ClearTime < GfGameArena::GetMenuInfo().RecordClearTime);
			GfGameUtil::ApplyClearTimeForArena(ClearTime);

			NewState = State_ResultWinTutorial;

			break;
		}
		case State_ResultWinTutorial:
		{
			if (not IsEnableResultProgress())
			{
				break;
			}

			btl::BattleGlobal::Tutorial(btl::TutorialType_BattleChallengeWin);

			CreateTelop(true);

			btl::TalkManager::PlayNarrationVoice(btl::TalkNarrationType_BattleChallenge, 2, 0);

			GfSmallComBattleArenaJingle::Create(GfBgmId_WinJingle, 1.0f, 0.2f);

			NewState = State_ResultWinWait;

			break;
		}
		case State_ResultWinWait:
		{
			if (not IsEnableResultProgress())
			{
				break;
			}

			if (This->ElapsedRealTime < 2.5f)
			{
				break;
			}

			if (This->ElapsedRealTime <= 3.5f and This->TelopCallContext)
			{
				break;
			}

			mm::SafeRelease(This->TelopCallContext);

			NewState = State_ResultWinWalk;

			break;
		}
		case State_ResultWinWalk:
		{
			if (This->ElapsedGameTime < btl::BalanceAccess::GetBattleChallengeWinWalkDuration())
			{
				break;
			}

			if (not IsEnableResultProgress())
			{
				break;
			}

			if (not btl::Utility::IsEnableEventStart())
			{
				break;
			}

			GfMenuObjBattleTime::CloseAll();

			btl::UIManager::ResetBattleTime();

			NewState = State_ResultWin;

			break;
		}
		case State_ResultWin:
		{
			GfSmallComBattleArena::CreateWin();

			NewState = State_Exit;

			break;
		}
	}

	if (btl::BattleGlobal::IsPause()
		or btl::ChainAttackManager::IsProc(false)
		or IsResult())
	{
		bSuspend = true;
	}

	gmk::ObjBattleChallenge::Suspend(bSuspend);

	if (IsExit())
	{
		bOperate = false;
	}

	This->bEnableOperate = bOperate;

	if (NewState >= State_Battle_START and not IsResult() and not btl::BattleGlobal::IsPause())
	{
		This->ChallengeTime = mm::Math::Min(This->ChallengeTime + InUpdateInfo.ElapsedRealTime, GfGameArena::GetMenuInfo().TimeLimit);
	}

	if (This->State == NewState)
	{
		This->ElapsedRealTime += InUpdateInfo.ElapsedRealTime;
		This->ElapsedGameTime += InUpdateInfo.ElapsedGameTime;
	}
	else
	{
		This->ElapsedRealTime = 0.0f;
		This->ElapsedGameTime = 0.0f;
	}

	This->State = NewState;

	if (This->StartTutorialRemaining > 0.0f)
	{
		This->StartTutorialRemaining -= InUpdateInfo.ElapsedGameTime;

		if (This->StartTutorialRemaining <= 0.0f)
		{
			btl::TalkManager::PlayNarrationVoice(btl::TalkNarrationType_BattleChallenge, 1, 0);
			btl::BattleGlobal::Tutorial(btl::TutorialType_BattleChallengeStart);

			switch (This->ChallengeType)
			{
				case GfArenaChallengeType_ScoreAttack:
					btl::BattleGlobal::Tutorial(btl::TutorialType_BattleChallengeScoreAttack);
					break;
				case GfArenaChallengeType_LevelUp:
					btl::BattleGlobal::Tutorial(btl::TutorialType_BattleChallengeLevelUp);
					break;
				case GfArenaChallengeType_ThirdParty:
					btl::BattleGlobal::Tutorial(btl::TutorialType_BattleChallengeThirdParty);
					break;
			}
		}
	}

	RetireProc();

	if (not IsResult())
	{
		uint32 BgmConditionId = btl::BattleGlobal::GetBgmConditionId();

		if (not This->BgmConditionId)
		{
			if (BgmConditionId)
			{
				This->BgmConditionId = BgmConditionId;
			}
			else
			{
				btl::CharacterManager::SetupBgm(false, false);

				This->BgmConditionId = btl::BattleGlobal::GetPendingBgmConditionId();

				BgmConditionId = This->BgmConditionId;
			}
		}

		if (not BgmConditionId and This->BgmConditionId)
		{
			btl::BattleGlobal::SetBgm(This->BgmConditionId);
		}
	}

	if (This->TelopCallContext and This->TelopCallContext->IsTerm())
	{
		mm::SafeRelease(This->TelopCallContext);
	}
}

void btl::BattleChallengeManager::Start()
{
	if (This->State != State_None)
	{
		return;
	}

	ResetData();
	UpdateWaveData();

	This->State = State_Start;
}

void btl::BattleChallengeManager::End()
{
	if (This->State == State_None)
	{
		return;
	}

	ResetData();
	ResetPlayerAttackData();

	This->State = State_None;
}

void btl::BattleChallengeManager::Retry()
{
	if (This->State == State_None)
	{
		return;
	}

	ResetData();
	UpdateWaveData();

	This->State = State_Start;
}

void btl::BattleChallengeManager::NotifyStartTelop()
{
	btl::TalkManager::PlayNarrationVoice(btl::TalkNarrationType_BattleChallenge, 0, 0);

	This->StartTutorialRemaining = 2.75f;
}

void btl::BattleChallengeManager::RetireProc()
{
	if (This->bRetireWindowOpen)
	{
		if (not IsBattle() or IsResult())
		{
			GfMenuManager::CloseCommonWindow();
		}
		else
		{
			if (GfMenuManager::IsOpenCommonWindow())
			{
				return;
			}

			switch (GfMenuManager::GetCommonWindowResult())
			{
				case 0:
					This->FailType = btl::BattleChallengeFailType_GiveUp;
					This->State = State_ResultFailTutorial;
					break;
				case 2:
					This->FailType = btl::BattleChallengeFailType_Retry;
					This->State = State_ResultFailTutorial;
					break;
			}
		}

		btl::BattleGlobal::SetPause(btl::PauseType_BattleChallengeRetire, false);

		This->bRetireWindowOpen = false;

		return;
	}

	if (not IsBattle() or IsResult())
	{
		return;
	}

	if (not fw::PadManager::GetControlPadData().Down.Test(ml::PadButton_Plus))
	{
		return;
	}

	btl::Character* ControlCharacter = btl::CharacterManager::GetControlCharacter();

	if ((ControlCharacter and ControlCharacter->IsBattle())
		or btl::DataManager::IsExistRequestPermit()
		or btl::Utility::IsCameraProc()
		or btl::BladeChangeManager::IsDisableCancel()
		or btl::BladeChangeManager::IsProcPneuma()
		or btl::BattleGlobal::IsPause())
	{
		btl::BattleGlobal::PlayErrorSe();

		return;
	}

	btl::BattleGlobal::SetPause(btl::PauseType_BattleChallengeRetire, true);

	GfMenuManager::OpenCommonWindow(GfMenuCommonWindowId_BattleChallengeGiveUp);

	This->bRetireWindowOpen = true;
}

void btl::BattleChallengeManager::DropLoseEtherCube()
{
	if (GfGameArena::GetMenuInfo().BoxRates[1] <= 0.0f)
	{
		return;
	}

	if (btl::Character* ControlCharacter = btl::CharacterManager::GetControlCharacter())
	{
		GfDropItemEmitParams Params;

		Params.Position = ControlCharacter->GetCenterPosition();
		Params.Rotation = mm::ThreadRand::Float(-MM_PI, MM_PI);
		Params.ItemInfos.Initialize(fw::Mem_Proc, 1);

		GfDropItemInfo& ItemInfo = Params.ItemInfos.Add();

		ItemInfo.PopCount = 10;
		ItemInfo.EtherCube = 10;

		GfFieldObjDropItem::EmitDropItems(Params);
	}
}

void btl::BattleChallengeManager::ResetPlayerAttackData()
{
	btl::CharacterManager::ForEachCharacter(
		GfObjHandle(),
		btl::CharacterListMode_Player,
		btl::CharacterListSkipFlag_None,
		[](btl::Character* IterCharacter)
	{
		IterCharacter->GetParameter()->ResetAttackData();

		return false;
	});
}

void btl::BattleChallengeManager::AddScore(uint32 InScore)
{
	if (InScore > 0)
	{
		GfSmallComAddScore::Create(InScore);
	}
}

void btl::BattleChallengeManager::AddScore(btl::BattleChallengeScoreType InScoreType, btl::Character* InCharacter)
{
	if (not IsProc())
	{
		return;
	}

	if (not mm::OneOf(This->ChallengeType, GfArenaChallengeType_LevelUp, GfArenaChallengeType_ThirdParty))
	{
		uint32 Score = BTL_ChBtlScore_Score(InScoreType);

		if (Score > 0)
		{
			GfSmallComAddScore::Create(Score);
		}
	}

	if (InCharacter)
	{
		InCharacter->DropItem(btl::DropItemType_EtherCube, InScoreType);
	}
}

void btl::BattleChallengeManager::AddEtherCube(uint32 InCount)
{
	if (InCount != 0 and IsProc())
	{
		GfSmallComAddEtherCube::Create(InCount);
	}
}

void btl::BattleChallengeManager::ResetData()
{
	mm::SafeRelease(This->TelopCallContext);

	This->ChallengeTime = 0.0f;
	This->ElapsedRealTime = 0.0f;
	This->ElapsedGameTime = 0.0f;
	This->StartTutorialRemaining = 0.0f;

	GfMenuReference::SetBattleTime(0.0f);

	This->WaveCount = 0;
	This->WaveIndex = 0;

	btl::DataManager::SetPartyGauge(0);

	GfMenuObjBattleTime::Reset();

	This->BgmConditionId = 0;
	This->FailType = btl::BattleChallengeFailType_None;
	This->ChallengeType = GfArenaChallengeType_COUNT;
	This->ChallengeId = 0;
	This->bEnableOperate = false;
	This->bFailed = false;
	This->bTimeUp = false;
}

bool btl::BattleChallengeManager::UpdateWaveData()
{
	const gmk::BattleChallengeStatus& Status = gmk::ObjBattleChallenge::GetStatus();
	bool bNextWave = Status.WaveIndex > This->WaveIndex;

	This->WaveCount = Status.WaveCount;
	This->WaveIndex = Status.WaveIndex;

	return bNextWave;
}

bool btl::BattleChallengeManager::CheckChallengeFailure()
{
	if (This->bFailed)
	{
		return true;
	}

	if (not IsEnableResultProgress())
	{
		return false;
	}

	if (btl::BattleGlobal::IsGameOver())
	{
		This->bFailed = true;

		return true;
	}

	if (not This->bTimeUp and This->ChallengeTime >= GfGameArena::GetMenuInfo().TimeLimit)
	{
		This->bFailed = true;
		This->bTimeUp = true;

		return true;
	}

	return false;
}

void btl::BattleChallengeManager::CreateTelop(bool bInSuccess)
{
	if (This->TelopCallContext)
	{
		This->TelopCallContext->Reset();
	}
	else
	{
		This->TelopCallContext <<= GfMenuCallContext::Create(MM_TAG_CALL());
	}

	GfMenuBattleChallengeTelopMode Mode;

	if (bInSuccess)
	{
		Mode = GfMenuBattleChallengeTelopMode_Success;
	}
	else if (This->bTimeUp)
	{
		Mode = GfMenuBattleChallengeTelopMode_FailedTimeUp;
	}
	else
	{
		Mode = GfMenuBattleChallengeTelopMode_Failed;
	}

	GfMenuObjBattleChallengeTelop::Open(This->TelopCallContext, Mode);
}

void btl::BattleChallengeManager::SetBgm(uint32 InConditionId)
{
	if (This->State != State_None)
	{
		This->BgmConditionId = InConditionId;
	}
}

GfArenaChallengeType btl::BattleChallengeManager::GetChallengeType()
{
	return This->ChallengeType;
}

uint32 btl::BattleChallengeManager::GetChallengeId()
{
	return This->ChallengeId;
}

uint32 btl::BattleChallengeManager::GetBgmConditionId()
{
	return This->BgmConditionId;
}

float btl::BattleChallengeManager::GetWinWalkRestTime(bool& bOutTimeLimitNotice)
{
	float RestTime;

	if (This->State == State_ResultWinWalk)
	{
		float RestDuration = btl::BalanceAccess::GetBattleChallengeWinWalkDuration();

		RestTime = mm::Math::Max(RestDuration - This->ElapsedGameTime, 0.0f);

		bOutTimeLimitNotice = RestTime <= 5.0f or (RestTime / RestDuration) < 0.3f;
	}
	else
	{
		RestTime = -1.0f;

		bOutTimeLimitNotice = false;
	}

	return RestTime;
}

float btl::BattleChallengeManager::GetChallengeTime()
{
	return This->ChallengeTime;
}

float btl::BattleChallengeManager::GetEtherCubeDropRate()
{
	return btl::BattleGlobal::GetEtherCubeDropRate();
}

bool btl::BattleChallengeManager::IsChallengeTimeWarning()
{
	return (GfGameArena::GetMenuInfo().TimeLimit - This->ChallengeTime) <= 300.0f;
}

bool btl::BattleChallengeManager::IsProc()
{
	return This->State != State_None;
}

bool btl::BattleChallengeManager::IsRetryProc()
{
	return This->State == State_ExitRetry and GfGameManager::IsFadeOut();
}

bool btl::BattleChallengeManager::IsBattle()
{
	return This->State >= State_Battle_START;
}

bool btl::BattleChallengeManager::IsExit()
{
	return This->State >= State_Exit_START;
}

bool btl::BattleChallengeManager::IsResult()
{
	return This->State >= State_Result_START;
}

bool btl::BattleChallengeManager::IsWin()
{
	return mm::Math::IsWithin(This->State, State_ResultWinStart, State_ResultWin);
}

bool btl::BattleChallengeManager::IsWaveInterval()
{
	return This->State >= State_Interval_START and not IsResult();
}

bool btl::BattleChallengeManager::IsWaveFinished()
{
	return gmk::ObjBattleChallenge::GetStatus().bWaveFinished;
}

bool btl::BattleChallengeManager::IsEnableReturnHome()
{
	if (not IsProc())
	{
		return true;
	}

	return This->ChallengeType == GfArenaChallengeType_ThirdParty;
}

bool btl::BattleChallengeManager::IsEnableOperate()
{
	return not IsProc() or This->bEnableOperate;
}

bool btl::BattleChallengeManager::IsEnableResultProgress()
{
	if (btl::BattleGlobal::IsPause())
	{
		return false;
	}

	if (btl::Utility::IsCameraProc())
	{
		return false;
	}

	if (btl::ChainAttackManager::IsProc(false))
	{
		return false;
	}

	return true;
}

bool btl::BattleChallengeManager::IsEnableEnemyBattle()
{
	if (not IsProc())
	{
		return true;
	}

	return This->State >= State_Battle_START and not IsResult();
}

bool btl::BattleChallengeManager::IsEnableAutoHeal()
{
	if (not IsProc())
	{
		return false;
	}

	if (This->ChallengeType == GfArenaChallengeType_ThirdParty)
	{
		return not btl::CharacterManager::IsExistBattleEnemy();
	}
	else
	{
		return mm::Math::IsWithinExc(This->State, State_Interval_START, State_Result_START);
	}
}

btl::BattleChallengeManager::BattleChallengeManager()
{
}

btl::BattleChallengeManager::~BattleChallengeManager()
{
}
