#include "ObjBattleChallenge.h"

#include "Binary.h"
#include "IObjList.h"
#include "ObjBattleLock.h"
#include "ObjEnemyWave.h"
#include "Set.h"
#include "Util.h"

#include "bdat/Sheet.h"

#include "gf/GfBdat_FLD_wildcardData.h"

const gmk::BattleChallengeStatus& gmk::ObjBattleChallenge::GetStatus()
{
	return Status;
}

void gmk::ObjBattleChallenge::Suspend(bool bInEnable)
{
	if (ActiveObj)
	{
		ActiveObj->SuspendAll(bInEnable);
	}
}

void gmk::ObjBattleChallenge::Terminate()
{
	Status = gmk::BattleChallengeStatus();
	ActiveObj = nullptr;
}

gmk::ObjBattleChallenge::ObjBattleChallenge()
{
}

gmk::ObjBattleChallenge::~ObjBattleChallenge()
{
}

void gmk::ObjBattleChallenge::Create(const gmk::ObjParams& InParams)
{
	gmk::Obj::Create(InParams);

	if (not InParams.Id)
	{
		Dispose();

		return;
	}

	const bdat::Sheet* Sheet = GetSheet();

	uint16 PopConditionId = Sheet->GetUInt16Check("Condition", InParams.Id);
	uint16 PopScenarioMin = Sheet->GetUInt16Check("ScenarioFlagMin", InParams.Id);
	uint16 PopScenarioMax = Sheet->GetUInt16Check("ScenarioFlagMax", InParams.Id);
	uint16 PopQuestId = Sheet->GetUInt16Check("QuestFlag", InParams.Id);
	uint8 PopQuestMin = Sheet->GetUInt8Check("QuestFlagMin", InParams.Id);
	uint8 PopQuestMax = Sheet->GetUInt8Check("QuestFlagMax", InParams.Id);

	gmk::Util::InitGameCond(PopCondition, PopConditionId);
	gmk::Util::InitScenarioCond(PopScenario, PopScenarioMin, PopScenarioMax);
	gmk::Util::InitQuestCond(PopQuest, PopQuestId, PopQuestMin, PopQuestMax);

	CreatePhantom();

	uint32 WaveCount = GetWaveCount();

	for (uint32 i = 0; i < WaveCount; ++i)
	{
		gmk::ObjEnemyWave* EnemyWaveObj = GetWave(i);

		EnemyWaveObj->SetPassiveMode();
	}

	UpdateFunc = &gmk::ObjBattleChallenge::SeqCheckCondition;
}

void gmk::ObjBattleChallenge::Dispose()
{
	UpdateFunc = nullptr;

	DisposePhantom();

	if (ActiveObj == this)
	{
		Terminate();
	}

	gmk::Obj::Dispose();
}

void gmk::ObjBattleChallenge::Update(float InDeltaTime)
{
	if (bSuspend)
	{
		return;
	}

	UpdateFunc.TryInvoke(this, InDeltaTime);
}

void gmk::ObjBattleChallenge::CreatePhantom()
{
	if (not CanCreateGameObj())
	{
		return;
	}

	if (gmk::ObjBattleLock* BattleLockObj = GetBattleLock())
	{
		Phantom.Create(BattleLockObj, nullptr, false);
	}
	else
	{
		Phantom.Create(this, nullptr, false);
	}

	bBattleLockActive = false;
}

void gmk::ObjBattleChallenge::DisposePhantom()
{
	Phantom.Dispose();
}

void gmk::ObjBattleChallenge::ActivateBattleLock()
{
	if (not bBattleLockActive)
	{
		if (gmk::ObjBattleLock* BattleLockObj = GetBattleLock())
		{
			BattleLockObj->IncActiveCount();

			bBattleLockActive = true;
		}
	}
}

void gmk::ObjBattleChallenge::DeactivateBattleLock()
{
	if (bBattleLockActive)
	{
		if (gmk::ObjBattleLock* BattleLockObj = GetBattleLock())
		{
			BattleLockObj->DecActiveCount();

			bBattleLockActive = false;
		}
	}
}

void gmk::ObjBattleChallenge::SuspendAll(bool bInEnable)
{
	bSuspend = bInEnable;

	uint32 WaveCount = GetWaveCount();

	for (uint32 i = 0; i < WaveCount; ++i)
	{
		gmk::ObjEnemyWave* EnemyWaveObj = GetWave(i);

		EnemyWaveObj->SetSuspend(bInEnable);
	}
}

void gmk::ObjBattleChallenge::UpdateBattleStatus(bool bInFinished)
{
	Status.WaveCount = GetWaveCount();
	Status.WaveIndex = mm::Math::Min(WaveIndex + 1, Status.WaveCount);
	Status.WaveResult = WaveResult;
	Status.bWaveFinished = bInFinished;
}

void gmk::ObjBattleChallenge::SeqCheckCondition(float InDeltaTime)
{
	if (not IsPopCondMatched())
	{
		return;
	}

	if (not Phantom.IsEnter())
	{
		return;
	}

	ActiveObj = this;

	ActivateBattleLock();

	WaveResult = gmk::BattleChallengeWaveResult_None;
	UpdateFunc = &gmk::ObjBattleChallenge::SeqWaveStart;
}

void gmk::ObjBattleChallenge::SeqWaveStart(float InDeltaTime)
{
	gmk::ObjEnemyWave* EnemyWaveObj = GetWave(WaveIndex);

	EnemyWaveObj->SetPassiveModeStart();

	WaitRemaining = EnemyWaveObj->GetWaitTime();

	if (WaitRemaining == 0.0f)
	{
		WaitRemaining = FLT_MAX;
	}

	UpdateFunc = &gmk::ObjBattleChallenge::SeqWaveUpdate;
}

void gmk::ObjBattleChallenge::SeqWaveUpdate(float InDeltaTime)
{
	UpdateBattleStatus(false);

	uint32 NewWaveIndex = 0;
	uint32 WaveCount = GetWaveCount();

	for (uint32 i = 0; i < WaveCount; ++i)
	{
		gmk::ObjEnemyWave* EnemyWaveObj = GetWave(i);

		if (EnemyWaveObj->IsFinish())
		{
			NewWaveIndex = i + 1;
		}
	}

	WaitRemaining -= InDeltaTime;

	if (WaitRemaining <= 0.0f)
	{
		NewWaveIndex = mm::Math::Min(WaveIndex + 1, WaveCount);
	}

	if (WaveIndex < NewWaveIndex)
	{
		WaveResult = WaitRemaining > 0.0f ? gmk::BattleChallengeWaveResult_Complete : gmk::BattleChallengeWaveResult_TimeUp;
		WaveIndex = NewWaveIndex;

		if (NewWaveIndex < WaveCount)
		{
			UpdateFunc = &gmk::ObjBattleChallenge::SeqWaitNextWave;

			if (WaitRemaining > 0.0f)
			{
				WaitRemaining = FLD_wildcardData_valueF4(GfFieldWildcardId_BattleChallengeNextWaveWait);
			}
			else
			{
				WaitRemaining = 0.0f;
			}
		}
		else
		{
			UpdateBattleStatus(true);

			UpdateFunc = nullptr;
		}
	}
}

void gmk::ObjBattleChallenge::SeqWaitNextWave(float InDeltaTime)
{
	WaitRemaining -= InDeltaTime;

	if (WaitRemaining <= 0.0f)
	{
		UpdateFunc = &gmk::ObjBattleChallenge::SeqWaveStart;
	}
}

bool gmk::ObjBattleChallenge::IsPopCondMatched() const
{
	if (gmk::Util::IsValidGameCond(PopCondition) and not gmk::Util::CheckGameCond(PopCondition))
	{
		return false;
	}

	if (gmk::Util::IsValidQuestCond(PopQuest) and not gmk::Util::CheckQuestCond(PopQuest))
	{
		return false;
	}

	if (gmk::Util::IsValidScenarioCond(PopScenario) and not gmk::Util::CheckScenarioCond(PopScenario))
	{
		return false;
	}

	return true;
}

gmk::ObjBattleLock* gmk::ObjBattleChallenge::GetBattleLock() const
{
	gmk::ObjEnemyWave* EnemyWaveObj = GetWave(0);

	return EnemyWaveObj->GetBattleLock();
}

gmk::ObjEnemyWave* gmk::ObjBattleChallenge::GetWave(uint32 InIndex) const
{
	gmk::IObjList* EnemyWaveList = GetSet()->GetList(gmk::Type_EnemyWave);

	if (not EnemyWaveList)
	{
		return nullptr;
	}

	uint32 ObjIndex = GetBinData().EnemyWaveIndexStart + InIndex;

	if (ObjIndex >= EnemyWaveList->GetObjCount())
	{
		return nullptr;
	}

	return EnemyWaveList->GetObj(ObjIndex)->As<gmk::ObjEnemyWave>();
}

uint32 gmk::ObjBattleChallenge::GetWaveCount() const
{
	return GetBinData().EnemyWaveIndexEnd - GetBinData().EnemyWaveIndexStart;
}
