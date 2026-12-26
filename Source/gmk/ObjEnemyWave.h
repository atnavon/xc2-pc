#pragma once

#include "gmk.h"

#include "Acc.h"
#include "Enemy.h"
#include "Obj.h"
#include "Phantom.h"

#include "mm/Function.h"
#include "mm/InlineVector.h"

MM_NAMESPACE(gmk)

enum EnemyWaveState : uint8
{
	EnemyWaveState_None,
	EnemyWaveState_Pop,
	EnemyWaveState_PopWait,
	EnemyWaveState_PopEnd,
};

struct EnemyWaveInfo
{
	gmk::ObjEnemy* Obj = nullptr;
	uint32 Index = NO_INDEX;
	float Elapsed = 0.0f;
	gmk::EnemyWaveState State = gmk::EnemyWaveState_None;
	gmk::EnemyWavePopInfo PopInfo;
};

struct EnemyWavePopStatus
{
	uint32 Current = 0;
	uint32 Pending = 0;
	uint32 Waiting = 0;
	uint32 Total = 0;
	uint32 Defeated = 0;
};

class ObjEnemyWave : public gmk::Obj
{
public:
	GMK_CHILD(gmk::Type_EnemyWave, gmk::bin::ObjEnemyWave);
	MM_RTTI_CHILD(gmk::ObjEnemyWave, gmk::Obj);

	ObjEnemyWave();
	virtual ~ObjEnemyWave() override;
	virtual void Create(const gmk::ObjParams& InParams) override;
	virtual void Dispose() override;
	virtual void Update(float InDeltaTime) override;
	virtual void OnPlayerAccessed(GfObjHandle InGameObjHandle) override;
	virtual GfObjHandle GetGameObjHandle(uint32 InIndex) const override;
	void CreatePhantom();
	void DisposePhantom();
	void CreateBattleLock();
	void DisposeBattleLock();
	void ActivateBattleLock();
	void DeactivateBattleLock();
	void CreateGameObj();
	void DisposeGameObj();
	void Reset();
	void ResetAllEnemies();
	void StartWave();
	void ForceComplete();
	void RequestPopWaveEnemy(uint32 InCurrentCount, uint32 InPendingCount, uint32 InAllowCount, float InDeltaTime);
	void SetPassiveMode();
	void SetPassiveModeStart();
	void SetSuspend(bool bInEnable);
	void ApplyEnemyPopCondMatched(bool bInMatched);
	void SeqWaitAccessing(float InDeltaTime);
	void SeqWaitPlayerIntoPhantom(float InDeltaTime);
	void SeqUpdate(float InDeltaTime);
	void SeqAbort(float InDeltaTime);
	void SeqAbortWait(float InDeltaTime);
	void SeqFinish(float InDeltaTime);
	bool IsPopCondMatched() const;
	bool IsPopCondMatchedExceptDist() const;
	bool IsInOperating() const;
	bool IsFinish() const;
	bool IsAccessMode() const;
	gmk::EnemyWavePopStatus GetPopStatus();
	mm::Vec3 GetFieldCenter() const;
	gmk::ObjBattleLock* GetBattleLock() const;
	gmk::ObjEnemy* GetEnemy(uint32 InIndex) const;
	uint32 GetEnemyCount() const;
	uint32 GetWaitTime() const;

private:
	GfObjHandle GameObjHandle;
	gmk::GameCond PopCondition;
	gmk::ScenarioCond PopScenario;
	gmk::QuestCond PopQuest;
	gmk::TimeCond PopTime;
	gmk::WeatherCond PopWeather;
	gmk::DistCond PopDistance;
	uint16 WaitTime = 0;
	uint8 InstanceMax = 0;
	bool bBattleLockActive = false;
	bool bPassiveMode = false;
	bool bPassiveModeStart = false;
	bool bSuspend = false;
	bool bFinish = false;
	gmk::Acc BattleLockAcc;
	gmk::Phantom Phantom;
	mm::InlineVector<gmk::EnemyWaveInfo, 32> Enemies;
	mm::MemberFunction<void(gmk::ObjEnemyWave::*)(float)> UpdateFunc;
};

MM_NAMESPACE_END()
