#pragma once

#include "btl.h"

#include "gf/GfArenaCommon.h"
#include "gf/GfSingleton.h"

MM_NAMESPACE(btl)

enum BattleChallengeFailType : uint8
{
	BattleChallengeFailType_None,
	BattleChallengeFailType_Lose,
	BattleChallengeFailType_Retry,
	BattleChallengeFailType_GiveUp,
};

class BattleChallengeManager : public GfSingleton<btl::BattleChallengeManager>
{
public:
	static void PreUpdate(const fw::UpdateInfo& InUpdateInfo);
	static void Update(const fw::UpdateInfo& InUpdateInfo);
	static void Start();
	static void End();
	static void Retry();
	static void NotifyStartTelop();
	static void RetireProc();
	static void DropLoseEtherCube();
	static void ResetPlayerAttackData();
	static void AddScore(uint32 InScore);
	static void AddScore(btl::BattleChallengeScoreType InScoreType, btl::Character* InCharacter);
	static void AddEtherCube(uint32 InCount);
	static void ResetData();
	static bool UpdateWaveData();
	static bool CheckChallengeFailure();
	static void CreateTelop(bool bInSuccess);
	static void SetBgm(uint32 InConditionId);
	static GfArenaChallengeType GetChallengeType();
	static uint32 GetChallengeId();
	static uint32 GetBgmConditionId();
	static float GetWinWalkRestTime(bool& bOutTimeLimitNotice);
	static float GetChallengeTime();
	static float GetEtherCubeDropRate();
	static bool IsChallengeTimeWarning();
	static bool IsProc();
	static bool IsRetryProc();
	static bool IsBattle();
	static bool IsExit();
	static bool IsResult();
	static bool IsWin();
	static bool IsWaveInterval();
	static bool IsWaveFinished();
	static bool IsEnableReturnHome();
	static bool IsEnableOperate();
	static bool IsEnableResultProgress();
	static bool IsEnableEnemyBattle();
	static bool IsEnableAutoHeal();

	BattleChallengeManager();
	virtual ~BattleChallengeManager() override;

private:
	uint8 State = 0;
	uint32 ChallengeId = 0;
	uint32 BgmConditionId = 0;
	GfArenaChallengeType ChallengeType = GfArenaChallengeType_COUNT;
	btl::BattleChallengeFailType FailType = btl::BattleChallengeFailType_None;
	uint32 WaveCount = 0;
	uint32 WaveIndex = 0;
	bool bEnableOperate = false;
	bool bFailed = false;
	bool bTimeUp = false;
	bool bRetireWindowOpen = false;
	float ElapsedGameTime = 0.0f;
	float ElapsedRealTime = 0.0f;
	float ChallengeTime = 0.0f;
	float StartTutorialRemaining = 0.0f;
	mm::Ref<GfMenuCallContext> TelopCallContext;
};

MM_NAMESPACE_END()
