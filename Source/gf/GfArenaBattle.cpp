#include "GfArenaBattle.h"

#include "GfArenaParty.h"
#include "GfArenaUtil.h"
#include "GfBdat_BTL_ChBtl.h"
#include "GfBgmTrackBattle.h"
#include "GfDataDifficulty.h"
#include "GfEventManager.h"
#include "GfFieldBgm.h"
#include "GfGameArena.h"
#include "GfGameManager.h"
#include "GfMenuCallContext.h"
#include "GfMenuObjBattleChallengeTelop.h"
#include "GfMenuObjBattleTime.h"
#include "GfPlayComStartTutorial.h"
#include "GfPlayFactory.h"
#include "GfSaveData.h"
#include "GfSaveDataUtil.h"
#include "GfSmallComAchievement.h"

#include "btl/BattleChallengeManager.h"

#include "gmk/ObjBattleChallenge.h"

GfArenaBattle::GfArenaBattle()
{
}

GfArenaBattle::~GfArenaBattle()
{
}

void GfArenaBattle::Start(const GfArenaStartInfo& InStartInfo)
{
	StartInfo = InStartInfo;
}

void GfArenaBattle::NotifyMapJump()
{
	bMapJumpPending = false;
}

void GfArenaBattle::MapJumpStart()
{
	ChallengeId = StartInfo.ChallengeId;
	RecordData = GfArenaChallengeRecordData();
	Result = GfArenaBattleResult_None;
	ClearTime = 0;
	Score = 0;
	EtherCube = 0;
	ResultInfo = GfArenaBattleResultInfo();
	State = GfArenaBattleState_None;
	bBattleExec = false;
	bLose = false;

	GfGameArena::GetMenuInfo().ClearTime = 0;
	GfGameArena::GetMenuInfo().Score = 0;
	GfGameArena::GetMenuInfo().EtherCube = 0;

	GfArenaUtil::SetupBattleMapWeather(StartInfo.ChallengeId);

	GfMenuObjBattleTime::Reset();

	GfPlayFactory::CreateArenaBattleStartMapJump(BTL_ChBtl_MapJump(StartInfo.ChallengeId));

	bMapJumpPending = true;

	while (bMapJumpPending)
	{
		GfGameArena::Sleep();
	}
}

void GfArenaBattle::MapJumpReturn()
{
	GfPlayFactory::CreateArenaBattleReturnMapJump(225);

	bMapJumpPending = true;

	while (bMapJumpPending)
	{
		GfGameArena::Sleep();
	}

	GfGameArena::StopJingle();

	if (State == GfArenaBattleState_Win)
	{
		GfBgmTrackBattle::Get().Stop(0.0f);
		GfFieldBgm::SetBattleBgm(0);
	}
}

void GfArenaBattle::MapJumpReturnCleanup()
{
	GfGameArena::GetParty().RestoreDriverLimit();

	GfSaveDataUtil::GetValidOptionsData() = SavedOptionsData;

	GfEventManager::CallChangeGameDifficulty();
}

void GfArenaBattle::LoseStart()
{
	uint32 TresureNeed = BTL_ChBtl_TresureNeed1(StartInfo.ChallengeId);

	EtherCube = mm::Math::Min(mm::Math::Min(EtherCube, TresureNeed), GF_ETHER_CUBE_MAX);

	GfArenaUtil::SetupMenuInfoForEtherCube(RecordData, GfGameArena::GetMenuInfo(), EtherCube);

	bLose = true;
}

void GfArenaBattle::Lose()
{
	if (GfGameArena::IsBattleNow())
	{
		Result = GfArenaBattleResult_Lose;
	}
}

void GfArenaBattle::Win()
{
	if (GfGameArena::IsBattleNow())
	{
		Result = GfArenaBattleResult_Win;
	}
}

void GfArenaBattle::GiveUp()
{
	if (GfGameArena::IsBattleNow())
	{
		Result = GfArenaBattleResult_GiveUp;
	}
}

void GfArenaBattle::Retry()
{
	if (GfGameArena::IsBattleNow())
	{
		Result = GfArenaBattleResult_Retry;
	}
}

void GfArenaBattle::SetupClearTime(uint32 InClearTime)
{
	if (GfGameArena::IsBattleNow())
	{
		if (ClearTime == 0 or InClearTime < ClearTime)
		{
			ClearTime = InClearTime;
		}

		GfArenaUtil::SetupMenuInfoForClearTime(RecordData, GfGameArena::GetMenuInfo(), ClearTime);
	}
}

void GfArenaBattle::AddScore(uint32 InScore)
{
	if (bLose)
	{
		return;
	}

	if (not GfGameArena::IsBattleNow())
	{
		return;
	}

	if (ChallengeId == 23)
	{
		Score = mm::Math::Min(Score + InScore, 100);
	}
	else
	{
		Score = mm::Math::Min(Score + InScore, GF_ARENA_SCORE_MAX);
	}

	GfArenaUtil::SetupMenuInfoForScore(RecordData, GfGameArena::GetMenuInfo(), Score);
}

void GfArenaBattle::AddEtherCube(uint32 InCount)
{
	if (bLose)
	{
		return;
	}

	if (not GfGameArena::IsBattleNow())
	{
		return;
	}

	EtherCube = mm::Math::Min(EtherCube + InCount, GF_ETHER_CUBE_MAX);

	GfArenaUtil::SetupMenuInfoForEtherCube(RecordData, GfGameArena::GetMenuInfo(), EtherCube);
}

void GfArenaBattle::ExecBattleSequence()
{
	GfOptionsData& OptionsData = GfSaveDataUtil::GetValidOptionsData();

	SavedOptionsData = OptionsData;

	GfDataDifficulty::SetDifficulty(OptionsData, StartInfo.Difficulty);
	GfEventManager::CallChangeGameDifficulty();

	do
	{
		ExecBattleStart();
		ExecBattle();
	}
	while (ExecAfterBattle());

	CheckBattleFinish();

	mm::SafeRelease(TelopCallContext);

	if (State == GfArenaBattleState_Win)
	{
		GfSmallComAchievement::CreateBattleChallengeClearStage(StartInfo.ChallengeId);
	}

	bBattleAfter = false;
}

void GfArenaBattle::ExecBattleStart()
{
	bBattleAfter = false;
	TelopWaveIndex = 1;

	while (GfGameManager::IsFading())
	{
		GfGameArena::Sleep();
	}

	if (OpenTelop(0, false))
	{
		btl::BattleChallengeManager::NotifyStartTelop();

		while (not TelopCallContext->IsTerm())
		{
			GfGameArena::Sleep();
		}
	}
}

void GfArenaBattle::ExecBattle()
{
	Result = GfArenaBattleResult_None;
	bBattleExec = true;
	bBattleAfter = false;

	GfArenaChallengeType ChallengeType = (GfArenaChallengeType)BTL_ChBtl_Type(StartInfo.ChallengeId);

	while (Result == GfArenaBattleResult_None)
	{
		if (State == GfArenaBattleState_Win)
		{
			break;
		}

		if (GfGameArena::IsLeave())
		{
			break;
		}

		if (ChallengeType != GfArenaChallengeType_ThirdParty)
		{
			const gmk::BattleChallengeStatus& Status = gmk::ObjBattleChallenge::GetStatus();

			if (TelopWaveIndex != Status.WaveIndex)
			{
				if (OpenTelop(Status.WaveIndex, Status.WaveResult == gmk::BattleChallengeWaveResult_TimeUp))
				{
					TelopWaveIndex = Status.WaveIndex;
				}
			}
		}

		GfGameArena::Sleep();
	}

	while (GfPlayComStartTutorial::IsDisp())
	{
		GfGameArena::Sleep();
	}

	gmk::ObjBattleChallenge::Terminate();

	bBattleExec = false;
	bBattleAfter = true;
}

bool GfArenaBattle::ExecAfterBattle()
{
	if (GfGameArena::IsLeave())
	{
		return false;
	}

	if (Result == GfArenaBattleResult_Lose)
	{
		GfSleepFrame(30.0f);

		return false;
	}

	if (Result != GfArenaBattleResult_Win and State != GfArenaBattleState_Win)
	{
		if (Result == GfArenaBattleResult_Retry)
		{
			GfSleepFrame(30.0f);

			GfArenaMenuInfo& MenuInfo = GfGameArena::GetMenuInfo();

			MenuInfo.Score = 0;
			MenuInfo.EtherCube = 0;
			mm::Mem::Zero(MenuInfo.BoxRates);

			MapJumpStart();

			ClearTime = 0;
			Score = 0;
			EtherCube = 0;

			MenuInfo.EtherCube = 0;
			MenuInfo.Score = 0;
			mm::Mem::Zero(MenuInfo.BoxRates);

			GfMenuObjBattleTime::Reset();

			btl::BattleChallengeManager::Retry();

			return true;
		}

		return false;
	}

	GfGameDifficulty Difficulty = (GfGameDifficulty)GfSaveDataUtil::GetValidOptionsData().Difficulty;
	GfArenaChallengeRecordData& SaveRecordData = GfArenaUtil::GetArenaChallengeRecordData(StartInfo.ChallengeId, Difficulty);

	if (SaveRecordData.ClearTime > RecordData.ClearTime
		or (SaveRecordData.ClearTime == 0 and SaveRecordData.Score == 0 and SaveRecordData.EtherCube == 0))
	{
		SaveRecordData.ClearTime = RecordData.ClearTime;
	}

	if (SaveRecordData.Score < RecordData.Score)
	{
		SaveRecordData.Score = RecordData.Score;
	}

	if (SaveRecordData.EtherCube < RecordData.EtherCube)
	{
		SaveRecordData.EtherCube = RecordData.EtherCube;
	}

	return false;
}

void GfArenaBattle::CheckBattleFinish()
{
	if (State == GfArenaBattleState_None)
	{
		if (Result == GfArenaBattleResult_Lose)
		{
			State = GfArenaBattleState_Lose;
			ResultInfo = GfArenaBattleResultInfo();
		}
		else if (Result == GfArenaBattleResult_GiveUp)
		{
			State = GfArenaBattleState_GiveUp;
			ResultInfo = GfArenaBattleResultInfo();
		}
		else if (Result == GfArenaBattleResult_Win and not GfGameArena::IsLeave())
		{
			State = GfArenaBattleState_Win;
			ResultInfo.ChallengeId = ChallengeId;
			ResultInfo.Score = Score;
			ResultInfo.EtherCube = EtherCube;
			ResultInfo.ClearTime = ClearTime;
		}
		else
		{
			State = GfArenaBattleState_Abort;
			ResultInfo = GfArenaBattleResultInfo();
		}
	}
}

bool GfArenaBattle::OpenTelop(uint32 InWaveIndex, bool bInTimeUp)
{
	if (TelopCallContext)
	{
		TelopCallContext->Reset();
	}
	else
	{
		TelopCallContext <<= GfMenuCallContext::Create(MM_TAG_CALL());
	}

	GfMenuBattleChallengeTelopMode TelopMode;
	uint32 TelopParam;

	if (InWaveIndex == 0)
	{
		TelopMode = GfMenuBattleChallengeTelopMode_Title;
		TelopParam = 0;
	}
	else
	{
		TelopMode = bInTimeUp ? GfMenuBattleChallengeTelopMode_WaveTimeUp : GfMenuBattleChallengeTelopMode_Wave;
		TelopParam = InWaveIndex;
	}

	return GfMenuObjBattleChallengeTelop::Open(TelopCallContext, TelopMode, TelopParam);
}

const GfArenaStartInfo& GfArenaBattle::GetStartInfo() const
{
	return StartInfo;
}

uint32 GfArenaBattle::GetChallengeId() const
{
	return ChallengeId;
}

uint32 GfArenaBattle::GetEtherCube() const
{
	return EtherCube;
}

bool GfArenaBattle::IsWin() const
{
	return State == GfArenaBattleState_Win;
}

bool GfArenaBattle::IsBattleExec() const
{
	return bBattleExec;
}

bool GfArenaBattle::IsBattleAfter() const
{
	return bBattleAfter;
}

bool GfArenaBattle::IsGiveUp() const
{
	return State == GfArenaBattleState_GiveUp;
}
