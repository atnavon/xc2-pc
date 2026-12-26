#pragma once

#include "btl.h"

#include "ArtsData.h"
#include "ButtonChallenge.h"

#include "gf/GfMenuCallContext.h"
#include "gf/GfSingleton.h"

#include "mm/Counter.h"
#include "mm/InlineVector.h"

MM_NAMESPACE(btl)

enum BattleGlobalFlag : uint8
{
	BattleGlobalFlag_Event,
	BattleGlobalFlag_Battle,
	BattleGlobalFlag_BattleJustStart,
	BattleGlobalFlag_HpLimitQuest,
	BattleGlobalFlag_QuestEventEnemy,
	BattleGlobalFlag_PutAwayWeapon,
	BattleGlobalFlag_AutoCamera,
	BattleGlobalFlag_TargetLock,
	BattleGlobalFlag_TargetLockPending,
	BattleGlobalFlag_ElementalComboDirector,
	BattleGlobalFlag_HikariSpAttackEnable,
	BattleGlobalFlag_AlwaysAwakening,
	BattleGlobalFlag_AwakeningOrder,
	BattleGlobalFlag_Awakening,
	BattleGlobalFlag_AwakeningFinished,
	BattleGlobalFlag_AwakeningWin,
	BattleGlobalFlag_MindEyeOrder,
	BattleGlobalFlag_MindEyeFinished,
	BattleGlobalFlag_OCGOrder,
	BattleGlobalFlag_FallDead,
	BattleGlobalFlag_GameOver,
	BattleGlobalFlag_SpPlayerZombieEnemy,
	BattleGlobalFlag_SuspendCombo,
	BattleGlobalFlag_BossEnemy,
	BattleGlobalFlag_NamedEnemy,
	BattleGlobalFlag_ScoutEnemy,
	BattleGlobalFlag_ScoutEnemyActive,
	BattleGlobalFlag_MainTarget,
	BattleGlobalFlag_ExitBattle,
	BattleGlobalFlag_ChildDead,
	BattleGlobalFlag_BattleDisadvantage,
	BattleGlobalFlag_AutoButtonChallenge,
	BattleGlobalFlag_Hikari,
	BattleGlobalFlag_Pneuma,
	BattleGlobalFlag_AlwaysHikari,
	BattleGlobalFlag_InvalidWarp,
	BattleGlobalFlag_Shift,
	BattleGlobalFlag_ShiftPending,
	BattleGlobalFlag_TutorialMenu,
	BattleGlobalFlag_QuestCompleteMenu,
	BattleGlobalFlag_PreciousMenu,
	BattleGlobalFlag_StartPartyGaugeMax,
	BattleGlobalFlag_ErrorSe,
	BattleGlobalFlag_Room,
	BattleGlobalFlag_EnableAutoBattle,
	BattleGlobalFlag_PlayerAutoOperate,
	BattleGlobalFlag_PartyGaugeLock,
	BattleGlobalFlag_SirenSpAttack,
	BattleGlobalFlag_COUNT,
};

MM_ENUM_BITMAP(BattleGlobalFlag, BattleGlobalFlags);

enum AttackDataFlag : uint8
{
	AttackDataFlag_JustDistance,
	AttackDataFlag_EndResistantAttributeBreakDamage,
	AttackDataFlag_ChainAttack,
	AttackDataFlag_PermitArts,
	AttackDataFlag_NoShootBullet,
	AttackDataFlag_Enhance,
	AttackDataFlag_EndDropHealPotion2,
	AttackDataFlag_CriticalRecastEnhanceEnd,
	AttackDataFlag_FutureViewSuccess,
	AttackDataFlag_FutureViewFailed,
	AttackDataFlag_AchieveBackAttack,
	AttackDataFlag_AngryArts,
	AttackDataFlag_Update,
	AttackDataFlag_EnableAddAttribute,
	AttackDataFlag_ValidRange,
	AttackDataFlag_EndSe,
	AttackDataFlag_COUNT,
};

MM_ENUM_BITMAP(AttackDataFlag, AttackDataFlags);

struct MapDriverRevData
{
	uint16 KizunaMax = btl::KIZUNA_GAUGE_MAX;
	uint8 ArtsSpLevel = 4;
	float AttackRate = 1.0f;
	float DefenseRate = 1.0f;
	bool bEnableSupportArts = true;
};

struct SlowData
{
	btl::SlowHandle Handle;
	btl::CharacterHandle DynamicsCharacterHandle;
	float Elapsed = 0.0f;
	float Duration = 0.0f;
	float TimeScale = 0.0f;
	uint16 DynamicsSpeed = 0;
};

struct LinkJoinData
{
	GfObjHandle ObjHandle;
	float Remaining = 0.0f;
};

struct AttackData
{
	btl::AttackHandle Handle;
	uint32 Damage = 0;
	uint32 DamageCount = 0;
	float DamageRate = 1.0f;
	btl::AttackDataFlags Flags;
	btl::CharacterHandle TargetCharacterHandle;
	GfAttribute Attribute = GfAttribute_None;
	float Timeout = 8.0f;
};

struct ElementalComboFlowData
{
	uint8 Stage = 0;
	GfAttribute Attribute = GfAttribute_None;
	uint8 PreComboId = 0;
	uint8 NextComboId[GfAttribute_COUNT - 1] = {};
	uint8 NextRouteComboId[2] = {};
	uint8 NextRouteCount = 0;
	uint8 NarratorParam = 0;
};

enum OnceSeType : uint8
{
	OnceSeType_Hate,
	OnceSeType_Guard,
	OnceSeType_NoDamage,
	OnceSeType_Absorb,
	OnceSeType_Reflect,
	OnceSeType_ComboBallBreak,
	OnceSeType_Angry,
	OnceSeType_COUNT,
};

MM_ENUM_BITMAP(OnceSeType, OnceSeBitmap);

enum TutorialType : uint8
{
	TutorialType_StartBattle,
	TutorialType_Attack,
	TutorialType_DriverArts,
	TutorialType_BladeArts,
	TutorialType_SpAttack,
	TutorialType_ElementalComboTry,
	TutorialType_BladeSupportArts,
	TutorialType_HealPotionDrop,
	TutorialType_Angry,
	TutorialType_ElementalComboRequest,
	TutorialType_ElementalComboParty,
	TutorialType_ElementalCombo,
	TutorialType_FightCombo,
	TutorialType_BattleChallengeStart,
	TutorialType_BattleChallengeEtherCube,
	TutorialType_BattleChallengeLose,
	TutorialType_BattleChallengeWin,
	TutorialType_BattleChallengeNextWave,
	TutorialType_BattleChallengeScoreAttack,
	TutorialType_BattleChallengeLevelUp,
	TutorialType_BattleChallengeThirdParty,
	TutorialType_COUNT,
};

MM_ENUM_BITMAP(TutorialType, TutorialTypeBitmap);

class BattleGlobal : public GfSingleton<btl::BattleGlobal>
{
public:
	static void PreUpdate(const fw::UpdateInfo& InUpdateInfo);
	static void Update(const fw::UpdateInfo& InUpdateInfo);
	static void PostUpdate(const fw::UpdateInfo& InUpdateInfo);
	static void NotifyMapChange();
	static void NotifyShiftNone();
	static void NotifyShiftTimeOver();
	static void NotifyLinkJoinBattle(GfObjHandle InObjHandle);
	static void SetLinkJoinNoTalk(float InDuration);
	static GfObjHandle GetLinkJoinEnemyObjHandle(const mm::Vec3& InPosition);
	static bool InputLeverGachaStick(float InAngle);
	static bool InputLeverGachaButton(uint32 InButton);
	static void ResetLeverGacha();
	static uint32 GetLeverGacha();
	static bool Tutorial(btl::TutorialType InType, btl::Character* InCharacter = nullptr, uint32 InElementalComboId = 0);
	static void ResetTutorialByBattleEnd();
	static void ApplyCameraAdjustment(mm::Vec3& InOutEye, mm::Vec3& InOutAt);
	static void BattleStartInitialize();
	static void BattleEndInitialize(bool bInMapChange);
	static void SetupDifficultyData(GfGameDifficulty InDifficulty);
	static void SetBattleJustStart(bool bInEnable);
	static void SetBattleDisadvantage(bool bInEnable);
	static void SetHpLimitQuest(bool bInEnable);
	static void SetQuestEventEnemy(bool bInEnable);
	static void SetScoutEnemy(bool bInEnable);
	static bool IsScoutEnemyActive();
	static void SetInvalidWarp(bool bInEnable);
	static bool IsInvalidWarp();
	static void SetBossEnemy(bool bInEnable);
	static void SetNamedEnemy(bool bInEnable);
	static void SetSpPlayerZombieEnemy(bool bInEnable);
	static void SetPlayerAutoOperate(bool bInEnable);
	static void SetSirenSpAttack(bool bInEnable);
	static void SetControlTargetObjHandle(GfObjHandle InObjHandle);
	static GfObjHandle GetPartyLeaderObjHandle();
	static GfObjHandle GetControlCharacterObjHandle();
	static GfObjHandle GetControlTargetObjHandle();
	static GfObjHandle GetMainTargetObjHandle();
	static GfObjHandle GetElementalComboCameraTargetObjHandle();
	static GfObjHandle GetElementalComboImmortalObjHandle();
	static GfObjHandle GetUniteComboTargetObjHandle();
	static const char* GetSeTag(btl::SeType InSeType);
	static bool CheckOnceSe(btl::OnceSeType InType);
	static void IncDeadCount(bool bInPlayer);
	static void SetFallDead();
	static void SetPutAwayWeapon();
	static void SetExitBattle(bool bInEnable);
	static void SetChildDead();
	static void AddDropPreciousItem(uint32 InItemId);
	static void SetSuspendCombo(bool bInEnable);
	static void OrderRally();
	static btl::SlowHandle RegisterSlow(float InTimeScale, float InDuration, float InDelay);
	static void SetSlowDynamicsSpeed(btl::SlowHandle InHandle, btl::CharacterHandle InCharacterHandle, uint32 InSpeed);
	static void FinalizeSlow(btl::SlowData& InSlowData);
	static void DeleteSlow(btl::SlowHandle InHandle);
	static void DeleteSlowAll();
	static btl::SlowData* GetSlowData(btl::SlowHandle InHandle);
	static bool IsSlow(btl::SlowHandle InHandle);
	static void RegisterStop(float InDuration);
	static void SetPause(btl::PauseType InType, bool bInEnable);
	static void SetNoAIBladeChange(float InDuration);
	static void SetAutoCamera(bool bInEnable);
	static void SetTargetLock();
	static void SetMoneyDamageBonusData(float InFactor, float InRateMax);
	static void SetRescueGameOverRate(float InRate);
	static void SetGameOver(bool bInEnable);
	static void SetHikari(bool bInEnable);
	static void SetAlwaysHikari(bool bInEnable);
	static void SetStartPartyGaugeMax();
	static void SetPneuma(bool bInEnable);
	static void CreateBenkeiSpWeaponEffect();
	static void DeleteBenkeiSpWeaponEffect();
	static void ShakeCameraAxis(const btl::ShakeCameraAxisParams& InParams);
	static void ShakeCameraRandom(btl::ShakeCameraRandomParams& InParams);
	static void PlayErrorSe();
	static bool SetBgm(uint32 InBgmConditionId);
	static void ResetBgm();
	static bool IsBgm(uint32 InBgmConditionId);
	static uint32 GetBgmConditionId();
	static uint32 GetPendingBgmConditionId();
	static void AddHealPotionExtraDuration(float InDuration);
	static float GetHealPotionExtraDuration();
	static void UpdateMapRev();
	static const btl::MapDriverRevData* GetMapDriverRevData(const btl::Character* InDriverCharacter, const btl::Character* InBladeCharacter);
	static const btl::MapDriverRevData* GetMapDriverRevData(uint32 InDriverId);
	static void RequestJingle();
	static void PlayJingle();
	static void StopJingle(bool bInReset);
	static void FinalizeJingle();
	static void UpdateJingle(const fw::UpdateInfo& InUpdateInfo);
	static bool IsJinglePlaying();
	static void SetElementalComboDirector(bool bInEnable);
	static void SetElementalComboImmortal(GfObjHandle InObjHandle);
	static void RegisterElementalComboCamera(fw::Camera* InCamera, GfObjHandle InTargetObjHandle);
	static void DeleteElementalComboCamera();
	static void RegisterElementalComboSlow();
	static void DeleteElementalComboSlow();
	static void DeleteDelayElementalComboSlow(float InDelay);
	static void RegisterElementalComboInvalidSlowEffect(fw::EffectHandle InEffectHandle, GfComEffectCaster* InEffectCasterComponent);
	static bool RegisterUniteComboDirector(GfObjHandle InTargetObjHandle, uint32 InUniteComboId, btl::FightComboType InFightComboType, uint8 InElementalComboId, btl::CharacterHandle InAttackerHandle, uint32 InDamageBonusLevel, uint32 InTimeBonusLevel, uint32 InPartyBonusLevel);
	static void StartUniteComboDirector();
	static void DeleteUniteComboDirector();
	static void UpdateUniteComboDirector(const fw::UpdateInfo& InUpdateInfo);
	static void SwitchPlayerAutoOperate();
	static void AddCancelComboCount(bool bInNarration);
	static uint32 GetCancelComboCount();
	static void ResetCancelComboCount();
	static void AddPartyPerfectAvoid(bool bInPlayer, int32 InCount);
	static bool UsePartyPerfectAvoid(bool bInPlayer);
	static uint32 GetAutoAttackArtsId(uint32 InDriverId, uint32 InWeaponTypeId, uint32 InChainIndex);
	static uint32 GetElementalComboStage(uint32 InElementalComboId);
	static uint32 GetElementalComboNext(uint32 InElementalComboId, GfAttribute InAttribute);
	static uint32 GetElementalComboFirst(uint32 InElementalComboId);
	static uint32 GetElementalComboRouteNext(uint32 InElementalComboId, uint32 InIndex);
	static uint32 GetElementalComboNarratorParam(uint32 InElementalComboId);
	static GfAttribute GetElementalComboAttribute(uint32 InElementalComboId);
	static GfAttributeBitmap GetElementalComboRouteFinishAttributes(uint32 InElementalComboId, GfAttributeBitmap InAllowedAttributes);
	static void OrderAwakening(float InDuration);
	static void SetAwakening(bool bInEnable);
	static void SetAwakeningFinished(bool bInEnable);
	static void SetAwakeningWin();
	static float GetAwakeningElapsed();
	static void RegisterFutureView(GfObjHandle InEnemyObjHandle, btl::AttackHandle InAttackHandle, btl::ArtsDataType InArtsDataType, uint32 InArtsId, btl::CharacterHandle InCharacterHandle, float InCoolTime);
	static void UpdateFutureView(const fw::UpdateInfo& InUpdateInfo);
	static void SpeakFutureViewVoice(btl::TalkTriggerType InTriggerType, int32 InParam);
	static void SetAttackFutureViewEnsure(btl::AttackHandle InHandle, bool bInEnable);
	static void FutureViewButtonChallengeResultProc(btl::ButtonChallengeHandle InHandle, bool bInSuccess);
	static const btl::ArtsData& GetFutureViewArtsData();
	static uint32 GetFutureViewRandomSeed(uint32 InValue1, uint32 InValue2);
	static bool IsFutureView();
	static bool IsFutureViewFilter();
	static bool IsFutureViewEnemy(GfObjHandle InObjHandle);
	static bool IsEndFutureViewCoolTime();
	static void OrderMindEye(float InDuration);
	static void CancelMindEyeOrder();
	static void SetMindEyeFinished();
	static bool IsMindEyeOrder(bool bInPending);
	static bool IsMindEyeFinished();
	static void OrderOCG(float InDuration);
	static void CancelOCGOrder();
	static void ResetOCG();
	static void StartOCG(float InDuration, btl::CharacterHandle InCharacterHandle);
	static void EndOCG();
	static void ContinueOCG();
	static void ResultOCG();
	static void UpdateOCG(const fw::UpdateInfo& InUpdateInfo);
	static void SetupOCGBonus();
	static float GetOCGDamageRate();
	static float GetOCGRecastRate();
	static float GetOCGResistRate();
	static float GetOCGRemainingRate();
	static uint32 GetOCGCount();
	static uint32 GetOCGDamageBonus();
	static uint32 GetOCGRecastBonus();
	static uint32 GetOCGResistBonus();
	static void AddOCGCount(const btl::ArtsData* InArtsData);
	static void AddOCGDamage(uint32 InGroupIndex, uint32 InDamage);
	static void AddOCGTime(btl::OCGAddTimeType InType);
	static bool IsOCG();
	static bool IsOCGOrder(bool bInPending);
	static bool IsOCGResult();
	static btl::AttackHandle CreateAttackData(GfObjHandle InTargetObjHandle);
	static btl::AttackData* GetAttackData(btl::AttackHandle InHandle);
	static void UpdateAttackData(btl::AttackHandle InHandle);
	static void AddAttackDamage(btl::AttackHandle InHandle, GfObjHandle InTargetObjHandle, uint32 InDamage, bool bInCreateNew);
	static void AddAttackDamageRate(btl::AttackHandle InHandle, float InRate, bool bInEnhance);
	static void MulAttackDamageRate(btl::AttackHandle InHandle, float InRate, bool bInEnhance);
	static void SetValidAttackRange(btl::AttackHandle InHandle, bool bInEnable);
	static void SetEnableAddAttributeAttack(btl::AttackHandle InHandle, bool bInEnable);
	static void SetResistantAttributeBreakDamageEnd(btl::AttackHandle InHandle);
	static void SetJustDistanceAttack(btl::AttackHandle InHandle);
	static void SetAchieveBackAttack(btl::AttackHandle InHandle, bool bInEnable);
	static void SetAttackAttribute(btl::AttackHandle InHandle, GfAttribute InAttribute);
	static void SetShootBulletAttack(btl::AttackHandle InHandle, bool bInEnable);
	static void SetPermitArtsAttack(btl::AttackHandle InHandle);
	static void SetAngryArtsAttack(btl::AttackHandle InHandle);
	static void SetCriticalRecastEnhanceEnd(btl::AttackHandle InHandle);
	static void SetEndDropHealPotion2(btl::AttackHandle InHandle);
	static void EndAttackSe(btl::AttackHandle InHandle);
	static GfObjHandle GetAttackMainTargetHandle(btl::AttackHandle InHandle);
	static uint32 GetAttackDamage(btl::AttackHandle InHandle);
	static float GetAttackDamageRate(btl::AttackHandle InHandle, bool& bOutEnhance);
	static GfAttribute GetAttackAttribute(btl::AttackHandle InHandle);
	static btl::FutureViewResult GetAttackFutureViewResult(btl::AttackHandle InHandle);
	static bool IsValidAttackRange(btl::AttackHandle InHandle);
	static bool IsJustDistanceAttack(btl::AttackHandle InHandle);
	static bool IsAchieveBackAttack(btl::AttackHandle InHandle);
	static bool IsShootBulletAttack(btl::AttackHandle InHandle);
	static bool IsPermitArtsAttack(btl::AttackHandle InHandle);
	static bool IsChainAttackDamage(btl::AttackHandle InHandle);
	static bool IsEnableAddAttributeAttack(btl::AttackHandle InHandle);
	static bool IsEnableResistantAttributeBreakDamage(btl::AttackHandle InHandle);
	static bool IsPlayAttackSe(btl::AttackHandle InHandle);
	static bool IsAngryArtsAttack(btl::AttackHandle InHandle);
	static bool IsEndCriticalRecastEnhance(btl::AttackHandle InHandle);
	static bool IsEndDropHealPotion2(btl::AttackHandle InHandle);
	static bool IsEnableBattle();
	static bool IsEvent();
	static bool IsBattle();
	static bool IsAutoCamera();
	static bool IsRoom();
	static bool IsBattleStartNow();
	static bool IsQuestEventEnemy();
	static bool IsChildDead();
	static bool IsBossEnemy();
	static bool IsNamedEnemy();
	static bool IsSpPlayerZombieEnemy();
	static bool IsHpLimitQuest();
	static bool IsBattleDisadvantage();
	static bool IsPutAwayWeapon();
	static bool IsExitBattle();
	static bool IsFallDead();
	static bool IsGameOver();
	static bool IsMainTarget();
	static bool IsPlayerAutoOperate();
	static bool IsButtonChallengeAutoSuccess();
	static bool IsSuspendCombo();
	static bool IsPause(btl::PauseType InType = btl::PauseType_COUNT);
	static bool IsElementalComboDirector();
	static bool IsElementalComboCameraProc();
	static bool IsUniteComboCameraProc();
	static bool IsValidAutoMode();
	static float GetDifficultyEnemyPower();
	static float GetDifficultyChainAttackDamageRate();
	static float GetDifficultyAwakeningPartyGauge();
	static float GetDifficultyBossReactionRate();
	static float GetDifficultyPlayerCriticalChainRate();
	static float GetDifficultyEnemyRecastRate();
	static float GetDifficultyPlayerBladeArtsRecastRate();
	static float GetDifficultyPlayerHpRecoveryRate();
	static float GetDifficultyPlayerSupportArtsRecastRate();
	static float GetDifficultyPlayerPartyGaugeRate();
	static float GetDifficultyEnemyDebuffDurationRate();
	static float GetDifficultyEnemyFightComboSpeedRate();
	static float GetDifficultyElementalComboSpeedRate();
	static float GetDifficultyHateDecayRate();
	static float GetDifficultyEnhanceBallHateMin();
	static float GetDifficultyEnhanceBallHateRate();
	static float GetDifficultyEnhanceBallRecastRate();
	static float GetDifficultyEnemyStatusRate();
	static bool IsDifficultyEasy();
	static bool IsDifficultyEasyOrNormal();
	static bool IsDifficultyAngryBuff();
	static bool IsRally();
	static bool IsPartyGaugeLock();
	static bool IsSirenSpAttack();
	static bool IsPreciousMenu();
	static bool IsQuestCompleteMenu();
	static bool IsTutorialMenu();
	static bool IsMenu();
	static bool IsNoAIBladeChange();
	static bool IsAwakening();
	static bool IsAlwaysAwakening();
	static bool IsAlwaysHikari();
	static bool IsAwakeningOrder(bool bInPending);
	static bool IsAwakeningFinished();
	static bool IsAwakeningWin();
	static bool IsHikari();
	static bool IsPneuma();
	static bool IsHikariSpAttackEnable();
	static bool IsShift();
	static uint32 GetBattleId();
	static uint32 GetPartyGaugeMax();
	static void SetPartyGaugeMax(uint32 InValue);
	static uint32 GetRexGroupIndex();
	static uint32 GetElmaGroupIndex();
	static uint32 GetHomuraSlot();
	static uint32 GetHomuraHikariSlot();
	static uint32 GetPlayerDeadCount();
	static uint32 GetEnemyDeadCount();
	static float GetRealTimeElapsed();
	static float GetPlaySpeed();
	static float GetMoneyDamageBonusRate();
	static float GetRescueGameOverRate();
	static float GetEtherCubeDropRate();
	static float GetMoveYMin();

	BattleGlobal();
	virtual ~BattleGlobal() override;
	void InitializeAutoAttackArts();
	void InitializeElementalComboFlow();

private:
	static constexpr uint32 ELEMENTAL_COMBO_MAX = 50;

	btl::BattleGlobalFlags Flags;
	GfObjHandle PartyLeaderObjHandle;
	GfObjHandle ControlCharacterObjHandle;
	GfObjHandle ControlTargetObjHandle;
	GfObjHandle MainTargetObjHandle;
	btl::PauseBitmap PauseBitmap;
	btl::OnceSeBitmap OnceSeBitmap;
	uint16 PlayerDeadCount = 0;
	uint16 EnemyDeadCount = 0;
	uint8 PerfectAvoidCount[2] = {};
	float StopRemaining = 0.0f;
	float TimeScale = 1.0f;
	float RealTimeElapsed = 1.0f;
	float PlaySpeed = 1.0f;
	float LinkJoinNoTalkRemaining = -1.0f;
	uint32 LinkJoinLevelMax = 0;
	mm::InlineVector<btl::LinkJoinData, 8> LinkJoins;
	mm::InlineVector<uint16, 70> DropPreciousItemIds;
	float LeverGachaButtonCooldowns[4] = {};
	uint16 LeverGachaStickAngles[2] = { UINT16_MAX, UINT16_MAX };
	uint8 LeverGachaValue = 0;
	uint8 LeverGachaCounter = 0;
	bool bLeverGachaUpdate = false;
	float NoAIBladeChangeRemaining = -1.0f;
	float MoneyDamageBonusRate = 0.0f;
	float MoneyDamageBonusFactor = 0.0f;
	float MoneyDamageBonusRateMax = 0.0f;
	float RescueGameOverRate = 0.0f;
	float HealPotionExtraDuration = 0.0f;
	float MoveYMin = 0.0f;
	uint32 CachedMoney = UINT32_MAX;
	uint32 BattleId = 0;
	uint32 CancelComboCount = 0;
	uint16 BgmConditionId = 0;
	uint16 PendingBgmConditionId = 0;
	uint8 BgmPriority = UINT8_MAX;
	bool bPendingJingle = false;
	uint8 JingleState = 0;
	float JingleTime = 0.0f;
	GfSoundHandle JingleSoundHandle;
	GfSoundCategoryHandle JingleSoundCategoryHandle;
	uint8 CancelComboNarrationIndex = 0;
	uint8 PartyGaugeMax = btl::PARTY_GAUGE_SEGMENT_COUNT;
	uint8 RexPartyIndex = NO_INDEX;
	uint8 HomuraSlotIndex = NO_INDEX;
	uint8 ElmaPartyIndex = NO_INDEX;
	bool bPendingRally = false;
	bool bRally = false;
	btl::ShakeCameraManager* ShakeCameraManager = nullptr;
	mm::InlineVector<btl::SlowData, 20> Slows;
	GfGameDifficulty Difficulty = GfGameDifficulty_INVALID;
	uint8 DifficultyUpdateCounter = 0;
	float DifficultyEnemyPower = 1.0f;
	float DifficultyChainAttackDamageRate = 1.0f;
	float DifficultyAwakeningPartyGauge = 0.0f;
	float DifficultyBossReactionRate = 1.0f;
	float DifficultyPlayerCriticalChainRate = 1.0f;
	float DifficultyEnemyRecastSpeed = 1.0f;
	float DifficultyPlayerArtsRecastSpeed = 1.0f;
	float DifficultyPlayerHpRecoveryRate = 1.0f;
	float DifficultyPlayerSupportRecastSpeed = 1.0f;
	float DifficultyEnemyStatusRate = 1.0f;
	float DifficultyPlayerPartyGaugeRate = 1.0f;
	float DifficultyEnemyDebuffDurationRate = 1.0f;
	float DifficultyEnemyFightComboSpeedRate = 1.0f;
	float DifficultyElementalComboSpeedRate = 1.0f;
	float DifficultyHateDecayRate = 1.0f;
	float DifficultyEnhanceBallHateMin = 0.0f;
	float DifficultyEnhanceBallHateRate = 0.0f;
	float DifficultyEnhanceBallRecastRate = 0.0f;
	bool bDifficultyAngryBuff = false;
	float EtherCubeDropRate = 1.0f;
	float ScoutEnemyRemaining = -1.0f;
	mm::Ref<fw::Camera> ElementalComboCamera;
	GfObjHandle ElementalComboCameraTargetObjHandle;
	GfObjHandle ElementalComboImmortalObjHandle;
	btl::SlowHandle ElementalComboSlowHandle;
	fw::EffectHandle ElementalComboInvalidSlowEffectHandle;
	GfComEffectCaster* ElementalComboInvalidSlowEffectCasterComponent = nullptr;
	GfObjHandle UniteComboTargetObjHandle;
	uint8 UniteComboId = 0;
	btl::FightComboType UniteComboFightComboType = btl::FightComboType_None;
	uint8 UniteComboElementalComboId = 0;
	btl::CharacterHandle UniteComboAttackerHandle;
	uint8 UniteComboDamageBonusLevel = 0;
	uint8 UniteComboTimeBonusLevel = 0;
	uint8 UniteComboPartyBonusLevel = 0;
	btl::SlowHandle UniteComboSlowHandle;
	mm::Ref<GfFusionComboCamera> UniteComboCamera;
	GfObjHandle UniteComboCameraTargetObjHandle;
	bool bUniteComboDirector = false;
	bool bUniteComboDirectorUI = false;
	bool bUniteComboDirectorNarrator = false;
	uint8 UniteComboDirectorId = 0;
	float UniteComboDirectorElapsedFrame = 0.0f;
	float UniteComboDirectorDelayElapsed = 0.0f;
	float UniteComboWaitRemaining = 0.0f;
	float AwakeningOrderRemaining = -1.0f;
	float AwakeningElapsed = 0.0f;
	float MindEyeOrderRemaining = -1.0f;
	uint8 FutureViewState = 0;
	bool bFutureViewMenuOpen = false;
	uint8 FutureViewSuccessCount = 0;
	uint16 FutureViewArtsId = 0;
	btl::ArtsDataType FutureViewArtsDataType = btl::ArtsDataType_Driver;
	float FutureViewElapsed = 0.0f;
	float FutureViewCoolTime = -1.0f;
	GfObjHandle FutureViewEnemyObjHandle;
	fw::EffectHandle FutureViewEffectHandle;
	btl::AttackHandle FutureViewAttackHandle;
	btl::ButtonChallengeHandle FutureViewButtonChallengeHandle;
	btl::CharacterHandle FutureViewCharacterHandle;
	btl::CharacterHandle FutureViewShulkCharacterHandle;
	uint32 FutureViewRandoms[16] = {};
	mm::Ref<GfMenuCallContext> FutureViewCallContext;
	uint8 OCGState = 0;
	bool bOCGMenuOpen = false;
	bool bOCGResultDisp = false;
	btl::CharacterHandle OCGCharacterHandle;
	uint16 OCGCount = 0;
	uint16 OCGDamageBonus = 0;
	uint16 OCGRecastBonus = 0;
	uint16 OCGResistBonus = 0;
	float OCGDamageRate = 0.0f;
	float OCGRecastRate = 0.0f;
	float OCGResistRate = 0.0f;
	float OCGRemaining = 0.0f;
	float OCGOrderRemaining = -1.0f;
	float OCGAddTime = 0.0f;
	uint32 OCGContinueCount = 0;
	uint32 OCGGroupDamage[btl::PLAYER_GROUP_MAX] = {};
	mm::Ref<GfMenuCallContext> OCGResultCallContext;
	fw::EffectHandle SpBenkeiWeaponEffectHandle;
	btl::ButtonChallenge ButtonChallenge;
	btl::TutorialTypeBitmap TutorialBitmap;
	uint32 MapRevId = 0;
	btl::MapDriverRevData MapDriverRevData[9];
	uint16 AutoAttackArtsTable[GF_DRIVER_MAX][GF_WEAPON_TYPE_MAX][btl::AUTO_ATTACK_MAX];
	mm::FixedCounter<uint32, 0, UINT32_MAX - 1> AttackHandleCounter;
	mm::FixedCounter<uint32, 0, UINT32_MAX - 1> SlowHandleCounter;
	btl::ElementalComboFlowData ElementalComboFlow[ELEMENTAL_COMBO_MAX];
	mm::InlineVector<btl::AttackData, 1000> Attacks;
};

MM_NAMESPACE_END()
