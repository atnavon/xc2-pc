#include "ObjEnemyWave.h"

#include "Binary.h"
#include "IObjList.h"
#include "ObjBattleLock.h"
#include "ObjEnemy.h"
#include "Set.h"
#include "Util.h"

#include "bdat/Sheet.h"

#include "gf/GfBdat_FLD_wildcardData.h"
#include "gf/GfGameManager.h"
#include "gf/GfObjFactory.h"
#include "gf/GfObjSetupGimmick.h"
#include "gf/GfObjUtil.h"

gmk::ObjEnemyWave::ObjEnemyWave()
{
}

gmk::ObjEnemyWave::~ObjEnemyWave()
{
}

void gmk::ObjEnemyWave::Create(const gmk::ObjParams& InParams)
{
	gmk::Obj::Create(InParams);

	if (not InParams.Id)
	{
		Dispose();

		return;
	}

	const bdat::Sheet* Sheet = GetSheet();

	InstanceMax = Sheet->GetUInt8Check("instanceMax", InParams.Id);
	WaitTime = Sheet->GetUInt32Check("waitTime", InParams.Id);

	uint16 PopConditionId = Sheet->GetUInt16Check("Condition", InParams.Id);
	uint16 PopScenarioMin = Sheet->GetUInt16Check("ScenarioFlagMin", InParams.Id);
	uint16 PopScenarioMax = Sheet->GetUInt16Check("ScenarioFlagMax", InParams.Id);
	uint16 PopQuestId = Sheet->GetUInt16Check("QuestFlag", InParams.Id);
	uint8 PopQuestMin = Sheet->GetUInt8Check("QuestFlagMin", InParams.Id);
	uint8 PopQuestMax = Sheet->GetUInt8Check("QuestFlagMax", InParams.Id);
	uint32 PopTimeMask = Sheet->GetUInt32Check("POP_TIME", InParams.Id);
	uint8 PopWeatherMask = Sheet->GetUInt8Check("popWeather", InParams.Id);

	gmk::Util::InitGameCond(PopCondition, PopConditionId);
	gmk::Util::InitScenarioCond(PopScenario, PopScenarioMin, PopScenarioMax);
	gmk::Util::InitQuestCond(PopQuest, PopQuestId, PopQuestMin, PopQuestMax);
	gmk::Util::InitTimeCond(PopTime, PopTimeMask);
	gmk::Util::InitWeatherCond(PopWeather, PopWeatherMask);

	uint32 EnemyCount = GetEnemyCount();

	for (uint32 i = 0; i < EnemyCount; ++i)
	{
		gmk::ObjEnemy* EnemyObj = GetEnemy(i);

		if (EnemyObj->IsValid())
		{
			EnemyObj->SetWaveBound();
			EnemyObj->SetWaveJustPop();

			gmk::EnemyWaveInfo& EnemyInfo = Enemies.Add();

			EnemyInfo.Obj = EnemyObj;
			EnemyInfo.Index = i;
			EnemyInfo.State = gmk::EnemyWaveState_None;
			EnemyInfo.Elapsed = 0.0f;
			EnemyInfo.PopInfo = EnemyObj->GetWavePopInfo();
		}
	}

	Enemies.Sort([](const gmk::EnemyWaveInfo& IterEnemyInfo1, const gmk::EnemyWaveInfo& IterEnemyInfo2)
	{
		if (IterEnemyInfo1.PopInfo.Priority == IterEnemyInfo2.PopInfo.Priority)
		{
			return IterEnemyInfo1.Index < IterEnemyInfo2.Index;
		}
		else
		{
			return IterEnemyInfo1.PopInfo.Priority < IterEnemyInfo2.PopInfo.Priority;
		}
	});

	float PopRadius = FLD_wildcardData_valueF4(GfFieldWildcardId_ActionDistance);

	gmk::Util::InitDistCond(PopDistance, PopRadius);

	CreateBattleLock();
	CreatePhantom();

	Reset();
}

void gmk::ObjEnemyWave::Dispose()
{
	UpdateFunc = nullptr;

	DisposePhantom();
	DisposeBattleLock();
	DisposeGameObj();

	gmk::Obj::Dispose();
}

void gmk::ObjEnemyWave::Update(float InDeltaTime)
{
	if (not IsValid())
	{
		return;
	}

	if (bSuspend)
	{
		return;
	}

	UpdateFunc.TryInvoke(this, InDeltaTime);

	if (not Enemies.IsEmpty())
	{
		if (IsPopCondMatched() and not IsInOperating() and not bFinish)
		{
			CreateGameObj();
		}
		else
		{
			DisposeGameObj();
		}
	}
}

void gmk::ObjEnemyWave::OnPlayerAccessed(GfObjHandle InGameObjHandle)
{
	if (Enemies.IsEmpty())
	{
		return;
	}

	DisposeGameObj();

	if (GetBinData().AccessType == gmk::bin::EnemyWaveAccessType_Use)
	{
		StartWave();
	}
}

GfObjHandle gmk::ObjEnemyWave::GetGameObjHandle(uint32 InIndex) const
{
	return GameObjHandle;
}

void gmk::ObjEnemyWave::CreatePhantom()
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
}

void gmk::ObjEnemyWave::DisposePhantom()
{
	Phantom.Dispose();
}

void gmk::ObjEnemyWave::CreateBattleLock()
{
	if (Enemies.IsEmpty())
	{
		return;
	}

	if (Enemies[0].PopInfo.BattleLockIndex == NO_INDEX)
	{
		return;
	}

	gmk::AccParams AccParams;

	AccParams.SetId = GetSet()->GetId();
	AccParams.Type = gmk::Type_BattleLock;
	AccParams.ObjIndex = Enemies[0].PopInfo.BattleLockIndex;
	AccParams.bUpdateOnCreate = true;

	BattleLockAcc.Create(AccParams);

	bBattleLockActive = false;
}

void gmk::ObjEnemyWave::DisposeBattleLock()
{
	BattleLockAcc.Dispose();
}

void gmk::ObjEnemyWave::ActivateBattleLock()
{
	if (not bBattleLockActive and BattleLockAcc.IsValid())
	{
		BattleLockAcc.GetObj<gmk::ObjBattleLock>()->IncActiveCount();

		bBattleLockActive = true;
	}
}

void gmk::ObjEnemyWave::DeactivateBattleLock()
{
	if (bBattleLockActive and BattleLockAcc.IsValid())
	{
		BattleLockAcc.GetObj<gmk::ObjBattleLock>()->DecActiveCount();

		bBattleLockActive = false;
	}
}

void gmk::ObjEnemyWave::CreateGameObj()
{
	if (not CanCreateGameObj())
	{
		return;
	}

	DisposeGameObj();

	GameObjHandle = GfObjFactory::CreateGmkCollection(GetSheet(), Params.Id);

	gmk::Util::BindGameObj(GameObjHandle, this);
	gmk::Util::SetGameObjDisp(GameObjHandle, true);
	gmk::Util::SetGameObjAccess(GameObjHandle, GetBinData().AccessType == gmk::bin::EnemyWaveAccessType_Use);

	GfObjSetupGimmick* GameObjSetup = GfObjUtil::GetSetupGimmick(GameObjHandle);

	GameObjSetup->Position = GetPosition();
	GameObjSetup->Rotation = GetRotation();
}

void gmk::ObjEnemyWave::DisposeGameObj()
{
	if (not GameObjHandle)
	{
		return;
	}

	gmk::Util::DestroyGameObj(GameObjHandle);

	GameObjHandle = GfObjHandle();
}

void gmk::ObjEnemyWave::Reset()
{
	ResetAllEnemies();
	DeactivateBattleLock();

	ApplyEnemyPopCondMatched(false);

	bFinish = false;

	switch (GetBinData().AccessType)
	{
		case gmk::bin::EnemyWaveAccessType_Use:
			UpdateFunc = &gmk::ObjEnemyWave::SeqWaitAccessing;
			break;
		case gmk::bin::EnemyWaveAccessType_Area:
			UpdateFunc = &gmk::ObjEnemyWave::SeqWaitPlayerIntoPhantom;
			break;
	}
}

void gmk::ObjEnemyWave::ResetAllEnemies()
{
	for (gmk::EnemyWaveInfo& EnemyInfo : Enemies)
	{
		EnemyInfo.Obj->ClearRepopCounter();
		EnemyInfo.State = gmk::EnemyWaveState_None;
		EnemyInfo.Elapsed = 0.0f;
	}
}

void gmk::ObjEnemyWave::StartWave()
{
	ResetAllEnemies();

	UpdateFunc = &gmk::ObjEnemyWave::SeqUpdate;

	GfGameManager::SetStopMainMenuOpenForGmk(true);
}

void gmk::ObjEnemyWave::ForceComplete()
{
	bFinish = true;
	UpdateFunc = &gmk::ObjEnemyWave::SeqFinish;
}

void gmk::ObjEnemyWave::RequestPopWaveEnemy(uint32 InCurrentCount, uint32 InPendingCount, uint32 InAllowCount, float InDeltaTime)
{
	for (gmk::EnemyWaveInfo& EnemyInfo : Enemies)
	{
		if (EnemyInfo.State == gmk::EnemyWaveState_None)
		{
			uint32 PopCount = EnemyInfo.Obj->GetPopCountMax();

			if (not EnemyInfo.PopInfo.bParty)
			{
				PopCount = PopCount ? 1 : 0;
			}

			if (PopCount <= InAllowCount)
			{
				if (EnemyInfo.PopInfo.PopCountCond == 0 or ((InCurrentCount + InPendingCount) < EnemyInfo.PopInfo.PopCountCond))
				{
					InCurrentCount += PopCount;
					InAllowCount -= PopCount;

					EnemyInfo.State = gmk::EnemyWaveState_Pop;
					EnemyInfo.Elapsed = 0.0f;
				}
			}
		}
		else if (EnemyInfo.State == gmk::EnemyWaveState_Pop)
		{
			if (EnemyInfo.Elapsed < EnemyInfo.PopInfo.TimerCond)
			{
				EnemyInfo.Elapsed += InDeltaTime;
			}
			else
			{
				EnemyInfo.State = gmk::EnemyWaveState_PopWait;
				EnemyInfo.Elapsed = 0.0f;
				EnemyInfo.Obj->SetTriggerPopCondMatched(true);
			}
		}
		else if (EnemyInfo.State == gmk::EnemyWaveState_PopWait)
		{
			if (EnemyInfo.Obj->IsPopWaveRequest() and EnemyInfo.Obj->IsPopFinished())
			{
				EnemyInfo.State = gmk::EnemyWaveState_PopEnd;
			}
			else
			{
				EnemyInfo.Elapsed += InDeltaTime;
			}
		}
	}
}

void gmk::ObjEnemyWave::SetPassiveMode()
{
	bPassiveMode = true;

	Phantom.Dispose();
}

void gmk::ObjEnemyWave::SetPassiveModeStart()
{
	bPassiveModeStart = true;
}

void gmk::ObjEnemyWave::SetSuspend(bool bInEnable)
{
	bSuspend = bInEnable;
}

void gmk::ObjEnemyWave::ApplyEnemyPopCondMatched(bool bInMatched)
{
	uint32 EnemyCount = GetEnemyCount();

	for (uint32 i = 0; i < EnemyCount; ++i)
	{
		gmk::ObjEnemy* EnemyObj = GetEnemy(i);

		EnemyObj->SetTriggerPopCondMatched(bInMatched);
	}
}

void gmk::ObjEnemyWave::SeqWaitAccessing(float InDeltaTime)
{
}

void gmk::ObjEnemyWave::SeqWaitPlayerIntoPhantom(float InDeltaTime)
{
	if (not IsPopCondMatchedExceptDist())
	{
		return;
	}

	if (Phantom.IsValid() and not Phantom.IsEnter())
	{
		return;
	}

	StartWave();
}

void gmk::ObjEnemyWave::SeqUpdate(float InDeltaTime)
{
	if (GfGameManager::IsPlayerDeadSequence())
	{
		return;
	}

	gmk::EnemyWavePopStatus PopStatus = GetPopStatus();

	ActivateBattleLock();

	if (PopStatus.Current == 0 and PopStatus.Pending == 0 and PopStatus.Waiting == 0)
	{
		UpdateFunc = &gmk::ObjEnemyWave::SeqFinish;

		return;
	}

	if (mm::Vec3::DistanceSqr(GetFieldCenter(), GfGameManager::GetControlMoverPosition()) >= mm::Math::Sqr(GetBinData().Range))
	{
		UpdateFunc = &gmk::ObjEnemyWave::SeqAbort;

		return;
	}

	uint32 AllowCount = 0;

	if ((PopStatus.Current + PopStatus.Pending) < InstanceMax)
	{
		AllowCount = InstanceMax - (PopStatus.Current + PopStatus.Pending);
	}

	RequestPopWaveEnemy(PopStatus.Current, PopStatus.Pending, AllowCount, InDeltaTime);
}

void gmk::ObjEnemyWave::SeqAbort(float InDeltaTime)
{
	ApplyEnemyPopCondMatched(false);

	UpdateFunc = &gmk::ObjEnemyWave::SeqAbortWait;
}

void gmk::ObjEnemyWave::SeqAbortWait(float InDeltaTime)
{
	for (gmk::EnemyWaveInfo& EnemyInfo : Enemies)
	{
		if (EnemyInfo.Obj->GetGameObjCount() > 0)
		{
			return;
		}
	}

	Reset();

	GfGameManager::SetStopMainMenuOpenForGmk(false);
}

void gmk::ObjEnemyWave::SeqFinish(float InDeltaTime)
{
	DeactivateBattleLock();
	ApplyEnemyPopCondMatched(false);

	bFinish = true;
	UpdateFunc = nullptr;

	GfGameManager::SetStopMainMenuOpenForGmk(false);
}

bool gmk::ObjEnemyWave::IsPopCondMatched() const
{
	if (not IsPopCondMatchedExceptDist())
	{
		return false;
	}

	if (gmk::Util::IsValidDistCond(PopDistance) and not gmk::Util::CheckDistCond(PopDistance, GetPosition()))
	{
		return false;
	}

	return true;
}

bool gmk::ObjEnemyWave::IsPopCondMatchedExceptDist() const
{
	for (const gmk::EnemyWaveInfo& EnemyInfo : Enemies)
	{
		if (not EnemyInfo.Obj
			or not EnemyInfo.Obj->IsValid()
			or not EnemyInfo.Obj->IsPopInfoValid())
		{
			return false;
		}
	}

	if (bPassiveMode)
	{
		return bPassiveModeStart;
	}

	if (gmk::Util::IsValidGameCond(PopCondition) and not gmk::Util::CheckGameCond(PopCondition))
	{
		return false;
	}

	if (gmk::Util::IsValidTimeCond(PopTime) and not gmk::Util::CheckTimeCond(PopTime))
	{
		return false;
	}

	if (gmk::Util::IsValidWeatherCond(PopWeather) and not gmk::Util::CheckWeatherCond(PopWeather))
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

bool gmk::ObjEnemyWave::IsInOperating() const
{
	for (const gmk::EnemyWaveInfo& EnemyInfo : Enemies)
	{
		if (EnemyInfo.State != gmk::EnemyWaveState_None)
		{
			return true;
		}
	}

	return false;
}

bool gmk::ObjEnemyWave::IsFinish() const
{
	return bFinish;
}

bool gmk::ObjEnemyWave::IsAccessMode() const
{
	return GetBinData().AccessType == gmk::bin::EnemyWaveAccessType_Use;
}

gmk::EnemyWavePopStatus gmk::ObjEnemyWave::GetPopStatus()
{
	gmk::EnemyWavePopStatus PopStatus;

	for (const gmk::EnemyWaveInfo& EnemyInfo : Enemies)
	{
		uint32 GameObjCount = EnemyInfo.Obj->GetGameObjCount();
		uint32 PopCountMax = EnemyInfo.Obj->GetPopCountMax();

		if (EnemyInfo.State == gmk::EnemyWaveState_PopEnd)
		{
			uint32 Count = GameObjCount;

			if (not EnemyInfo.PopInfo.bParty)
			{
				Count = Count ? 1 : 0;
			}

			PopStatus.Current += Count;
		}
		else if (mm::OneOf(EnemyInfo.State, gmk::EnemyWaveState_Pop, gmk::EnemyWaveState_PopWait))
		{
			uint32 Count = PopCountMax;

			if (not EnemyInfo.PopInfo.bParty)
			{
				Count = Count ? 1 : 0;
			}

			PopStatus.Pending += Count;
		}

		if (EnemyInfo.State == gmk::EnemyWaveState_None)
		{
			PopStatus.Waiting++;
		}

		PopStatus.Total += PopCountMax;

		if (EnemyInfo.State == gmk::EnemyWaveState_PopEnd)
		{
			PopStatus.Defeated += PopCountMax - GameObjCount;
		}
	}

	return PopStatus;
}

mm::Vec3 gmk::ObjEnemyWave::GetFieldCenter() const
{
	if (BattleLockAcc.IsValid())
	{
		return GetBattleLock()->GetPosition();
	}
	else
	{
		return GetPosition();
	}
}

gmk::ObjBattleLock* gmk::ObjEnemyWave::GetBattleLock() const
{
	return BattleLockAcc.GetObj<gmk::ObjBattleLock>();
}

gmk::ObjEnemy* gmk::ObjEnemyWave::GetEnemy(uint32 InIndex) const
{
	gmk::IObjList* EnemyList = GetSet()->GetList(gmk::Type_Enemy);

	if (not EnemyList)
	{
		return nullptr;
	}

	uint32 ObjIndex = GetBinData().EnemyIndexStart + InIndex;

	if (ObjIndex >= EnemyList->GetObjCount())
	{
		return nullptr;
	}

	return EnemyList->GetObj(ObjIndex)->As<gmk::ObjEnemy>();
}

uint32 gmk::ObjEnemyWave::GetEnemyCount() const
{
	return GetBinData().EnemyIndexEnd - GetBinData().EnemyIndexStart;
}

uint32 gmk::ObjEnemyWave::GetWaitTime() const
{
	return WaitTime;
}
