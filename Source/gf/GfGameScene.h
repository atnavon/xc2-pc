#pragma once

#include "gf.h"

#include "GfQuestCommon.h"
#include "GfSingleton.h"

#include "mm/InlineList.h"
#include "mm/InlineQueue.h"
#include "mm/InlineVector.h"

MM_NAMESPACE(gf)

enum GfGameSceneFlag : uint8
{
	GfGameSceneFlag_CameraActivateOneTime,
	GfGameSceneFlag_Battle,
	GfGameSceneFlag_PlayerCameraPause,
	GfGameSceneFlag_COUNT,
};

MM_ENUM_BITMAP(GfGameSceneFlag, GfGameSceneFlags);

enum GfGameScenePlayerState : uint32
{
	GfGameScenePlayerState_None,
	GfGameScenePlayerState_Landing,
	GfGameScenePlayerState_Air,
	GfGameScenePlayerState_Wall,
	GfGameScenePlayerState_Dive,
	GfGameScenePlayerState_NoControl,
};

struct GfGameSceneAutoHealInfo
{
	GfObjHandle ObjHandle;
	float Elapsed = 0.0f;
};

struct GfGameScenePlayerStateInfo
{
	GfGameScenePlayerState State = GfGameScenePlayerState_None;
	bool bSlide = false;
	bool bDamage = false;
	uint32 FieldFrameCounter = 0;
};

enum GfGameScenePlayerStopType : uint8
{
	GfGameScenePlayerStopType_TutorialSequence,
	GfGameScenePlayerStopType_TutorialMover,
	GfGameScenePlayerStopType_Event,
	GfGameScenePlayerStopType_ResetBlade,
	GfGameScenePlayerStopType_Arena,
	GfGameScenePlayerStopType_COUNT,
	GfGameScenePlayerStopType_EnableFlag = 0x80,
};

MM_ENUM_BITMAP(GfGameScenePlayerStopType, GfGameScenePlayerStopBitmap);

enum GFGameScenePlayerStopState : uint8
{
	GFGameScenePlayerStopState_None,
	GFGameScenePlayerStopState_Wait,
	GFGameScenePlayerStopState_Ok,
};

struct GFGameScenePlayerStopInfo
{
	GfGameScenePlayerStopType Type;
	GFGameScenePlayerStopState State = GFGameScenePlayerStopState_None;
};

struct GfGameSceneEnableSavePos
{
	mm::Vec3 Pos = mm::Vec3::Zero;
	bool bValid = false;
};

class GfGameScene : public GfSingleton<GfGameScene>
{
public:
	static void Update(const fw::UpdateInfo& InUpdateInfo);
	static void PostUpdate(const fw::UpdateInfo& InUpdateInfo);
	static void Clear();
	static void SetupGame();
	static void UpdateParams();
	static void Event_OpenMainMenu();
	static void Event_OpenPortal();
	static void Event_ChangeGameDifficulty();
	static void Event_Buy(uint32 InItemId, uint32 InCount, uint32 InShopId);
	static void Event_HikariCurrent(bool bInEnable);
	static void Event_ItemAdd(uint32 InItemId, int32 InCount);
	static void Event_EquipDriverAccessory(uint32 InDriverId, uint32 InSlotIndex);
	static void Event_EquipBladeOrb(uint32 InBladeId, uint32 InSlotIndex);
	static void Event_EquipHanaSkill(uint32 InBladeId, uint32 InSlotIndex, bool bInEx);
	static void Event_EquipDriverOutfit(uint32 InDriverId);
	static void Event_EquipBladeOutfit(uint32 InBladeId);
	static void Event_MercenariesMissionState(uint32 InMissionId, GfMercenariesMissionState InState, GfMercenariesMissionState InPrevState);
	static void Event_DriverLevel(uint32 InDriverId, uint32 InLevel, uint32 InPrevLevel);
	static void Event_DriverActivate(uint32 InDriverId, GfActivateType InPrevType, GfActivateType InType);
	static void Event_BladeActivate(uint32 InBladeId, GfActivateType InPrevType, GfActivateType InType);
	static void Event_BladeUnselect(uint32 InBladeId, bool bInEnable);
	static void Event_GameObjEnter(GfObjHandle InObjHandle);
	static void Event_GameObjLeave(GfObjHandle InObjHandle);
	static void Event_PartyChange();
	static void Event_PlayEvent(GfEventType InType, uint32 InEventId);
	static void Event_MapJump(GfEventType InType, const GfMapJumpEventParams& InParams);
	static void Event_BattleStart();
	static void Event_BattleEnd();
	static void Event_ScenarioFlagChange(uint32 InValue, uint32 InPrevValue);
	static void Event_WeatherChange(GfWeatherType InWeatherType, GfWeatherType InPrevWeatherType);
	static void Event_TimeRangeChange(GfTimeRange InTimeRange);
	static void QuestEvent_CompleteQuest(GfQuestHandle InQuestHandle, GfQuestState InState);
	static void OnPlayEventPlayStart(uint32 InEventId);
	static void OnPlayEventPlayEnd(uint32 InEventId);
	static void OnPlayEventSequenceStart(uint32 InEventId);
	static void OnPlayEventSequenceEnd(uint32 InEventId);
	static void OnPlayEventStartFrame(uint32 InEventId);
	static void SetGameStarting();
	static void UpdatePartyBattle();
	static void EnterBattle(bool bInEnable);
	static void SetForceStopBattle(bool bInEnable);
	static void SetForceBattleTime(float InTime);
	static bool IsBattle();
	static bool IsBattleStop();
	static bool IsPlayerWalkAndRun();
	static void UpdateForceBattle(const fw::UpdateInfo& InUpdateInfo);
	static void SetPlayerCameraPause(bool bInPause);
	static void SetCameraActivateOneTime();
	static void SetForcePlayerTalk(bool bInEnable);
	static bool IsForcePlayerTalk();
	static void SetForceBossBattleBgm(bool bInEnable);
	static bool IsForceBossBattleBgm();
	static void SetBattleEventForBgm(bool bInEnable);
	static bool IsBattleEventForBgm();
	static void SetForceEventBgm(float InDuration);
	static void UpdateForceEventBgm(const fw::UpdateInfo& InUpdateInfo);
	static bool IsForceEventBgm();
	static void UpdateMoveAchievement(const fw::UpdateInfo& InUpdateInfo);
	static void UpdateAutoFlag();
	static void UpdateHikariLv4Room();
	static void UpdateBattlePneuma();
	static bool IsEnableRoomForHikariSpAttack();
	static void UpdateStopEnemyAttack(const fw::UpdateInfo& InUpdateInfo);
	static bool IsStopEnemyAttack();
	static void UpdateCoreCrystalPopup();
	static void UpdateEnableSavePos();
	static mm::Vec3 GetEnableSavePos();
	static void SetEventPlayerStop(bool bInEnable);
	static void SetResetBladePlayerStop(bool bInEnable);
	static void SetArenaPlayerStop(bool bInEnable);
	static void SetPlayerStop(GfGameScenePlayerStopType InType, bool bInEnable);
	static bool IsPlayerStop(GfGameScenePlayerStopType InType);
	static void UpdatePlayerStop();
	static void SetDeadType(GfDeadType InType);
	static GfDeadType GetDeadType();
	static uint32 CreatePlayerPause();
	static void DestroyPlayerPause(uint32 InHandle);
	static bool IsPlayerPause();
	static bool IsPlayerPauseForBattle();
	static bool IsPlayerCameraPause();
	static void UpdateListeningPoint();
	static mm::Vec3 GetListeningPoint();
	static void UpdateQuestTaskLog();
	static GfQuestHandle GetTaskLogQuestHandle();
	static void UpdateControlFreeEvent(const fw::UpdateInfo& InUpdateInfo);
	static bool IsControlFree();
	static void UpdateParty();
	static void UpdateBladeChangeForRide();
	static void UpdateBladeChangeForBattle();
	static void UpdateBladeChangeForField(const fw::UpdateInfo& InUpdateInfo);
	static void UpdateBladeCondModel();
	static void UpdateColiPrio();
	static void AddDamage(GfObjHandle InObjHandle, const GfMsgObjNotifyDamage& InNotifyDamageMsg);
	static void SetEraseQuestEnemyForEventStart(GfQuestHandle InQuestHandle);
	static void SetEnemyDead(GfObjHandle InObjHandle);
	static void UpdateAutoHeal(const fw::UpdateInfo& InUpdateInfo);
	static void UpdateHpOverMax();
	static void UpdatePouch(const fw::UpdateInfo& InUpdateInfo);
	static void UpdateMaskMainMenu();
	static bool IsMaskMainMenu();
	static void UpdateGameStarting();
	static bool IsGameStarting();
	static void UpdatePartyObjExecUpdate();
	static void UpdateOwnerBonus();
	static const GfOwnerBonus& GetOwnerBonus();
	static void UpdateMaxHp();
	static void UpdatePlayerState();
	static const GfGameScenePlayerStateInfo& GetPlayerStateInfo(uint32 InPartyIndex);
	static void CreateSepiaFilter();
	static void DestroySepiaFilter();
	static void UpdateSepia();
	static bool IsSepiaFilter();
	static void UpdateEnemySavedHp();
	static void UpdateQuestFollow();
	static void UpdatePortalFade();
	static void UpdateShinChallengeSpeedRate();
	static void UpdateRideRequest();
	static void UpdateCollectKizunaRingWithCondition();
	static void SetRideOn(uint32 InPartyIndex);
	static bool IsRide(uint32 InPartyIndex);
	static bool IsRideObj(GfObjHandle InObjHandle);
	static bool IsRideParty(uint32 InPartyIndex);
	static bool IsEnableRideCondition(uint32 InPartyIndex);
	static bool IsDisableJumpForRide();
	static bool IsNeedFieldBladeChange(uint32 InPartyIndex);
	static void UpdateFullscreenMenuAfter(const fw::UpdateInfo& InUpdateInfo);
	static bool IsFullscreenMenuAfter();
	static bool IsOpenPreciousMenu();
	static bool IsPlayEvent();
	static void RequestFieldBladeChange();
	static bool IsEnableFieldBladeChange();
	static void SetEnableCollisionVelocity(bool bInEnable);
	static bool IsEnableCollisionVelocity();
	static void SetStopMainMenuOpenForGmk(bool bInEnable);
	static bool IsStopMainMenuOpenForGmk();
	static void SetPneumaWeaponExtraMesh(bool bInEnable, float InFadeDuration);
	static void UpdateAfterEvent(const fw::UpdateInfo& InUpdateInfo);
	static bool IsAfterEvent();
	static void UpdatePartyMover();
	static void EnterExtraControlForHanaJS(GfObjHandle InObjHandle);
	static void LeaveExtraControlForHanaJS(GfObjHandle InObjHandle);
	static void UpdateExtraControlForHanaJS();
	static void CreateDriverAppendWire(GfObjHandle InObjHandle);
	static void DestroyDriverAppendWire(GfObjHandle InObjHandle);
	static void UpdateDriverAppendWire(const fw::UpdateInfo& InUpdateInfo);
	static GfAppendWire* GetDriverAppendWire(GfObjHandle InObjHandle);
	static bool IsNeedResetBladeForBattleEnd();
	static bool IsNeedResetBladeForMenuOpen();
	static bool IsResetBladePlay();

	GfGameScene();
	virtual ~GfGameScene() override;
	void StartPlayerStop(GFGameScenePlayerStopInfo& InStopInfo);
	void EndPlayerStop(GFGameScenePlayerStopInfo& InStopInfo);
	void SetPlayerStop(GFGameScenePlayerStopInfo& InStopInfo, bool bInEnable);
	void UpdatePlayerStop(GFGameScenePlayerStopInfo& InStopInfo);

private:
	GfGameSceneFlags Flags;
	float ControlFreeElapsed = 0.0f;
	float FullscreenAfterElapsed = 0.0f;
	float AfterEventElapsed = 0.0f;
	uint32 PreciousMenuClearFrameCounter = 0;
	uint32 PlayerPauseBitmap = 0;
	uint32 OrderQuestFollowIndex = 0;
	float StopEnemyAttackRemaining = 0.0f;
	GfDeadType DeadType = GfDeadType_None;
	float ForceEventBgmRemaining = 0.0f;
	float ForceBattleRemaining = 0.0f;
	float FieldBladeChangeElapsed = 0.0f;
	bool bForceStopBattle = false;
	bool bBattlePneuma = false;
	bool bForceBossBattleBgm = false;
	bool bBattleEventForBgm = false;
	bool bMaskMainMenu = false;
	bool bStopMainMenuOpenForGmk = false;
	bool bControlFree = false;
	bool bPlayEvent = false;
	bool bPortalOpen = false;
	bool bPortalFade = false;
	bool bRexCrystalDisp = false;
	bool bHomuraCrystalDisp = false;
	bool bDisableJumpForRide = false;
	GfSoundCategoryHandle CharacterSeCategoryHandle;
	GfSoundCategoryHandle EnvCategoryHandle;
	GfSoundCategoryHandle Event10150CategoryHandle;
	uint32 Event19002WeaponItemId = 0;
	bool bForcePlayerTalk = false;
	bool bGimmickCameraPause = false;
	bool bGameStarting = true;
	bool bListeningPointOverride = false;
	bool bUpdateOwnerBonus = false;
	bool bRideRequest = false;
	bool bEnableCollisionVelocity = true;
	bool bCheckNanakooriQuest = true;
	bool bHikariSpAttackRoomClear = false;
	bool bPartyMemberBattle[GF_PARTY_ACTIVE_MAX] = {};
	uint8 PartyBattleFrameCounter[GF_PARTY_ACTIVE_MAX] = {};
	uint32 BattleDamageCount = 0;
	GfGameSceneAutoHealInfo CharacterAutoHealInfos[GF_PARTY_ACTIVE_MAX] = {};
	GfGameScenePlayerStateInfo PlayerStateInfos[GF_PARTY_ACTIVE_MAX] = {};
	GfObjHandle PartyMoverObjHandles[GF_PARTY_ACTIVE_MAX];
	mm::Vec3 ListeningPoint = mm::Vec3::Zero;
	mm::Vec3 ListeningPointOverride = mm::Vec3::Zero;
	mm::Vec3 MoveAchievementPos = mm::Vec3::Zero;
	mm::Vec3 SavePos = mm::Vec3::Zero;
	mm::InlineQueue<GfGameSceneEnableSavePos, 8> SavePosInfoQueue;
	GfQuestHandle TaskLogQuestHandle;
	GfOwnerBonus OwnerBonus;
	fw::EffectHandle SepiaEffectHandle;
	GfGameScenePlayerStopBitmap PlayerStopBitmap;
	mm::InlineQueue<GfGameScenePlayerStopType, 64> PlayerStopQueue;
	GFGameScenePlayerStopInfo EventPlayerStop;
	GFGameScenePlayerStopInfo ResetBladePlayerStop;
	GFGameScenePlayerStopInfo ArenaPlayerStop;
	mm::InlineList<GfAppendWire*, 8> DriverAppendWires;
	mm::InlineVector<GfObjHandle, 8> ExtraControlHanaJSHandles;
	mm::InlineVector<GfObjHandle, 64> EraseQuestEnemyObjHandles;
};

MM_NAMESPACE_END()
