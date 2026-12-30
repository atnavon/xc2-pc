#pragma once

#include "gf.h"

#include "GfSingleton.h"
#include "IGfEvent.h"
#include "IGfQuestEvent.h"

MM_NAMESPACE(gf)

class GfGameManager : public GfSingleton<GfGameManager>, public IGfEvent, public IGfQuestEvent
{
public:
	static void Update(const fw::UpdateInfo& InUpdateInfo);
	static void PostUpdate(const fw::UpdateInfo& InUpdateInfo);
	static void Clear();
	static void SetupGame();
	static void UpdateParams();
	static void SetFallbackControlMoverPosition(const mm::Vec3& InPosition);
	static void SetState(GfGameStateType InState, bool bInKeepReserve);
	static void SetMapId(uint32 InMapId, uint32 InMapJumpId);
	static void SetTarget(GfObjHandle InObjHandle);
	static void SetAccessTarget(GfObjHandle InObjHandle);
	static void SetEnableCollisionVelocity(bool bInEnable);
	static void SetStopMainMenuOpenForGmk(bool bInEnable);
	static void SetDisablePlayerCameraPauseForTitle(bool bInDisable);
	static void SetPneumaWeaponExtraMesh(bool bInEnable, float InFadeDuration);
	static void SetGmkTutorialSequenceOk(bool bInEnable);
	static void SetGmkTutorialMoverOk(bool bInEnable);
	static void SetStartGame();
	static void LeaveGame();
	static void EnterBattle(bool bInEnable);
	static void DestroyBattleEnemy();
	static uint32 GetMapId();
	static uint32 GetMapJumpId();
	static uint32 GetMapZoneId();
	static float GetFieldSpeed(const fw::UpdateInfo& InUpdateInfo);
	static bool IsFullscreenMenu();
	static bool IsInnerState(GfGameStateType InState);
	static bool IsMapJump();
	static bool IsMapJumpWithSaveData();
	static bool IsEvent(bool bInCheckInner);
	static bool IsEventWait();
	static bool IsGameOver();
	static bool IsTalkOk();
	static bool IsTalking();
	static bool IsAutoTalkOk();
	static bool IsFading(uint8 InPriority = UINT8_MAX);
	static bool IsFadeOut();
	static bool IsFadeClear();
	static bool IsGameStarting();
	static bool IsLeaveGame();
	static bool IsGameObjEmpty();
	static bool IsAssetNumberInvalid();
	static bool IsControlFree();
	static bool IsClearGame();
	static bool IsEnableNamedRecord();
	static bool IsField();
	static bool IsBattle();
	static bool IsBattleStop();
	static bool IsInvalidBattleStop();
	static bool IsChangeNormalHomuraForce(uint32 InBladeId);
	static bool IsEnableHoodHomuraEnterBattle(bool bInFullCheck);
	static bool IsEnableHoodHomuraScenes();
	static bool IsBattleChallengeInstalled();
	static bool IsBattleChallengeActive();
	static bool IsEnableShulkFiorungField();
	static bool IsEnableElmaField();
	static bool IsEnemyChangeBattleOk();
	static bool IsStopBattleSequence();
	static bool IsRoom();
	static bool IsNight();
	static bool IsBladeChange();
	static bool IsPlayerDead();
	static bool IsPlayerDeadSequence();
	static bool IsPlayerPause();
	static bool IsSalvage();
	static bool IsForceEventBgm();
	static bool IsForceBossBattleBgm();
	static bool IsEnableSpecialBgm();
	static bool IsPlayerCameraPause();
	static bool IsVibrationDisable();
	static bool IsLandmarkUIOk();
	static bool IsEnableOpenMainMenu();
	static bool IsEnableOpenMainMenuSequence();
	static bool IsEnablePlayerDeadSequence();
	static bool IsEnableFieldAccess();
	static bool IsFieldLockMessageOk();
	static bool IsEnableCreateBattleLock();
	static bool IsEnableGimmickPhantomDamage();
	static bool IsEnableFieldBattleTarget();
	static bool IsEnableFieldGetPrecious();
	static GfGameDifficulty GetBattleDifficulty();
	static uint32 GetBattleDifficultyParam(uint32 InParamId);
	static bool IsEnableAutoBattle();
	static bool IsEnableAutoButtonChallenge();
	static bool IsEnableEnemyAggression();
	static bool IsDisableUniqueIdle();
	static bool IsDisableJumpForRide();
	static bool IsDisableAutoRun();
	static bool IsDisableDrawWeapon();
	static bool IsDisableFieldDamage();
	static bool IsWaitGmkPopForMapjump();
	static bool IsPartyCreateForMapJump();
	static bool IsMapJumpOk();
	static bool IsPlayEvent();
	static bool IsPlayEventOk();
	static bool IsPlaySequenceClear();
	static bool IsPlayEnemyVoice();
	static bool IsPlayPartyMemberVoice();
	static bool IsPlayEventHideCharacter(GfObjHandle InObjHandle);
	static bool IsStopMainMenuOpenForGmk();
	static bool IsGmkTutorialOk();
	static bool IsGmkTutorialSequenceOk();
	static bool IsGmkTutorialMoverOk();
	static bool IsMetJiji();
	static bool IsRexAwakening();
	static bool IsControlMoverBattle();
	static bool IsEnableCollisionVelocity();
	static bool IsPartyMover(GfObjHandle InObjHandle);
	static bool IsBusyBladeCreateEvent();
	static bool IsElevatorMoveOk(uint32 InPartId);
	static bool IsWeatherSe();
	static bool IsPlayerFinishBattleState();
	static bool IsExecTutorial();
	static bool IsEventTutorial(uint32 InEventId);
	static bool IsExecQuestComplete();
	static bool IsExistBossEnemy();
	static bool IsExistBossEnemyWithHp();
	static bool IsEnableRoomForHikariSpAttack();
	static bool IsStopEnemyAttack();
	static bool IsDispQuestCompleteMenu();
	static bool IsDispPreciousMenu();
	static GfObjHandle GetPartyLeader();
	static GfObjHandle GetControlMover();
	static mm::Vec3 GetControlMoverPosition();
	static mm::Vec3 GetControlMoverRotation();
	static const GfOwnerBonus& GetOwnerBonus();
	static GfDeadType GetDeadType();

	GfGameManager();
	virtual ~GfGameManager() override;
	virtual void IGfEvent_OpenMainMenu() override;
	virtual void IGfEvent_OpenPortal() override;
	virtual void IGfEvent_ChangeGameDifficulty() override;
	virtual void IGfEvent_Buy(uint32 InItemId, uint32 InCount, uint32 InShopId) override;
	virtual void IGfEvent_ReleaseDriverArts(uint32 InDriverId, uint32 InArtsId, bool bInPopup) override;
	virtual void IGfEvent_HikariCurrent(bool bInEnable) override;
	virtual void IGfEvent_GameState(GfGameStateType InPrevState, GfGameStateType InState) override;
	virtual void IGfEvent_PartyMemberOk(bool bInOk, uint32 InPartyIndex) override;
	virtual void IGfEvent_ItemAdd(uint32 InItemId, int32 InCount) override;
	virtual void IGfEvent_EquipDriverAccessory(uint32 InDriverId, uint32 InSlotIndex) override;
	virtual void IGfEvent_EquipBladeOrb(uint32 InBladeId, uint32 InSlotIndex) override;
	virtual void IGfEvent_EquipHanaSkill(uint32 InBladeId, uint32 InSlotIndex, bool bInEx) override;
	virtual void IGfEvent_EquipDriverOutfit(uint32 InDriverId) override;
	virtual void IGfEvent_EquipBladeOutfit(uint32 InBladeId) override;
	virtual void IGfEvent_MercenariesMissionState(uint32 InMissionId, GfMercenariesMissionState InState, GfMercenariesMissionState InPrevState) override;
	virtual void IGfEvent_DriverLevel(uint32 InDriverId, uint32 InLevel, uint32 InPrevLevel) override;
	virtual void IGfEvent_DriverActivate(uint32 InDriverId, GfActivateType InPrevType, GfActivateType InType) override;
	virtual void IGfEvent_BladeActivate(uint32 InBladeId, GfActivateType InPrevType, GfActivateType InType) override;
	virtual void IGfEvent_BladeUnselect(uint32 InBladeId, bool bInEnable) override;
	virtual void IGfEvent_BladeEnable(uint32 InBladeId) override;
	virtual void IGfEvent_GameObjEnter(GfObjHandle InObjHandle) override;
	virtual void IGfEvent_GameObjLeave(GfObjHandle InObjHandle) override;
	virtual void IGfEvent_PartyChange() override;
	virtual void IGfEvent_BladeChange(GfObjHandle InObjHandle, uint32 InPrevIndex, uint32 InIndex) override;
	virtual void IGfEvent_PlayEvent(GfEventType InType, uint32 InEventId) override;
	virtual void IGfEvent_Pause(GfPauseFlags InRemovedFlags, GfPauseFlags InAddedFlags) override;
	virtual void IGfEvent_MapJump(GfEventType InType, const GfMapJumpEventParams& InParams) override;
	virtual void IGfEvent_BattleStart() override;
	virtual void IGfEvent_BattleEnd() override;
	virtual void IGfEvent_ScenarioFlagChange(uint32 InValue, uint32 InPrevValue) override;
	virtual void IGfEvent_SalvageStateChange(GfSalvageStateType InType) override;
	virtual void IGfEvent_WeatherChange(GfWeatherType InWeatherType, GfWeatherType InPrevWeatherType) override;
	virtual void IGfEvent_TimeRangeChange(GfTimeRange InTimeRange) override;
	virtual void IGfQuestEvent_OrderQuest(GfQuestHandle InQuestHandle) override;
	virtual void IGfQuestEvent_CompleteQuest(GfQuestHandle InQuestHandle, GfQuestState InState) override;
	virtual void IGfQuestEvent_CompleteChildQuest(GfQuestHandle InQuestHandle) override;

private:
	bool bLeaveGame = false;
	bool bDisableCameraPauseForTitle = false;
	mm::Vec3 FallbackControlMoverPosition = mm::Vec3::Zero;
};

MM_NAMESPACE_END()
