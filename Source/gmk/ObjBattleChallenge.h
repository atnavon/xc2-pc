#pragma once

#include "gmk.h"

#include "Obj.h"
#include "Phantom.h"

#include "mm/Function.h"

MM_NAMESPACE(gmk)

enum BattleChallengeWaveResult : uint8
{
	BattleChallengeWaveResult_None,
	BattleChallengeWaveResult_TimeUp,
	BattleChallengeWaveResult_Complete,
};

struct BattleChallengeStatus
{
	uint32 WaveIndex = 0;
	uint32 WaveCount = 0;
	gmk::BattleChallengeWaveResult WaveResult = gmk::BattleChallengeWaveResult_None;
	bool bWaveFinished = false;
};

class ObjBattleChallenge : public gmk::Obj
{
public:
	GMK_CHILD(gmk::Type_BattleChallenge, gmk::bin::ObjBattleChallenge);
	MM_RTTI_CHILD(gmk::ObjBattleChallenge, gmk::Obj);

	static const gmk::BattleChallengeStatus& GetStatus();
	static void Suspend(bool bInEnable);
	static void Terminate();

	ObjBattleChallenge();
	virtual ~ObjBattleChallenge() override;
	virtual void Create(const gmk::ObjParams& InParams) override;
	virtual void Dispose() override;
	virtual void Update(float InDeltaTime) override;
	void CreatePhantom();
	void DisposePhantom();
	void ActivateBattleLock();
	void DeactivateBattleLock();
	void SuspendAll(bool bInEnable);
	void UpdateBattleStatus(bool bInFinished);
	void SeqCheckCondition(float InDeltaTime);
	void SeqWaveStart(float InDeltaTime);
	void SeqWaveUpdate(float InDeltaTime);
	void SeqWaitNextWave(float InDeltaTime);
	bool IsPopCondMatched() const;
	gmk::ObjBattleLock* GetBattleLock() const;
	gmk::ObjEnemyWave* GetWave(uint32 InIndex) const;
	uint32 GetWaveCount() const;

private:
	static inline gmk::ObjBattleChallenge* ActiveObj = nullptr;
	static inline gmk::BattleChallengeStatus Status;

	gmk::GameCond PopCondition;
	gmk::ScenarioCond PopScenario;
	gmk::QuestCond PopQuest;
	uint32 WaveIndex = 0;
	gmk::BattleChallengeWaveResult WaveResult = gmk::BattleChallengeWaveResult_None;
	float WaitRemaining = 0.0f;
	bool bSuspend = false;
	bool bBattleLockActive = false;
	gmk::Phantom Phantom;
	mm::MemberFunction<void(gmk::ObjBattleChallenge::*)(float)> UpdateFunc;
};

MM_NAMESPACE_END()
