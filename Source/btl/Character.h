#pragma once

#include "btl.h"

#include "ElementalComboManager.h"

#include "mm/InlineBitmap.h"
#include "mm/InlineQueue.h"
#include "mm/InlineString.h"

MM_NAMESPACE(btl)

static constexpr uint32 HIT_TARGET_MAX = 70;
static constexpr uint32 CUSTOM_VOICE_MAX = 3;
static constexpr uint32 ENHANCE_TIMER_COUNT = 8;

enum CharacterFlag : uint8
{
	CharacterFlag_ControlCharacter,
	CharacterFlag_ControlCharacterCached,
	CharacterFlag_ControlGroup,
	CharacterFlag_ControlGroupCached,
	CharacterFlag_NaviGoal,
	CharacterFlag_NaviFail,
	CharacterFlag_NaviEnable,
	CharacterFlag_Player,
	CharacterFlag_Battle,
	CharacterFlag_BattleOpening,
	CharacterFlag_NotEnterBattle,
	CharacterFlag_FieldReaction,
	CharacterFlag_InsideBattleLock,
	CharacterFlag_Warp,
	CharacterFlag_WarpBattle,
	CharacterFlag_WarpRotation,
	CharacterFlag_BuddyWarp,
	CharacterFlag_AttackTargetPlane,
	CharacterFlag_CheckFall,
	CharacterFlag_Jump,
	CharacterFlag_ReturnField,
	CharacterFlag_ExitBattle,
	CharacterFlag_ExitBattleForce,
	CharacterFlag_PutAwayWeapon,
	CharacterFlag_Escape,
	CharacterFlag_BackHome,
	CharacterFlag_SelfDestruct,
	CharacterFlag_FloatEnable,
	CharacterFlag_FloatLandDead,
	CharacterFlag_TurnNoAnim,
	CharacterFlag_TurnInstant,
	CharacterFlag_Flying,
	CharacterFlag_FlyEnable,
	CharacterFlag_Landing,
	CharacterFlag_ModifyMoveLanding,
	CharacterFlag_Floating,
	CharacterFlag_CollisionEnable,
	CharacterFlag_CollisionEnableDirty,
	CharacterFlag_EnableGravity,
	CharacterFlag_ArtsGravity,
	CharacterFlag_Bounce,
	CharacterFlag_ForceDeleteEffect,
	CharacterFlag_AnimationLoop,
	CharacterFlag_AnimationLoopEnd,
	CharacterFlag_AnimationLocomotionHorz,
	CharacterFlag_AnimationLocomotionVert,
	CharacterFlag_AnimationLocomotionRotation,
	CharacterFlag_LocomotionVertBlend,
	CharacterFlag_LocomotionVertMove,
	CharacterFlag_LocomotionVertMoveLatch,
	CharacterFlag_LocomotionMove,
	CharacterFlag_AutoGravity,
	CharacterFlag_WeaponMount,
	CharacterFlag_WeaponAlphaUpdate,
	CharacterFlag_WeaponMotion,
	CharacterFlag_KizunaLinkEffect,
	CharacterFlag_KizunaMax,
	CharacterFlag_DeadVanish,
	CharacterFlag_DeadAction,
	CharacterFlag_DeadMotion,
	CharacterFlag_FallOutDead,
	CharacterFlag_FallHitDead,
	CharacterFlag_ObjDestroyRequest,
	CharacterFlag_ObjDestroy,
	CharacterFlag_Stop,
	CharacterFlag_EnableRescueTarget,
	CharacterFlag_TargetChange,
	CharacterFlag_SurvivedOnce,
	CharacterFlag_AwakeningRescueOnce,
	CharacterFlag_AwakeningImmortal,
	CharacterFlag_AwakeningHeal,
	CharacterFlag_AwakeningTalk,
	CharacterFlag_Lure,
	CharacterFlag_SufferDamage,
	CharacterFlag_BladeSkinLine,
	CharacterFlag_BattleFace,
	CharacterFlag_OneShotRimBloom,
	CharacterFlag_Invincible,
	CharacterFlag_CachedInvincible,
	CharacterFlag_CachedPreciseDynamics,
	CharacterFlag_PreciseDynamics,
	CharacterFlag_ForceAlphaUpdateOnce,
	CharacterFlag_HanaBusterReboot,
	CharacterFlag_ExWeaponAlphaProc,
	CharacterFlag_EnablePickupHealPotion,
	CharacterFlag_COUNT,
};

MM_ENUM_BITMAP(CharacterFlag, CharacterFlags);

enum ActionType : uint8
{
	ActionType_None,
	ActionType_Idle,
	ActionType_PutOutWeapon,
	ActionType_PutAwayWeapon,
	ActionType_Move,
	ActionType_KizunaMax,
	ActionType_Attack,
	ActionType_Arts,
	ActionType_BladeArts,
	ActionType_BladeChange,
	ActionType_SpAttack,
	ActionType_Support,
	ActionType_BladeGuard,
	ActionType_Repelled,
	ActionType_Down,
	ActionType_Knockback,
	ActionType_Break,
	ActionType_Dead,
	ActionType_Rescue,
	ActionType_MindEye,
	ActionType_OCG,
	ActionType_HanaBusterReboot,
	ActionType_GetItem,
	ActionType_COUNT,
};

MM_ENUM_BITMAP(ActionType, ActionTypeBitmap);

enum ActionFlag : uint8
{
	ActionFlag_Changed,
	ActionFlag_Return,
	ActionFlag_PermitArts,
	ActionFlag_HealArts,
	ActionFlag_GuardArts,
	ActionFlag_ExitSendPower,
	ActionFlag_RisingRotate,
	ActionFlag_NoWeapon,
	ActionFlag_WeaponTransfer,
	ActionFlag_WeaponAnimationFade,
	ActionFlag_CancelCombo,
	ActionFlag_EnemyArtsInterrupt,
	ActionFlag_COUNT,
};

MM_ENUM_BITMAP(ActionFlag, ActionFlags);

enum AnimationType : uint8
{
	AnimationType_WeaponOutIdle,
	AnimationType_WeaponInIdle,
	AnimationType_PutOutWeapon,
	AnimationType_PutAwayWeapon,
	AnimationType_MoveForward,
	AnimationType_MoveBackward,
	AnimationType_Run,
	AnimationType_TurnLeft,
	AnimationType_TurnLeftBig,
	AnimationType_TurnRight,
	AnimationType_TurnRightBig,
	AnimationType_KizunaMax,
	AnimationType_Attack,
	AnimationType_DriverArts,
	AnimationType_SpAttack,
	AnimationType_BladeSupport,
	AnimationType_BladeGuard,
	AnimationType_SendPower,
	AnimationType_SendPowerEnd,
	AnimationType_PassWeapon,
	AnimationType_BladeArts,
	AnimationType_Cheer,
	AnimationType_WeaponChangeStart,
	AnimationType_WeaponChangeOut,
	AnimationType_WeaponChangeIn,
	AnimationType_BladeLeave,
	AnimationType_BladeAppear,
	AnimationType_HomuraHikariChange,
	AnimationType_Repel,
	AnimationType_Damage,
	AnimationType_DamageField,
	AnimationType_Knockback,
	AnimationType_DownStart,
	AnimationType_DownFall,
	AnimationType_Bounce,
	AnimationType_Down,
	AnimationType_Rise,
	AnimationType_Dead,
	AnimationType_Rescue,
	AnimationType_COUNT,
};

enum AnimationWeaponMountType : uint8
{
	AnimationWeaponMountType_None,
	AnimationWeaponMountType_In,
	AnimationWeaponMountType_Out,
};

enum AnimationResult : uint8
{
	AnimationResult_Ok,
	AnimationResult_Error,
	AnimationResult_Skip,
};

struct AnimationMoveDistanceCache
{
	btl::AnimationType Type = btl::AnimationType_COUNT;
	uint16 Param1 = 0;
	uint16 Param2 = 0;
	uint16 Length = 0;
};

enum AnimSpecialProcType : uint8
{
	AnimSpecialProcType_None,
	AnimSpecialProcType_Wire,
	AnimSpecialProcType_BallThrow,
};

enum ActionCommandType : uint8
{
	ActionCommandType_None,
	ActionCommandType_MoveDirRate,
	ActionCommandType_MoveLock,
	ActionCommandType_SufferDamage,
	ActionCommandType_AttackRepelled,
	ActionCommandType_BladeGuard,
};

enum CharacterIKState : uint8
{
	CharacterIKState_Off,
	CharacterIKState_JustOn,
	CharacterIKState_On,
	CharacterIKState_JustOff,
};

enum ArtsDisableReason : uint8
{
	ArtsDisableReason_InvalidState,
	ArtsDisableReason_PartyArtsBusy,
	ArtsDisableReason_Reaction,
	ArtsDisableReason_InvalidArt,
	ArtsDisableReason_InvalidTarget,
	ArtsDisableReason_AttackTargetMismatch,
	ArtsDisableReason_TargetDead,
	ArtsDisableReason_OutOfRange,
	ArtsDisableReason_RecastNotReady,
	ArtsDisableReason_NoPermit,
	ArtsDisableReason_Shackle,
	ArtsDisableReason_InvalidHeight,
	ArtsDisableReason_COUNT,
};

MM_ENUM_BITMAP(ArtsDisableReason, ArtsDisableReasons);

struct ActionCommand
{
	union
	{
		struct
		{
			mm::Vec2 Dir;
			float Rate;
			bool bFieldRun;

			mm::Vec3 GetDirection()
			{
				return mm::Vec3(Dir.X, 0.0f, Dir.Y);
			}
		} MoveDirRate;
		struct
		{
			mm::Vec2 Input;
			bool bFieldRun;
			bool bTurnTarget;
			bool bSatellite;
		} MoveLock;
	};
	btl::ActionCommandType Type;
	bool bExecuted;
	btl::ActionTypeBitmap ActionBitmap;

	ActionCommand()
	{
	}
};

enum AIMoveMode : uint8
{
	AIMoveMode_None,
	AIMoveMode_Goal,
	AIMoveMode_Avoid,
};

enum AIMoveType : uint8
{
	AIMoveType_Target,
	AIMoveType_Blade,
	AIMoveType_Front,
	AIMoveType_Side,
	AIMoveType_Left,
	AIMoveType_Right,
	AIMoveType_Back,
	AIMoveType_Backward,
	AIMoveType_SatelliteRight,
	AIMoveType_SatelliteLeft,
	AIMoveType_Position,
};

struct AIMoveParams
{
	btl::AIMoveType Type = btl::AIMoveType_Target;
	float Range = 0.0f;
	float Duration = 10.0f;
	GfObjHandle ObjHandle = GfObjHandle();
	mm::Vec3* Position = nullptr;
};

enum AIMoveFlag : uint8
{
	AIMoveFlag_Direction,
	AIMoveFlag_Stop,
	AIMoveFlag_StopAnimationLoopEnd,
	AIMoveFlag_Blocked,
	AIMoveFlag_Scout,
	AIMoveFlag_COUNT,
};

MM_ENUM_BITMAP(AIMoveFlag, AIMoveFlags);

struct AIMoveData
{
	btl::AIMoveMode Mode = btl::AIMoveMode_None;
	btl::AIMoveType Type = btl::AIMoveType_Target;
	btl::ActionType ActionType = btl::ActionType_None;
	int32 ActionParam = 0;
	float Elapsed = 0.0f;
	float Duration = 0.0f;
	float Range = 0.0f;
	bool bLockTarget = false;
	btl::AIMoveFlags Flags;
	GfObjHandle ObjHandle;
	mm::Vec3 Position = mm::Vec3::Zero;
	mm::Vec3 Direction = mm::Vec3::Zero;
};

struct AIMoveGoalParams
{
	GfObjHandle ObjHandle;
	mm::Vec3 Position = mm::Vec3::Zero;
	mm::Vec3 Direction = mm::Vec3::Zero;
	float Range = 0.0f;
	float Duration = 0.0f;
	btl::ActionType ActionType = btl::ActionType_None;
	int32 ActionParam = 0;
	btl::AIMoveType MoveType = btl::AIMoveType_Target;
	bool bLockTarget = false;
};

enum AttackFlag : uint8
{
	AttackFlag_AutoAttack,
	AttackFlag_ArtsDamageTiming,
	AttackFlag_CancelCombo,
	AttackFlag_EnterBattleDamage,
	AttackFlag_EnterBattleNow,
	AttackFlag_HitAnyTarget,
	AttackFlag_NotifyDead,
	AttackFlag_DeadProc,
	AttackFlag_ArtsCancelCombo,
	AttackFlag_ArtsMove,
	AttackFlag_ShootBullet,
	AttackFlag_Bullet,
	AttackFlag_HitEffect,
	AttackFlag_OldBullet,
	AttackFlag_WeaponJustDistance,
	AttackFlag_HealEffect,
	AttackFlag_DropPrecious,
	AttackFlag_COUNT,
};

MM_ENUM_BITMAP(AttackFlag, AttackFlags);

enum BanOperateFlag : uint8
{
	BanOperateFlag_NoBattle,
	BanOperateFlag_BladeChange,
	BanOperateFlag_BladeArts,
	BanOperateFlag_SpAttack,
	BanOperateFlag_COUNT,
};

MM_ENUM_BITMAP(BanOperateFlag, BanOperateFlags);

enum DirectDamageType : uint8
{
	DirectDamageType_Strike,
	DirectDamageType_ElementalCombo1,
	DirectDamageType_ElementalCombo2,
	DirectDamageType_ElementalCombo3,
	DirectDamageType_ElementalComboInterval1,
	DirectDamageType_ElementalComboInterval2,
	DirectDamageType_ElementalComboInterval3,
	DirectDamageType_Revive,
	DirectDamageType_BattleEndHeal,
	DirectDamageType_HealPotion,
	DirectDamageType_Spike,
	DirectDamageType_Hp,
	DirectDamageType_AwakeningHeal,
	DirectDamageType_DotAoe,
	DirectDamageType_Doom,
	DirectDamageType_ButtonChallengeGreat,
	DirectDamageType_ButtonChallengeExcellent,
	DirectDamageType_ButtonChallengeGood,
	DirectDamageType_ButtonChallengeAuto,
	DirectDamageType_Fall,
};

struct NotifyDirectDamageData
{
	btl::Character* SourceCharacter = nullptr;
	btl::DirectDamageType Type;
	uint32 Damage = 0;
	bool bHeal = false;
	bool bSpike = false;
	bool bIgnoreNoDamage = false;
	bool bIgnoreArmor = false;
};

struct NotifyDamageData
{
	btl::Character* SourceCharacter = nullptr;
	const btl::ArtsData* ArtsData = nullptr;
	const btl::ArtsSlotData* ArtsSlot = nullptr;
	uint32 ArtsTimingIndex = 0;
	btl::AttackHandle AttackHandle;
	btl::AttackPosition AttackPosition = btl::AttackPosition_Front;
	float HitWeightRate = 0.0f;
	float HitPositionRandomness = 0.0f;
	uint8 HitEffectType = 0;
	uint8 CriticalChainCount = 0;
	bool bNormalAttack = true;
	bool bHitEffect = true;
	bool bMainTarget = true;
	bool bHate = true;
	bool bLastDamageTiming = false;
	bool bNoClearLastDamageCharacter = false;
	bool bDebuffResist = false;
	btl::BuffType DebuffType = btl::BuffType_None;
	float DebuffDurationRate = 0.0f;
	btl::FightComboType FightComboType = btl::FightComboType_None;
	btl::ReactionResistType ReactionResistType = btl::ReactionResistType_None;
};

enum DamageResultFlag : uint8
{
	DamageResultFlag_Party,
	DamageResultFlag_Heal,
	DamageResultFlag_HealPotion,
	DamageResultFlag_Revive,
	DamageResultFlag_Miss,
	DamageResultFlag_Avoid,
	DamageResultFlag_PerfectAvoid,
	DamageResultFlag_Guard,
	DamageResultFlag_Critical,
	DamageResultFlag_WeakAttribute,
	DamageResultFlag_Enhance,
	DamageResultFlag_Reflect,
	DamageResultFlag_Absorb,
	DamageResultFlag_Spike,
	DamageResultFlag_Execution,
	DamageResultFlag_IgnoreNoDamageTime,
	DamageResultFlag_IgnoreArmor,
	DamageResultFlag_Dot,
	DamageResultFlag_NotBattle,
	DamageResultFlag_NoDamage,
	DamageResultFlag_COUNT,
};

MM_ENUM_BITMAP(DamageResultFlag, DamageResultFlags);

struct DamageResult
{
	GfAttribute Attribute = GfAttribute_None;
	uint32 Damage = 0;
	uint32 ArmorDamage = 0;
	uint32 OverkillDamage = 0;
	uint8 HitEffectType = 0;
	uint8 DirectType = 0;
	btl::DamageResultFlags Flags;
	bool bKill = false;
	bool bSurviveOnce = false;
};

struct ReactionFightComboData
{
	btl::FightComboType FightComboType = btl::FightComboType_None;
	btl::CharacterHandle AttackerHandle;
	btl::AttackHandle AttackHandle;
};

enum BladeActionType : uint8
{
	BladeActionType_None,
	BladeActionType_Arts,
	BladeActionType_Change,
};

enum EffectType : uint8
{
	EffectType_Dead,
	EffectType_KizunaLink,
	EffectType_KizunaAura,
	EffectType_BladeGuard,
	EffectType_ElementalComboDirector,
	EffectType_RisingRotate,
	EffectType_Angry,
	EffectType_ElementalAwake,
	EffectType_MindEye,
	EffectType_BladeSupportArts,
	EffectType_Taunt,
	EffectType_Stench,
	EffectType_Shackle,
	EffectType_NullifyHeal,
	EffectType_MonadoArmor,
	EffectType_COUNT,
};

enum SlowType : uint8
{
	SlowType_Rising,
	SlowType_COUNT,
};

struct SlowInfo
{
	float TimeScale = 1.0f;
	float Duration = 0.0f;
	float Elapsed = 0.0f;
};

enum DelayVoiceType : uint8
{
	DelayVoiceType_Arts,
	DelayVoiceType_COUNT,
};

struct DelayVoiceInfo
{
	float RemainingTime = -1.0f;
	uint16 Param1 = 0;
	uint16 Param2 = 0;
	btl::TalkTriggerType TriggerType;
};

struct AlphaInfo
{
	float StartAlpha = -1.0f;
	float EndAlpha = -1.0f;
	float Alpha = -1.0f;
	float Duration = 0.0f;
	float Elapsed = 0.0f;
};

enum AlphaType : uint8
{
	AlphaType_Main,
	AlphaType_Sub,
	AlphaType_MainEx,
	AlphaType_SubEx,
	AlphaType_WeaponBladeChange,
	AlphaType_WeaponBladeArts,
	AlphaType_WeaponAttack,
	AlphaType_WeaponSpAttack,
	AlphaType_WeaponAction,
	AlphaType_COUNT,
	AlphaType_ALL = AlphaType_COUNT,
};

enum AlphaSetType : uint8
{
	AlphaSetType_Main,
	AlphaSetType_Sub,
	AlphaSetType_Weapon,
	AlphaSetType_COUNT,
	AlphaSetType_ALL = UINT8_MAX,
};

enum CharacterCameraFadeDisableFlag : uint8
{
	CharacterCameraFadeDisableFlag_UniteCombo,
	CharacterCameraFadeDisableFlag_ElementalComboDirector,
	CharacterCameraFadeDisableFlag_SpecialAttackDirector,
	CharacterCameraFadeDisableFlag_COUNT,
};

MM_ENUM_BITMAP(CharacterCameraFadeDisableFlag, CharacterCameraFadeDisableFlags);

enum BladeTimerMode : uint8
{
	BladeTimerMode_None,
	BladeTimerMode_ForceHikariEnter,
	BladeTimerMode_ForceHikariStay,
	BladeTimerMode_Awakening,
};

enum CustomVoiceType : uint8
{
	CustomVoiceType_None = 0,
	CustomVoiceType_FriendDead = 1,
	CustomVoiceType_FullElementalValue = 2,
	CustomVoiceType_DropHealPotion = 3,
	CustomVoiceType_GetHateTarget = 4,
	CustomVoiceType_LostHateTarget = 5,
	CustomVoiceType_Avoid = 6,
	CustomVoiceType_EnemyAngry = 7,
	CustomVoiceType_EnemyCount = 8,
	CustomVoiceType_BladeArtsKill = 9,
	CustomVoiceType_BackAttack = 10,
	CustomVoiceType_FightCombo = 11,
	CustomVoiceType_SufferFightCombo = 12,
	CustomVoiceType_ElementalCombo = 13,
	CustomVoiceType_SufferElementalCombo = 14,
	CustomVoiceType_RescueReady = 15,
	CustomVoiceType_BladeArtsMaxReady = 16,
	CustomVoiceType_COUNT,
};

MM_ENUM_BITMAP(CustomVoiceType, CustomVoiceBitmap);

enum DropItemType : uint8
{
	DropItemType_Dead,
	DropItemType_Item,
	DropItemType_Gold,
	DropItemType_Strike,
	DropItemType_FallOut,
	DropItemType_EtherCube,
};

enum DropHealPotionType : uint8
{
	DropHealPotionType_Dead,
	DropHealPotionType_Down,
	DropHealPotionType_Rising,
	DropHealPotionType_Strike,
};

struct CheckPositionParams
{
	mm::Vec3 ValidPosition = mm::Vec3::Zero;
	mm::Vec3 StartPosition = mm::Vec3::Zero;
	mm::Vec3 EndPosition = mm::Vec3::Zero;
	mm::Vec3 Direction = mm::Vec3::Zero;
	bool bTestStart = false;
	bool bEndHeight = false;
	bool bDepthFirstSearch = false;
	bool bValidLandPosition = false;
	uint32 AngleStepCount = 0;
	uint32 DistanceStepCount = 0;
	float DistanceStart = 0.0f;
	float DistanceStep = 0.0f;
	float RangeMin = 0.0f;
	float LandDistanceMax = 0.0f;
};

class Character
{
public:
	Character();
	virtual ~Character();
	virtual void PreUpdate(const fw::UpdateInfo& InUpdateInfo);
	virtual void Update();
	virtual void PostUpdate();
	void Initialize(GfObjHandle InObjHandle, btl::CharacterHandle InHandle);
	void InitializeActionData(btl::ActionType InAction, bool bInInitial);
	void InitializeAttackData(bool bInInitial);
	void InitializeAIData(bool bInInitial);
	void InitializeArtsEffect(const btl::ArtsSlotData& InArtsSlot, const btl::ArtsData& InArtsData);
	void FinalizeArtsEffect(bool bInClearAdditionalEnhance);
	void ManagerPreUpdate(const fw::UpdateInfo& InUpdateInfo);
	void ManagerUpdate(const fw::UpdateInfo& InUpdateInfo);
	void ManagerPostUpdate(const fw::UpdateInfo& InUpdateInfo);
	void BattleEndInitialize();
	void NotifyBattleStart(bool bInFieldReaction);
	void NotifyBattleEnd();
	void NotifySufferDamage(const GfMsgObjNotifyDamage& InMsg);
	void NotifyBuddyFightCombo(btl::FightComboType InFightComboType);
	void NotifyBuddySufferFightCombo(btl::FightComboType InFightComboType);
	void NotifyBuddyWarp();
	void NotifyElementalCombo();
	void NotifySufferElementalCombo();
	void NotifyBuffStart(btl::BuffType InBuffType, btl::CharacterHandle InSourceCharacterHandle);
	void NotifyElementalAwakeStart();
	void NotifyElementalAwakeEnd();
	void NotifyBuffEnd(btl::BuffType InBuffType, btl::CharacterHandle InSourceCharacterHandle, bool bInExpired);
	void NotifyAngryStart();
	void NotifyAngryEnd();
	void NotifyEnemyAngry();
	void NotifyGetHateTarget(bool bInNew);
	void NotifyLostHateTarget();
	void NotifyHateElse();
	void NotifyChangeAttribute(GfObjHandle InObjHandle, GfAttribute InAttribute);
	void NotifyMindEyeEnd(bool bInBlow);
	void NotifyDead(const GfMsgObjNotifyDead& InMsg);
	void NotifyDirectDamage(const btl::NotifyDirectDamageData& InDirectDamageData);
	void NotifyDamage(const btl::NotifyDamageData& InDamageData, btl::DamageResult& InOutResult, const mm::Vec3* InPosition);
	void DecideDamage(btl::DamageResult& InOutResult);
	void SetNoDamageTime(float InDuration);
	bool IsNoDamage(bool bInIgnoreNoDamageTime) const;
	void SetPerfectAvoidTime(float InDuration);
	bool IsPerfectAvoid() const;
	bool IsImmortal(bool bInEnableSurviveOnce, bool* bOutSurviveOnce);
	btl::DamageResult CalcDamage(GfObjHandle InHitObjHandle, btl::AttackPosition InAttackPosition, const btl::ArtsSlotData& InArtsSlot, const btl::ArtsData& InArtsData, uint32 InTimingIndex, btl::AttackHandle InAttackHandle, uint32 InHitTargetCount, bool bInLastDamageTiming);
	void UpdateInvincible(bool bInIgnoreNoDamageTime);
	void UpdateTarget();
	void UpdateAttackTimers();
	void SetLimitHp(uint32 InLimitPct);
	void SetAIId(int32 InId);
	void SetupRescueTarget();
	void SetupPickupHealPotion();
	void SetupPosDir();
	bool SetWarp(const mm::Vec3& InPosition, bool bInCameraDir, float InDistance);
	void SetWarpDirect(const mm::Vec3& InPosition);
	void SetWarpPosition(const mm::Vec3& InPosition, bool bInBattleWarp);
	void SetWarpPositionBuddy();
	void SetWarpDirection(const mm::Vec3& InDirection);
	void SetWarpDirectionBuddy();
	void SetWarpDirectionFaceBuddy();
	void ResetWarp(bool bInSyncDirection);
	bool CheckWarp(btl::ActionType InAction, mm::Vec3& OutPosition, bool& bOutCameraDir);
	void ModifyDirection();
	void ReflectAnimationSpeed(bool bInReset);
	void CheckWeaponDistance(GfObjHandle InTargetObjHandle);
	bool CheckBattleOpening();
	bool CheckAttackTiming(uint32 InStartIndex = 0, uint32 InEndIndex = NO_INDEX);
	btl::AttackPosition CheckAttackPosition(GfObjHandle InTargetObjHandle, bool bInAllowArtsEffect, bool* bOutNoTarget);
	void CheckHitTarget(mm::InlineVector<GfObjHandle, btl::HIT_TARGET_MAX>& OutHitTargetObjHandles, const btl::ArtsData& InArtsData, GfObjHandle InTargetObjHandle, btl::AttackHandle InAttackHandle, const mm::Vec3* InPosition, const mm::Vec3* InDirection, bool bInBulletMulti);
	bool IsInAttackRange(uint32 InSlotIndex, float* OutRange);
	bool IsOverlapVert(btl::Character* InCharacter) const;
	void LandingProc(bool bInAllowBounce, bool bInAlwaysBounce);
	void StrikeDamageProc();
	float GetPositionLandHeight(const mm::Vec3& InPosition, float InRange, float InFallbackRange = -1.0f, bool bInValid = false);
	float GetLandHeight();
	float GetFallStartHeight();
	bool CheckValidPosition(btl::CheckPositionParams& InParams);
	float GetArtsAttackDistance(const btl::ArtsData& InArtsData) const;
	uint32 IsActBladeArts(uint32 InSlotIndex, bool bInChainAttack);
	btl::ArtsDisableReasons IsEnableArts(uint32 InSlotIndex, bool bInIgnorePermit, GfObjHandle InTargetObjHandle);
	bool IsEnableArtsHeight(bool bInCheckBuddy);
	bool IsEnableRecastSpAttack();
	bool CheckInvalidBladeArts();
	bool StartArts(uint32 InSlotIndex, bool bInRangeMove, bool bInAI);
	bool StartBladeArts(uint32 InSlotIndex, bool bInChainAttack, bool bInChainAttackBladeChange);
	bool StartBladeSupport(uint32 InSlotIndex);
	void StartBladeTimer(btl::BladeTimerMode InMode);
	void EndBladeTimer(btl::BladeTimerMode InMode);
	void SetBladeSupportCondition(btl::BuffType InBuffType);
	bool GetBladeMovePos(mm::Vec3& OutPosition, btl::Character* InDriverCharacter, const mm::Vec3* InDriverToTargetDirection, bool bInSideMemory);
	void SetBladeArtsRecastByLevel(uint32 InLevel, bool bInReset);
	void HealDirect(uint32 InHp, btl::DirectDamageType InType, btl::Character* InSourceCharacter);
	void HealHpRate(float InRate, btl::DirectDamageType InType, btl::Character* InSourceCharacter);
	void HealFriendHpRate(float InRate, btl::DirectDamageType InType, btl::Character* InSourceCharacter);
	void HealByRate(uint32 InMaxHp, float InRate, btl::DirectDamageType InType, btl::Character* InSourceCharacter);
	void HealFriendByRate(uint32 InMaxHp, float InRate, btl::DirectDamageType InType, btl::Character* InSourceCharacter);
	void ReviveHeal(btl::Character* InSourceCharacter);
	bool CheckBladeChangeHealMode();
	void ResetForce();
	void TurnAnimProc();
	bool ExternalForceProc();
	bool ModifyMoveData();
	void ModifyMoveData_Fly();
	void ModifyMoveData_AttackTarget();
	void ModifyMoveData_CheckFall();
	void ModifyMoveData_Float();
	void ModifyMoveData_NotOnLandHorz();
	void WeaponMountProc();
	void ActionUpdate();
	void FullBurstProc();
	void StartFullBurst(uint32 InIndex);
	void DeadProc();
	void KizunaMaxProc();
	void AddKizunaStage(int32 InAddStage);
	void SelectChainAttackSlotProc();
	void UpdateCameraFade();
	void ResetAllEffect();
	void UpdateSpecialEnhance();
	void SendPowerProc();
	void ExitSendPowerProc(float InSpeed);
	void EnhanceTimerUpdate();
	void ResetDelayAttack();
	void AttackUpdate();
	void AttackProc(const btl::ArtsSlotData& InArtsSlot, const btl::ArtsData& InArtsData, uint32 InTimingIndex, GfObjHandle InTargetObjHandle, btl::AttackHandle InAttackHandle, const mm::Vec3* InPosition, const mm::Vec3* InDirection, bool bInLastAttack);
	void AttackTimingProc(const btl::ArtsSlotData& InArtsSlot, const btl::ArtsData& InArtsData, uint32 InTimingIndex, float InFrame);
	void AttackTimingEffectProc(const btl::ArtsData& InArtsData, uint32 InTimingIndex, float InFrame);
	void SummonProc(const btl::ArtsData& InArtsData);
	void JoinProc(float InRadius, bool bInCallEnemy);
	void ScoutProc();
	void ShootBullet(const btl::ArtsSlotData& InArtsSlot, const btl::ArtsData& InArtsData, uint32 InTimingIndex, btl::ArtsBulletEffectPointType InEffectPointType, uint32 InEffectPointIndex);
	void SetAttackBullet(bool bInEnable, bool bInChangedBlade);
	void SetAttackHitEffect(bool bInEnable);
	void SetCameraFadeDisable(btl::CharacterCameraFadeDisableFlag InFlag, bool bInEnable);
	void ElementalComboDirectorProc(const btl::ArtsData& InArtsData, uint8 InStep);
	void ElementalComboDirectorFinalize();
	void DeleteElementalComboDirectorSlow();
	fw::EffectHandle CreateElementalComboEffect(uint32 InElementalComboId);
	void CreateElementalEffect(btl::ElementalEffectType InElementalEffectType);
	void DispElementalEffectUI(btl::ElementalEffectType InElementalEffectType);
	bool CheckPermitArts(btl::AttackHandle InAttackHandle);
	bool CheckPowerCharge(btl::AttackHandle InAttackHandle);
	bool CheckAngryArts(btl::AttackHandle InAttackHandle);
	void CheckFutureView(btl::AttackHandle InAttackHandle, const btl::ArtsSlotData& InArtsSlot, const btl::ArtsData& InArtsData);
	void SuccessCancelCombo(btl::BladeArtsRecastType InBladeArtsRecastType, bool bInFromAutoAttack);
	void AddPartyGauge(float InValue);
	void FluctuatePartyGauge(btl::PartyGaugeFluctuateType InFluctuateType);
	void AddKizuna(float InValue);
	void AddTrust(int32 InAmount, uint32 InEnemyLevel);
	void FluctuateKizuna(btl::KizunaFluctuateType InFluctuateType, float InRate);
	void FluctuateTrust(btl::TrustFluctuateType InFluctuateType, uint32 InEnemyLevel = NO_INDEX);
	void FluctuateIdea(btl::IdeaFluctuateType InFluctuateType, uint32 InEnemyFamily, uint32 InEnemyLevel = NO_INDEX);
	void FluctuateHate(btl::HateFluctuateType InType, btl::Character* InSourceCharacter, float InValueFloat, int32 InValueInt);
	void GetAwakeningParams(bool& bOutEnable, bool& bOutActive, float& bOutTimeRatio);
	void AimIKProc();
	void AIUpdate();
	void SetAIMoveGoal(const btl::AIMoveGoalParams& InParams);
	void SetDeadVanish();
	void SetScout(bool bInEnable);
	void SetAIUseNavi(bool bInEnable);
	void ResetAIMove();
	void StopAI(float InTime);
	bool StopAIMove(bool bInAnimationLoopEnd);
	bool IsAIMove() const;
	bool IsProcAI(bool bInIgnoreShackle);
	bool IsManualInputCharacter();
	bool AI_Exit(btl::ActionType InAction);
	bool AI_Warp(btl::ActionType InAction);
	bool AI_PickupHealPot(btl::ActionType InAction);
	bool AI_Move(btl::ActionType InAction, bool bInUpdate, const btl::AIMoveParams* InParams);
	bool AI_KizunaMax(btl::ActionType InAction);
	bool AI_Support(btl::ActionType InAction);
	bool AI_Attack(btl::ActionType InAction, bool bInUpdate);
	bool AI_Arts(btl::ActionType InAction, uint32 InSlotIndex);
	bool AI_BladeArts(btl::ActionType InAction, bool bInTest, bool bInUpdate);
	bool AI_BladeChange(btl::ActionType InAction, uint32 InSlotIndex = NO_INDEX);
	bool AI_Rescue(btl::ActionType InAction, btl::CharacterHandle InCharacterHandle);
	bool AI_Order();
	bool AI_ChainAttack();
	bool AI_MindEye(btl::ActionType InAction);
	bool AI_OCG(btl::ActionType InAction);
	bool AI_HanaBusterReboot(btl::ActionType InAction);
	bool IsEnableTurnAI();
	bool IsInputButtonDirect(GfPcInput InInput);
	bool IsInputButton(GfPcInput InInput);
	bool IsInputStick(mm::Vec3* OutDir, bool bInWorldSpace);
	void CancelButtonChallenge();
	void ResetRequestPermit();
	void SetActive(bool bInActive);
	void SetWeaponType(uint32 InId);
	void SetAttackTarget(GfObjHandle InObjHandle);
	void SetForceAttackTargetCharacterHandle(btl::CharacterHandle InCharacterHandle);
	void AddRecast(float InValue, bool bInRate, bool bInBladeArts);
	void AddSlotRecast(int32 InSlotIndex, float InValue, bool bInRate, bool bInBladeArts);
	void AddBladeArtsRecast(btl::BladeArtsRecastType InRecastType, float InAddValue);
	void RecoverNextBladeArtsRecast();
	bool PlaySystemSe(btl::SeType InSeType, uint32 InIndex, bool bInNoSlow, bool bInStoppable);
	bool PlaySe(btl::SeType InSeType, uint32 InIndex, const mm::Vec3* InPosition, bool bInNoSlow);
	void StopSe(btl::SeType InSeType, uint32 InIndex);
	void PlayArtsSe(uint32 InIndex);
	void PlayArtsSe(const btl::ArtsData& InArtsData);
	void PlayHitSe(uint32 InEffectType, bool bInArt, const mm::Vec3* InPosition);
	void PlayHitAttributeSe(GfAttribute InAttribute, const mm::Vec3* InPosition);
	void PlayHitBulletSe(GfAttribute InAttribute, const mm::Vec3* InPosition);
	void SetupCustomVoiceData();
	void ResetCustomVoiceData();
	bool PlayCustomVoice(btl::CustomVoiceType InType);
	bool CanPlayCustomVoice(btl::CustomVoiceType InType);
	void UpdateCustomVoiceEndFlag();
	uint8 GetCustomVoiceParam(btl::CustomVoiceType InType);
	void ResetChangeActionStopSeData();
	void DispReactionUI(btl::ReactionType InReactionType, btl::ReactionResistType InResistType, const mm::Vec3* InPosition);
	void RegisterAlphaAnimation(btl::AlphaType InType, float InAlpha, float InDuration, bool bInGroup);
	void ResetAlphaAnimation();
	void AlphaAnimation(btl::AlphaType InType);
	btl::AlphaSetType GetAlphaSetType(btl::AlphaType InType);
	float GetAlphaSetRate(btl::AlphaSetType InSetType);
	void ResetAlphaRate(btl::AlphaSetType InSetType = btl::AlphaSetType_ALL);
	void DelayResetWeaponAlpha(float InDelay);
	void SetAttributeRimBloom(GfAttribute InAttribute);
	void ClearAttributeRimBloom();
	void SetKizunaMaxRimBloom(bool bInEnable);
	void SetOneShotRimBloom(GfAttribute InAttribute);
	void InitializeHanaBusterAlpha(bool bInInstant);
	void DropItem(btl::DropItemType InType, btl::BattleChallengeScoreType InScoreType = btl::BattleChallengeScoreType_None);
	void DropHealPotion(btl::DropHealPotionType InType);
	void DropHealPotion(float InRatio, uint32 InCountMin, uint32 InCountMax, uint32 InLevelMin, uint32 InLevelMax, uint32 InFallbackCount = 0);
	GfObjHandle GetNearHealPotionPosition(mm::Vec3& OutPosition, float InDistance) const;
	void SetFightCombo(btl::FightComboType InFightComboType, btl::CharacterHandle InAttackerHandle, bool bInSetReaction, btl::ReactionResistType InResistType, const mm::Vec3* InPosition, btl::AttackHandle InAttackHandle);
	btl::FightComboType CheckFightCombo(GfObjHandle InTargetObjHandle, const btl::ArtsData& InArtsData, uint32 InTimingIndex, btl::ReactionResistType& OutResistType);
	bool CheckFightCombo(GfObjHandle InTargetObjHandle, btl::FightComboType InFightComboType, bool bInForce, btl::ReactionResistType& OutResistType);
	bool SetReaction(btl::ReactionType InReactionType, uint32 InLevel, btl::Character* InSourceCharacter, bool bInCanPrevent, btl::ReactionResistType* OutResistType, const btl::ReactionFightComboData* InReactionData, bool bInDispUI);
	bool IsPriorityReaction(btl::ReactionType InReactionType, btl::ReactionType InPrevReactionType);
	bool IsEnableCancelReaction();
	void SetSuperArmorTime(float InTime);
	bool IsSuperArmor(uint32 InLevel) const;
	btl::ReactionResistType CheckResistReaction(btl::ReactionType InReactionType, btl::Character* InSourceCharacter, bool bInCanPrevent);
	btl::ReactionType GetReactionType() const;
	bool GetReactionBlowParam(btl::ReactionType InReactionType, uint32 InLevel, float& OutStrengthHorz, float& OutStrengthVert);
	void SetBlow(const mm::Vec3& InDirection, float InStrengthHorz, float InStrengthVert, float InBounceForce = -1.0f);
	void CalcDownAnimationStepFrame(float InTarget = 1000000.0f);
	void CreateDeadEffect();
	bool SetFallOutDead();
	void SetEscape();
	void StartBackHome();
	void SetExitBattle(bool bInExit, bool bInForce);
	void LeverReduceProc(btl::ActionType InAction);
	bool CheckForceExit(btl::ActionType InAction);
	bool CheckRequestPermit();
	void FinishRisingRotate();
	void TurnToObject(GfObjHandle InObjHandle, bool bInInstant = false, bool bInWithAnimation = true);
	void TurnToTarget(bool bInInstant = false, bool bInWithAnimation = true);
	void TurnToAttackTarget(bool bInInstant = false, bool bInWithAnimation = true);
	void TurnToDirection(const mm::Vec3& InDirection, bool bInInstant = false, bool bInWithAnimation = true);
	void StopTurn();
	bool IsEnableSpeakVoice(bool bInAllowDead) const;
	void StartAngryArts(const btl::ArtsData& InArtsData);
	void SpeakArtsVoice(const btl::ArtsData& InArtsData);
	void ApplyArtsGravity(const btl::ArtsData& InArtsData);
	void ApplyArtsNoWeapon(const btl::ArtsData& InArtsData);
	void ApplyArtsIK(const btl::ArtsData& InArtsData);
	void ApplyArtsMove(const btl::ArtsData& InArtsData);
	bool NotifyTalkTrigger(btl::TalkTriggerType InType, int32 InParam1 = 0, int32 InParam2 = 0);
	void InitializeMoveDirRateCommand(btl::ActionCommand& InCommand, const mm::Vec3& InDir, float InRate, bool bInFieldRun);
	void InitializeMoveLockCommand(btl::ActionCommand& InCommand, float InInputX, float InInputY, bool bInFieldRun, bool bInTurnTarget, bool bInSatellite);
	void InitializeSufferDamageCommand(btl::ActionCommand& InCommand);
	void InitializeAttackRepelledCommand(btl::ActionCommand& InCommand);
	void InitializeBladeGuardCommand(btl::ActionCommand& InCommand);
	void ResetActionCommand(btl::ActionCommand& InCommand);
	void RemoveActionCommandsOfType(btl::ActionCommandType InType);
	void ClearActionCommands();
	btl::ActionCommand* GetFreeActionCommand();
	btl::ActionCommand* GetUniqueActionCommand(btl::ActionCommandType InType);
	bool HasActionCommand(btl::ActionCommandType InType);
	void SetAction(btl::ActionType InAction, bool bInRestart = false, int32 InParamInt = 0, float InParamFloat = 0.0f);
	void ClearActionChanged();
	btl::ActionType GetAction() const;
	uint32 GetActionState() const;
	bool IsActionChanged() const;
	bool ProgressActionState(btl::ActionType InAction, uint32 InState, bool bInTest);
	int32 GetAnimationParam1() const;
	int32 GetAnimationParam2() const;
	float GetAnimationSpeed(bool bInTimeScale) const;
	btl::AnimationType GetAnimation() const;
	btl::AnimationResult SetAnimation(btl::AnimationType InAnimation, bool bInSkipSame = true, uint32 InParam1 = 0, uint32 InParam2 = 0, bool bInDirectFallback = true);
	btl::AnimationResult SetAnimationDirect(btl::AnimationType InAnimation, uint32 InParam1 = 0, uint32 InParam2 = 0);
	void SetAnimationCallback(btl::AnimationType InAnimation, uint32 InParam1, uint32 InParam2, const char* InName);
	const char* GetAnimationCommand(btl::AnimationType InAnimation, uint32 InParam1, uint32 InParam2);
	const char* GetAnimationState(btl::AnimationType InAnimation, uint32 InParam1, uint32 InParam2);
	bool IsWireAnimSpecialProc(btl::AnimationType InAnimation, uint32 InParam1, uint32 InParam2) const;
	bool IsBallThrowAnimSpecialProc(btl::AnimationType InAnimation, uint32 InParam1, uint32 InParam2) const;
	void RegisterAnimSpecialProc(btl::AnimationType InAnimation, uint32 InParam1, uint32 InParam2);
	void DeleteAnimSpecialProc();
	void AnimSpecialProc();
	uint32 GetAnimSpecialProcFrames() const;
	void SetBattleFace(bool bInEnable, float InFadeDuration);
	void DispBladeSkinLine(bool bInEnable, float InFadeDuration);
	void SetKillerCharacter(btl::CharacterHandle InCharacterHandle, const btl::ArtsData* InArtsData, GfAttribute InAttribute);
	void SetBanOperateFlag(btl::BanOperateFlag InFlag, bool bInEnable);
	void SetCollisionPriority(uint32 InPriority);
	void ResetCollisionPriority();
	void SetUpperCollisionPriority(uint32 InPriority);
	void SetCharacterCollisionEnable(bool bInEnable);
	void ApplyCharacterCollisionEnable();
	float GetAnimationMoveLength(float InStart, float InEnd, bool bInExact);
	void CalcLocomotionMoveRate(float InMaxRate);
	float GetKizunaMoveSpeedRate();
	float GetGuardRate();
	float GetGuardDamageRate(GfAttribute InAttribute);
	float GetDamageEnhanceRate(btl::Character* InHitCharacter, const btl::ArtsSlotData& InArtsSlot, const btl::ArtsData& InArtsData, GfAttribute InAttribute, btl::AttackPosition InAttackPosition, bool& bOutAttackUI);
	float GetDefenseEnhanceRate(GfAttribute InAttribute, bool bInPhysical);
	float GetHealerEnhanceRate(bool bInArt);
	float GetHealTargetEnhanceRate(bool bInPotion);
	float GetHitEnhanceRate();
	float GetAvoidEnhanceRate();
	float GetHateEnhanceRate(const btl::ArtsData* InArtsData);
	float GetCriticalProbabilityEnhanceRate();
	float GetCriticalRate(const btl::ArtsData& InArtsData, uint32 InKizunaStage = NO_INDEX);
	float GetCriticalDamageRate(bool bInHeal);
	bool GetObjectNearPosition(GfObjHandle InObjHandle, mm::Vec3* OutNearPosition, mm::Vec3* OutObjectPosition, mm::Vec3* OutDirection) const;
	bool GetTargetDirection(mm::Vec3& OutDirection, bool bInXZ, bool bInNavi, GfObjHandle InTargetObjHandle = GfObjHandle());
	bool GetTargetPosDirection(mm::Vec3& OutDirection, const mm::Vec3& InTargetPosition, bool bInXZ, bool bInNavi);
	void SetNaviGoal(const mm::Vec3& InPosition);
	void ClearNaviGoal();
	void CreateReflectEffect(const btl::Character* InSourceCharacter);
	void CreateBuffEffect(btl::BuffType InBuffType, bool bInReset);
	btl::EffectType GetBuffEffectType(btl::BuffType InBuffType) const;
	void CreateAngryEffect();
	void CreateElementalAwakeEffect();
	void CreateMindEyeEffect();
	void DeleteEffect(btl::EffectType InType, uint8 InFadeOutFrame = UINT8_MAX);
	void UpdateEffectPositionScale(btl::EffectType InType, const char* InNodeName, float InScale, const mm::Vec3* InTranslation, const mm::Vec3* InRotation);
	void UpdateEffect();
	void ForceDeleteEffect();
	void UpdateTargetLockArrow();
	void UpdateKizunaLinkEffect();
	void DeleteKizunaLinkEffect(bool bInSe);
	void UpdateKizunaAuraEffect();
	void UpdateBladeGuardEffect(const mm::Vec3* InHitPosition);
	void UpdateRisingEffect();
	void UpdateBuffEffect();
	void UpdateBuffEffect(btl::EffectType InType);
	void UpdateDeadEffect();
	void UpdateAngryEffect();
	void UpdateElementalAwakeEffect();
	void UpdateMindEyeEffect();
	void RegisterDelayVoice(btl::DelayVoiceType InType, float InFrame, btl::TalkTriggerType InTriggerType, uint32 InParam1, uint32 InParam2);
	void ResetDelayVoice();
	void DelayVoiceProc();
	void RegisterSlow(btl::SlowType InType, float InTimeScale, float InDuration);
	void DeleteSlow(btl::SlowType InType);
	void SlowProc();
	void StopStart(float InDuration, bool bInSpecialAttackBuddy);
	void StopEnd();
	void ResetHate();
	void UpdateHateRingData();
	void ResetHateRingData();
	void ActionIdle();
	void ActionCommandIdle(btl::ActionCommand& InCommand);
	void ActionPutOutWeapon();
	void ActionPutAwayWeapon();
	void ActionMove();
	void ActionCommandMove(btl::ActionCommand& InCommand);
	void ActionCommandEndMove();
	void ActionKizunaMax();
	void ActionAttack();
	void ActionCommandAttack(btl::ActionCommand& InCommand);
	void ActionArts();
	void ActionCommandArts(btl::ActionCommand& InCommand);
	void ActionBladeArts();
	void ActionBladeChange();
	void ActionSpAttack();
	void ActionSupport();
	void ActionBladeGuard();
	void ActionRepelled();
	void ActionCommandBladeArts(btl::ActionCommand& InCommand);
	void ActionCommandEndBladeArts();
	void ActionDown();
	void ActionKnockback();
	void ActionBreak();
	void ActionDead();
	void ActionRescue();
	void ActionMindEye();
	void ActionOCG();
	void ActionHanaBusterReboot();
	void AsmCallback(const GfMsgObjNotifyAsmCallback& InMsg);
	btl::CharacterParameter* GetParameter() const;
	btl::Character* GetBuddyCharacter() const;
	btl::Character* GetBuddyCharacterNoDummy() const;
	btl::Character* GetTargetCharacter() const;
	btl::Character* GetForwardCharacter();
	btl::Character* GetForwardCharacterNoDummy();
	btl::Character* GetBackwardCharacter();
	btl::Character* GetBackAttackerCharacter() const;
	btl::CharacterHandle GetHandle() const;
	GfObjHandle GetObjHandle() const;
	GfObjHandle GetBuddyObjHandle() const;
	GfObjHandle GetBuddyObjHandleNoDummy() const;
	GfObjHandle GetTargetObjHandle() const;
	GfObjHandle GetBuddyTargetObjHandle() const;
	GfObjHandle GetAttackTargetObjHandle() const;
	GfObjHandle GetRescueTargetObjHandle() const;
	int32 GetAIId() const;
	GfObj* GetObj() const;
	uint32 GetObjId() const;
	uint32 GetBuddyObjId() const;
	GfComAsm* GetAsmComponent() const;
	GfComEffectCaster* GetEffectCasterComponent() const;
	const GfEnvSensor& GetEnvironmentSensor() const;
	uint32 GetGroupIndex() const;
	btl::GroupData* GetGroup() const;
	btl::GroupBladeData* GetGroupBlade(uint32 InIndex = NO_INDEX) const;
	uint32 GetLevel() const;
	GfDriverType GetDriverType() const;
	btl::BladeActionType GetBladeActionType() const;
	GfAttribute GetArtsAttribute(const btl::ArtsData& InArtsData, btl::AttackHandle InAttackHandle) const;
	btl::ArtsPaletteData& GetArtsPalette(uint32 InBladeSlot = NO_INDEX);
	btl::ArtsSlotData& GetArtsSlot(uint32 InSlotIndex, bool bInNormalAttack = false, uint32 InBladeSlot = NO_INDEX);
	btl::ArtsSlotData& GetSupportSlot(uint32 InSlotIndex, uint32 InBladeSlot = NO_INDEX);
	const btl::ArtsData& GetArtsSlotData(uint32 InSlotIndex, bool bInNormalAttack = false, uint32 InBladeSlot = NO_INDEX);
	uint32 GetArtsSlotIndex(uint32 InArtsId);
	btl::ArtsSlotData& GetAttackArtsSlot();
	const btl::ArtsData& GetAttackArtsData();
	GfAppendHandles* GetWeaponAppendHandles() const;
	GfObjHandle GetWeaponObjHandle(uint8 InHand) const;
	uint32 GetWeaponType(bool bInAsm) const;
	float GetWeaponAttack(bool bInJustDistance, bool bInBaseAttack, uint32 InFutureViewSeed = 0);
	btl::SeType GetSeType(uint32 InPack, GfAttribute InAttribute);
	uint32 GetTrustRank(uint32 InBladeSlot = NO_INDEX) const;
	int32 GetStamp() const;
	uint32 GetKizunaStage(float* OutAlpha = nullptr) const;
	uint32 GetKizunaId() const;
	bool IsKizunaMax() const;
	bool IsKizunaLink() const;
	bool IsDummyGroup() const;
	float GetDeltaTime(bool bInScale, bool bInStop) const;
	float GetDeltaFrame(bool bInScale) const;
	float GetDeltaRealFrame() const;
	const char* GetAnimationState() const;
	const char* GetAnimationAppendix(const char* InName) const;
	float GetAnimationTime() const;
	float GetAnimationFrame() const;
	float GetAnimationLengthSec() const;
	float GetAnimationLengthFrame() const;
	const mm::Vec3& GetPosition() const;
	const mm::Vec3& GetDirection() const;
	const mm::Vec3& GetTurnDirection() const;
	const mm::Vec3& GetWarpPosition() const;
	const mm::Quat& GetWarpRotation() const;
	const mm::Vec3& GetLinearVelocity() const;
	const mm::Vec3& GetExternalForce() const;
	mm::Vec3 GetLinearVelocityPerSec() const;
	float GetAngularVelocity() const;
	float GetAngularVelocityPerSec() const;
	const mm::Quat& GetLocomotionRotation() const;
	const char* GetCenterBoneName() const;
	const char* GetVoiceStr() const;
	mm::Vec3 GetCenterPosition() const;
	mm::Vec3 GetNodePosition(const char* InName) const;
	mm::Vec3 GetCenterNodePosition() const;
	btl::FightComboType GetFightComboType() const;
	float GetEffectScale() const;
	float GetFlyHeight() const;
	bool IsActive() const;
	bool IsBuff(btl::BuffType InBuffType) const;
	bool IsBuffInfinite(btl::BuffType InBuffType) const;
	bool SetBuff(btl::BuffType InBuffType, btl::CharacterHandle InSourceCharacterHandle, const mm::Vec3* InHitPosition, float InEffect, float InDuration);
	void ClearBuff(btl::BuffType InBuffType, bool bInExpired = false, bool bInNotify = true);
	float GetBuffEffect(btl::BuffType InBuffType) const;
	bool IsEnableGuard(btl::AttackPosition InAttackPosition) const;
	bool IsEnableBladeGuard() const;
	bool IsValidDeadEnhance(btl::EnhanceType InType) const;
	bool CheckEnhance(btl::EnhanceType InType, bool* bOutAttackUI = nullptr, bool bInShowUI = true) const;
	float GetEnhanceRate(btl::EnhanceType InType, bool* bOutAttackUI = nullptr, bool bInShowUI = true) const;
	uint32 GetEnhanceValue(btl::EnhanceType InType, bool* bOutAttackUI = nullptr, bool bInShowUI = true) const;
	bool GetEnhanceData(float& OutRate, uint32& OutValue, btl::EnhanceType InType, bool* bOutAttackUI = nullptr, bool bInShowUI = true) const;
	bool SatisfyEnhanceCondition(btl::EnhanceEffect& OutEnhanceEffect, btl::EnhanceType InType, int32 InParamInt = 0, float InParamFloat = 0.0f, btl::Character* InParamCharacter = nullptr, bool bInShowUI = true);
	float SatisfyEnhanceCondition(btl::EnhanceType InType, int32 InParamInt = 0, float InParamFloat = 0.0f, btl::Character* InParamCharacter = nullptr, bool bInShowUI = true);
	bool CheckRandSatisfyEnhanceCondition(btl::EnhanceEffect& OutEnhanceEffect, btl::EnhanceType InType, int32 InParamInt = 0, float InParamFloat = 0.0f, btl::Character* InParamCharacter = nullptr);
	bool CheckRandSatisfyEnhanceCondition(btl::EnhanceType InType, int32 InParamInt = 0, float InParamFloat = 0.0f, btl::Character* InParamCharacter = nullptr);
	bool CheckRandFriendSatisfyEnhanceCondition(btl::EnhanceType InType);
	float GetFriendEnhanceRate(btl::EnhanceType InType, bool bInFirstOnly = false, bool bInInvert = false);
	float GetFoeEnhanceRate(btl::EnhanceType InType, bool bInFirstOnly = false);
	void DispEnhanceName(const btl::EnhanceEffect& InEffect) const;
	void DispEnhanceNameDirect(uint32 InTextId, bool bInBuff) const;
	void AchieveCondition(btl::AchievementType InType, uint32 InParam = 0) const;
	btl::CharacterIKState GetIKData(float& OutPitch, float& OutYaw);
	btl::AttackHandle GetAttackHandle() const;
	uint32 GetAttackArtsSlotIndex() const;
	uint32 GetChainAttackSlotSelect() const;
	btl::ElementalComboManager& GetElementalCombo();
	bool IsInvalidDead(bool bInNoBattleCheck) const;
	bool IsDead(bool bInIgnoreHpLimit = false, bool bInIgnoreChainAttack = false) const;
	bool IsFallHitDead() const;
	bool IsSlide(bool bInBladeChangeNoSlide);
	bool IsWeaponJustDistance() const;
	bool IsAwakening() const;
	bool IsAwakeningParty() const;
	bool IsAlwaysHikari() const;
	bool IsOnSlide() const;
	bool IsAnimationState(const char* InName) const;
	bool IsAnimationEnd() const;
	bool IsAnimationLoop() const;
	bool IsAnimationLoopEnd() const;
	bool IsAnimationLoopCountEnd(const btl::ArtsData& InArtsData) const;
	bool IsControlCharacter();
	bool IsControlCharacterGroup();
	bool IsLocomotionRotation() const;
	bool IsForward() const;
	bool IsBackward() const;
	bool IsDriver() const;
	bool IsBlade() const;
	bool IsBoss() const;
	bool IsNamed() const;
	bool IsBossOrNamed() const;
	bool IsPlayer() const;
	bool IsBattle() const;
	bool IsAutoHeal() const;
	bool IsScout() const;
	bool IsAngry() const;
	bool IsTurn() const;
	bool IsSendPower() const;
	bool IsFullBurst() const;
	bool IsMove() const;
	bool IsMoveFree() const;
	bool IsFlyEnable() const;
	bool IsFlying() const;
	bool IsFloating() const;
	bool IsFieldReaction() const;
	bool IsTargetChange() const;
	bool IsAction(btl::ActionType InActionType, bool bInCheckMove = false) const;
	bool IsMoveAction(btl::ActionType InActionType) const;
	bool IsAttackAction(btl::ActionType InActionType, bool bInForceBlade) const;
	bool IsModifyMoveLanding() const;
	bool IsRescue() const;
	bool IsEnableRescueTarget() const;
	bool IsEnableGravity() const;
	bool IsElementalAwake() const;
	bool IsLanding() const;
	bool IsExitBattle() const;
	bool IsExitBattleForce() const;
	bool IsReturnField() const;
	bool IsBanOperate() const;
	bool IsBladeArtsEnd() const;
	bool IsStop() const;
	bool IsShackle() const;
	bool IsWeaponMount() const;
	bool IsDeadVanish() const;
	bool IsWarp() const;
	bool IsWarpRotation() const;
	bool IsWarpBattle() const;
	bool IsAutoAttack() const;
	bool IsCancelComboEnable() const;
	bool IsCancelComboTime() const;
	bool IsHitAnyTarget() const;
	bool IsEnterBattleDamage() const;
	bool IsEnterBattleNow() const;
	bool IsInsideBattleLock() const;
	bool IsSufferDamage() const;
	bool IsBackHome() const;
	bool IsEnableBackHome() const;
	bool IsEnableBattleFace() const;
	bool IsHanaBusterReboot() const;

private:
	bool bActive = false;
	bool bBattleStart = false;
	bool bBattleStartOneTimeCheck = false;
	btl::CharacterFlags Flags;
	GfObjHandle ObjHandle;
	GfObjHandle TargetObjHandle;
	GfObjHandle AttackTargetObjHandle;
	GfObjHandle AutoOperateTargetObjHandle;
	uint32 ObjId = 0;
	int32 AIId = -1;
	uint8 WeaponTypeId = 0;
	uint8 WeaponVoiceType = 0;
	uint8 TurnSize = 0;
	btl::SeType SeType = btl::SeType_None;
	btl::AnimationWeaponMountType AnimationWeaponMountType = btl::AnimationWeaponMountType_None;
	btl::CharacterHandle Handle;
	btl::CharacterParameterHandle ParameterHandle;
	btl::CharacterParameter* Parameter = nullptr;
	navi::Obj* NaviObj = nullptr;
	mm::Vec3 Position = mm::Vec3::Zero;
	mm::Vec3 PendingWarpPosition = mm::Vec3::Zero;
	mm::Vec3 PrevPosition = mm::Vec3::Zero;
	mm::Vec3 NaviGoalPosition = mm::Vec3::Zero;
	mm::Vec3 Direction = mm::Vec3::Zero;
	mm::Vec3 TurnDirection = mm::Vec3::Zero;
	mm::Vec3 LinearVelocity = mm::Vec3::Zero;
	mm::Vec3 PrevLinearVelocity = mm::Vec3::Zero;
	mm::Vec3 PositionBeforeMove = mm::Vec3::Zero;
	mm::Vec3 ExternalForce = mm::Vec3::Zero;
	mm::Quat LocomotionRotation = mm::Quat::Identity;
	mm::Quat PendingWarpRotation = mm::Quat::Identity;
	mm::Vec3 ActionStartPosition = mm::Vec3::Zero;
	mm::Vec3 TauntArrowPosition = mm::Vec3::Zero;
	float AngularVelocity = 0.0f;
	float GravityStrength = 1.0f;
	float DeltaGameTime = 0.0f;
	float DeltaRealTime = 0.0f;
	float TimeScale = 1.0f;
	float AttackRandomElapsed = 0.0f;
	float NotLandingNotBattleElapsed = 0.0f;
	float BounceForce = btl::DEFAULT_BOUNCE_FORCE;
	float SpeedXZ = 0.0f;
	float LandHeightCached = FLT_MAX;
	float LandHeightMin = FLT_MAX;
	float LandHeightSpForce = FLT_MAX;
	float FallStartHeight = -FLT_MAX;
	float NotOnLandCachedHeight = -FLT_MAX;
	float NotOnLandRemaining = 0.0f;
	float StrikeMass = 0.0f;
	float FlyHeight = 0.0f;
	float FloatHeight = 0.0f;
	uint8 PrevKizunaStage = UINT8_MAX;
	uint8 MoveAmountXZ = 0;
	float FallElapsed = 0.0f;
	float TurnStuckElapsed = 0.0f;
	float MoveStuckElapsed = 0.0f;
	float WarpDelayElapsed = 0.0f;
	float WarpStuckElapsed = 0.0f;
	float WarpElapsed = 0.0f;
	float HealPotionRecheckRemaining = FLT_MAX;
	bool bWarpForce = false;
	bool bDeadWarp = false;
	float MoveFreeElapsed = 0.0f;
	int8 TurnState = -1;
	bool bNextTurn = false;
	mm::Vec2 TurnDirectionXZ = mm::Vec2::Zero;
	mm::Vec2 NextTurnDirectionXZ = mm::Vec2::Zero;
	float TurnAnimSpeed = 0.0f;
	float TurnAngle = 0.0f;
	float TurnAnimationAngles[2] = {};
	float TurnAngleMin = 0.0f;
	float TurnAngleMax = 0.0f;
	float LocomotionUpRate = 1.0f;
	float LocomotionForwardRate = 1.0f;
	float RisingRotateElapsed = 0.0f;
	float RisingRotateAngle = 0.0f;
	float DownStartHeight = FLT_MAX;
	float EffectScale = 1.0f;
	float BladeGuardEffectYaw = 0.0f;
	uint8 SendPowerState = NO_INDEX;
	float SendPowerExitSpeed = 1.0f;
	float SendPowerTurnElapsedFrame = 0.0f;
	float TauntEffectElapsedFrame = 0.0f;
	float IKSpinePitch = 0.0f;
	float IKSpineYaw = 0.0f;
	btl::ActionType Action = btl::ActionType_None;
	btl::ActionFlags ActionFlags;
	int32 ActionParamInt = 0;
	float ActionParamFloat = 0.0f;
	struct
	{
		struct
		{
			float SendPowerElapsedFrame;
			float SendPowerDurationFrame;
		} Idle;
		struct
		{
			bool bMoving;
		} Move;
		struct
		{
			float GuardRecoveryElapsedFrame;
		} DriverArts;
		struct
		{
			float ElapsedTime;
			uint8 Counter;
			bool bDriverMove;
			bool bEndVoiceTrigger;
		} BladeArts;
		struct
		{
			uint32 Flags;
			uint16 ButtonChallengeId;
			btl::ButtonChallengeMode ButtonChallengeMode;
			float Counter;
			float ElapsedFrame;
		} SpAttack;
		struct
		{
			float DurationFrame;
		} Support;
		struct
		{
			float ElapsedTime;
			float RisingSlowElapsedFrame;
		} Down;
		struct
		{
			uint32 Type;
			uint32 DownActionState;
			float Elapsed;
		} Dead;
		struct
		{
			float DelayRemaining;
		} OCG;
	} ActionStorage;
	btl::SeType ActionSeType = btl::SeType_None;
	uint8 ActionSeIndex = 0;
	uint8 ActionState = 0;
	uint8 ActionCommandCount = 0;
	btl::ActionCommand ActionCommands[10];
	btl::AnimationType Animation = btl::AnimationType_COUNT;
	uint32 AnimationParam1 = 0;
	uint32 AnimationParam2 = 0;
	float AnimationSpeed = 1.0f;
	float PrevAnimationTime = 0.0f;
	uint8 AnimationLoopIndex = 0;
	mm::Str32 AnimationName;
	mm::Str32 AnimationCommandBuffer;
	mm::Str32 AnimationStateBuffer;
	mm::Str16 CenterBoneName;
	mm::Str16 RotateBoneName;
	uint16 RotateBoneIndex = 0;
	btl::AIMoveData AIMoveData;
	btl::AttackHandle AttackHandle;
	mm::InlineBitmap<16> AttackArtsTimingBitmap;
	uint8 AttackArtsTimingIndex = 0;
	uint8 AttackArtsPaletteIndex = NO_INDEX;
	uint8 AttackArtsSlotIndex = NO_INDEX;
	btl::AttackPosition AttackPosition = btl::AttackPosition_Front;
	btl::CharacterHandle DamageCharacterHandle;
	btl::CharacterHandle KillerCharacterHandle;
	btl::CharacterHandle BackAttackerCharacterHandle;
	btl::CharacterHandle ForceAttackTargetCharacterHandle;
	float BackAttackerRemaining = 0.0f;
	GfAttribute KillerAttribute = GfAttribute_None;
	btl::AttackFlags AttackFlags;
	btl::BanOperateFlags BanOperateFlags;
	btl::CharacterCameraFadeDisableFlags CameraFadeDisableFlags;
	uint8 AutoAttackIndex = 0;
	uint8 DriverArtsExecCount = 0;
	bool bAutoAttack = false;
	bool bNoDead = false;
	bool bCancelComboEnable = false;
	uint8 CancelComboAutoAttackIndex = NO_INDEX;
	GfDriverType DriverType = GfDriverType_Player;
	btl::AnimationType AnimSpecialProcAnimation = btl::AnimationType_COUNT;
	uint32 AnimSpecialProcParam1 = 0;
	uint32 AnimSpecialProcParam2 = 0;
	uint32 AnimSpecialProcStartFrame = 0;
	uint32 AnimSpecialProcEndFrame = 0;
	btl::AnimSpecialProcType AnimSpecialProcType = btl::AnimSpecialProcType_None;
	uint8 AnimSpecialProcState = 0;
	btl::CharacterIKState IKState = btl::CharacterIKState_Off;
	uint8 IKStartStage = 0;
	uint8 IKStartFrame = 0;
	uint8 IKEndStage = 0;
	uint8 IKEndFrame = 0;
	bool bIK = false;
	bool bArtsEffect = false;
	uint8 BounceCount = 0;
	uint8 BounceMax = 0;
	uint8 AvoidCount = 0;
	uint8 ElementalComboDirectorState = 0;
	uint8 ElementalComboDirectorComboId = 0;
	uint32 ElementalComboDirectorUIHandle = 0;
	btl::SlowHandle ElementalComboDirectorSlowHandle;
	uint16 LandingSeCooldown = 0;
	int16 SavedCollisionPriority = btl::COLLISION_PRIO_INVALID;
	int16 SavedDefaultCollisionPriority = btl::COLLISION_PRIO_INVALID;
	float CollisionAdsorption = 0.0f;
	float StopRemaining = 0.0f;
	uint8 FullBurstState = NO_INDEX;
	uint8 FullBurstIndex = 0;
	uint8 FullBurstArtsSlot = 0;
	float FullBurstElapsed = 0.0f;
	float CancelComboRemaining = -1.0f;
	uint8 ChainAttackSlotSelect = NO_INDEX;
	float ChainAttackAutoSelectElapsed = 0.0f;
	uint8 CriticalChainCount = 0;
	uint8 CriticalRateBoost = 0;
	uint8 GuardRateBoost = 0;
	btl::ReactionType ActionReactionType = btl::ReactionType_None;
	btl::ReactionType InitialReactionType = btl::ReactionType_None;
	uint8 InitialReactionLevel = 0;
	float InitialReactionRemaining = 0.0f;
	float DelayAttackRemaining = -1.0f;
	uint8 DelayAttackArtsSlotIndex = NO_INDEX;
	uint8 DelayAttackArtsTimingIndex = NO_INDEX;
	bool bDelayAttackAutoAttack = false;
	bool bDelayAttack = false;
	bool bAIUseNavi = true;
	int32 Stamp = 0;
	float SuperArmorRemaining = 0.0f;
	float PerfectAvoidRemaining = 0.0f;
	float NoDamageRemaining = 0.0f;
	float NoHealThankRemaining = 0.0f;
	float WeaponAlphaResetRemaining = 0.0f;
	btl::BladeActionType BladeActionType = btl::BladeActionType_None;
	btl::BladeTimerMode BladeTimerMode = btl::BladeTimerMode_None;
	GfAttribute NextSeAttribute = GfAttribute_COUNT;
	fw::EffectHandle EffectHandles[btl::EffectType_COUNT];
	btl::DelayVoiceInfo DelayVoiceInfos[btl::DelayVoiceType_COUNT];
	btl::SlowInfo SlowInfos[btl::SlowType_COUNT];
	btl::AlphaInfo AlphaInfos[btl::AlphaType_COUNT];
	float AlphaSetRate[btl::AlphaSetType_COUNT] = {};
	btl::CustomVoiceBitmap CustomVoiceEnableBitmap;
	btl::CustomVoiceBitmap CustomVoiceEndBitmap;
	btl::CustomVoiceType CustomVoiceTypes[btl::CUSTOM_VOICE_MAX];
	uint8 CustomVoiceParams[btl::CUSTOM_VOICE_MAX];
	float EnhanceTimers[btl::ENHANCE_TIMER_COUNT] = {};
	float BladeChangeAIDelayRemaining = 0.0f;
	float BladeChangeAIElementalComboFinishSwapRemaining = 0.0f;
	float BladeChangeAIPneumaElementChangeElapsed = 0.0f;
	float BladeTimer = 0.0f;
	float BladeSupportInterval[btl::BLADE_SUPPORT_MAX] = {};
	float BladeStandAdjustRejudgeRemaining = 0.0f;
	float BladeStandAdjustSkipRemaining = 0.0f;
	float StopAITimeRemaining = 0.0f;
	float InsideBattleLockRemaining = 0.0f;
	float BladeStandAdjustCondElapsed = 0.0f;
	float BladeStandAdjustFrameElapsed = 0.0f;
	float BladeStandSideMemory = 0.0f;
	uint8 BladeStandAngle = 0;
	uint8 BladeStandSide = 0;
	mm::InlineBitmap<btl::BLADE_SUPPORT_MAX> BladeSupportBitmap;
	mm::InlineBitmap<GfAttribute_COUNT + 1> RimBloomIdBitmap;
	uint32 RimBloomId = 0;
	btl::ButtonChallengeHandle ButtonChallengeHandle;
	btl::ElementalComboManager ElementalComboManager;
	btl::ElementalEffectTypeBitmap ElementalEffectUIBitmap;
	mm::InlineString<4> VoiceStr;
	mm::InlineQueue<btl::AnimationMoveDistanceCache, 20> AnimationMoveDistanceCache;
};

MM_NAMESPACE_END()
