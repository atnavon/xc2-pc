#pragma once

#include "gmk.h"

#include "Common.h"

#include "gf/GfEnemyCommon.h"

#include "mm/Function.h"

MM_NAMESPACE(gmk)

static constexpr uint32 ENEMY_TYPE_MAX = 4;

enum EnemyCondFlag : uint8
{
	EnemyCondFlag_PopCommon,
	EnemyCondFlag_PopDist,
	EnemyCondFlag_DepopDist,
	EnemyCondFlag_COUNT,
};

MM_ENUM_BITMAP(EnemyCondFlag, EnemyCondFlags);

struct EnemyParams
{
	gmk::Obj* Obj = nullptr;
	gmk::IEnemy* Interface = nullptr;
	const bdat::Sheet* Sheet = nullptr;
	uint32 Id = 0;
};

struct EnemyForcePopParams
{
	uint8 GenusId = 0;
	float BattleDelay = 0.0f;
	bool bPopAll = false;
};

struct EnemyWavePopInfo
{
	uint16 TimerCond = 0;
	bool bParty = false;
	uint8 Priority = 0;
	uint8 PopCountCond = 0;
	uint8 BattleLockIndex = 0;
};

struct EnemyPopTypeInfo
{
	uint16 ArrangeId = 0;
	uint8 GenusId = 0;
	int8 LevelRev = 0;
	uint8 Chance = 0;
	uint8 PopCountMax = 0;
	uint8 ActMoveId = 0;
	GfEnemyActType ActType = GfEnemyActType_Walk;
	uint8 QuestCount = 0;
	uint8 DeadCount = 0;
	bool bNavi = false;
	float ChestHeight = 0.0f;
	float WaitElapsed = 0.0f;
	mm::Vector<GfObjHandle>* WaitingGameObjHandles = nullptr;
	mm::Vector<GfObjHandle>* GameObjHandles = nullptr;
};

struct EnemyPopInfo
{
	bool bValid = false;
	bool bPriority = false;
	GfEnemyPopAction PopAction = GfEnemyPopAction_Default;
	gmk::EnemyPopTypeInfo Types[gmk::ENEMY_TYPE_MAX];
};

class Enemy
{
public:
	Enemy();
	~Enemy();
	void Create(const gmk::EnemyParams& InParams);
	void Dispose();
	void Update(float InDeltaTime);
	void SeqUpdatePopDepop(float InDeltaTime);
	void SeqUpdateRepop(float InDeltaTime);
	void SeqWaitFadeOut(float InDeltaTime);
	void CreateGameObjs();
	void DisposeGameObjs(bool bInFadeOut, bool bInCheckEnable);
	void RemoveGameObj(GfObjHandle InGameObjHandle);
	void RemoveGameObj(GfObjHandle InGameObjHandle, bool bInDead);
	void CreateSquad(uint32 InSquadId, uint32 InMemberCount, float InScale);
	void DisposeSquad();
	void OnEnemyDead(GfObjHandle InGameObjHandle);
	bool HasArrangeId(uint32 InArrangeId, bool bInGuaranteeOnly);
	bool HasArrangeId(const gmk::EnemyPopTypeInfo& InTypeInfo, uint32 InArrangeId, bool bInGuaranteeOnly);
	bool HasGenusId(uint32 InGenusId, bool bInGuaranteeOnly);
	bool HasGenusId(const gmk::EnemyPopTypeInfo& InTypeInfo, uint32 InGenusId, bool bInGuaranteeOnly);
	void SetTriggerPopCondMatched(bool bInMatched);
	bool ClearRepopCounter();
	void SetWaveBound();
	void SetWaveJustPop();
	bool RequestForcePop(const gmk::EnemyForcePopParams& InParams);
	bool IsForcePopRequested() const;
	void RemoveDefeatedNamedEnemyInfo();
	void SetDisp(bool bInDisp);
	void ApplyDisp();
	void ApplyDisp(GfObjHandle InGameObjHandle);
	void CreatePopInfo(const bdat::Sheet* InSheet, uint32 InBdatId, uint8 InGenusId);
	void DisposePopInfo();
	void DisposePopInfo(gmk::EnemyPopTypeInfo& InTypeInfo);
	void UpdatePopInfo();
	void UpdatePopWaiting(float InDeltaTime);
	void UpdatePopDepopCond();
	bool IsPopDistCondMatched() const;
	bool IsDepopDistCondMatched() const;
	bool IsPopCondMatchedExceptDist() const;
	bool IsPopCondMatchedOfSummon() const;
	bool IsInvincibleCondMatched() const;
	bool FindPopPosRot(mm::Vec3& OutPosition, mm::Vec3& OutRotation, GfObjHandle InGameObjHandle, const gmk::EnemyPopTypeInfo& InTypeInfo);
	void FixPopPosRotTimeout(mm::Vec3& OutPosition, mm::Vec3& OutRotation, GfObjHandle InGameObjHandle);
	bool CanPopGameObj() const;
	bool CanDepopGameObj() const;
	bool IsPopFinished() const;
	bool IsPopFinished(const gmk::EnemyPopTypeInfo& InTypeInfo) const;
	bool IsDefeatedNamed(const gmk::EnemyPopTypeInfo& InTypeInfo) const;
	bool IsValid() const;
	bool IsValid(const gmk::EnemyPopTypeInfo& InTypeInfo) const;
	bool IsValidView() const;
	bool IsPopInfoValid() const;
	bool IsPopWaveRequest() const;
	bool IsRepop() const;
	bool IsGameObjExist() const;
	uint32 GetPopCountMax() const;
	uint32 GetGameObjCount() const;
	uint32 GetGameObjCount(const gmk::EnemyPopTypeInfo& InTypeInfo) const;
	GfObjHandle GetGameObjHandle(uint32 InIndex) const;
	GfObjHandle GetGameObjHandle(const gmk::EnemyPopTypeInfo& InTypeInfo, uint32 InIndex) const;
	gmk::Squad* GetSquad() const;
	const gmk::EnemyWavePopInfo& GetWavePopInfo() const;
	const gmk::DistHeightCond& GetDepopDistance() const;
	uint8 GetSummonBitmap() const;

private:
	gmk::EnemyParams Params;
	bool bPriority = false;
	bool bMultiBindSp = false;
	uint8 SummonBitmap = 0;
	uint16 SquadId = 0;
	uint16 SquadScale = 0;
	gmk::GameCond PopCondition;
	gmk::ScenarioCond PopScenario;
	gmk::QuestCond PopQuest;
	gmk::TimeCond PopTime;
	gmk::WeatherCond PopWeather;
	gmk::CloudCond PopCloud;
	gmk::GameCond InvincibleCondition;
	gmk::QuestCond InvincibleQuest;
	gmk::DistHeightCond PopDistance;
	gmk::DistHeightCond DepopDistance;
	gmk::EnemyPopInfo PopInfo;
	gmk::EnemyCondFlags CondFlags;
	bool bDisp = true;
	bool bForcePop = false;
	bool bForcePopRequest = false;
	bool bForcePopAll = false;
	bool bTrigger = false;
	bool bTriggerPopCondMatched = false;
	bool bClearRepopCounter = false;
	bool bWaveJustPop = false;
	bool bWaveBound = false;
	gmk::EnemyWavePopInfo WavePopInfo;
	gmk::EnemyForcePopParams ForcePopParams;
	float RepopTime = 0.0f;
	float RepopRemaining = 0.0f;
	gmk::Squad* Squad = nullptr;
	mm::MemberFunction<void(gmk::Enemy::*)(float)> UpdateFunc;
};

MM_NAMESPACE_END()
