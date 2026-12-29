#pragma once

#include "btl.h"

#include "gf/GfCommon.h"

MM_NAMESPACE(btl)

#define BTL_ACTION_PARAM_REACT(type, level) (((uint16)(type) << 16) | (uint16)level)
#define BTL_ACTION_PARAM_REACT_TYPE(param) ((param) >> 16)
#define BTL_ACTION_PARAM_REACT_LEVEL(param) ((param) & 0xFFFF)

static constexpr uint32 CHARACTER_MAX = 93;
static constexpr uint32 PLAYER_CHARACTER_START = 0;
static constexpr uint32 PLAYER_CHARACTER_END = 22;
static constexpr uint32 ENEMY_CHARACTER_START = 23;
static constexpr uint32 ENEMY_CHARACTER_END = 92;
static constexpr uint32 PLAYER_GROUP_MAX = 3;
static constexpr uint32 ENEMY_GROUP_MAX = 35;
static constexpr uint32 GROUP_MAX = PLAYER_GROUP_MAX + ENEMY_GROUP_MAX;
static constexpr uint32 AUTO_ATTACK_MAX = 3;
static constexpr uint32 REGULAR_ARTS_SLOT_MAX = 3;
static constexpr uint32 ARTS_SLOT_MAX = 16;
static constexpr uint32 ARTS_SLOT_BLADE_SP_ATTACK_TRINITY_NIA = 13;
static constexpr uint32 ARTS_SLOT_BLADE_SP_ATTACK_TRINITY_HOMURA = 14;
static constexpr uint32 ARTS_SLOT_BLADE_SP_ATTACK = 15;
static constexpr uint32 ARTS_SUPPORT_SLOT_MAX = 3;
static constexpr uint32 ARTS_SUPPORT_SLOT_AWAKENING = 11;
static constexpr uint32 ARTS_LEVEL_MAX = 5;
static constexpr uint32 ARTS_LEVEL_MAX_WITH_AWAKENING = 6;
static constexpr uint32 KIZUNA_STAGE_MAX = 6;
static constexpr uint32 KIZUNA_GAUGE_MIN = 300;
static constexpr uint32 KIZUNA_GAUGE_MAX = 1000;
static constexpr uint32 PARTY_GAUGE_SEGMENT_COUNT = 3;
static constexpr uint32 PARTY_GAUGE_SEGMENT_MAX = 100;
static constexpr uint32 PARTY_GAUGE_MAX = PARTY_GAUGE_SEGMENT_MAX * PARTY_GAUGE_SEGMENT_COUNT;
static constexpr uint32 ATTACK_TIMING_MAX = 16;
static constexpr uint32 BLADE_SUPPORT_MAX = 9;
static constexpr float GRAVITY = 9.80665f;
static constexpr float INVALID_POSITION = 3000.0f;
static constexpr float DEFAULT_BOUNCE_FORCE = 0.38f;
static constexpr float OCG_TIME_MAX = 99.0f;
static constexpr float RESCUE_RANGE = 3.0f;
static constexpr float RESCUE_GAME_OVER_TIME = 15.0f;
static constexpr int16 COLLISION_PRIO_INVALID = -30000;
static constexpr uint32 DAMAGE_MAX = 999999;
static constexpr uint32 CHAIN_ATTACK_BASE_DAMAGE_RATE = 1783;
static constexpr uint32 OCG_DAMAGE_MAX = 99999999;
static constexpr uint32 OCG_COUNT_MAX = 999;
static constexpr uint32 OCG_BONUS_MAX = 999;
static constexpr uint32 CLEAR_TIME_MAX = 5999;

MM_FORCEINLINE static constexpr float TimeToFrame(float InTime)
{
	return InTime * ml::FRAME_RATE;
}

MM_FORCEINLINE static constexpr float FrameToTime(float InFrame)
{
	return InFrame / ml::FRAME_RATE;
}

enum PauseType : uint8
{
	PauseType_ChainAttackSelect,
	PauseType_ChainAttackResult,
	PauseType_ButtonChallenge,
	PauseType_FutureView,
	PauseType_OCGResult,
	PauseType_BattleChallengeRetire,
	PauseType_TutorialMenu,
	PauseType_QuestCompleteMenu,
	PauseType_PreciousMenu,
	PauseType_COUNT,
};

MM_ENUM_BITMAP(PauseType, PauseBitmap);

enum BuffType : uint8
{
	BuffType_None = 0,
	BuffType_CriticalUp = 1,
	BuffType_AccuracyUp = 2,
	BuffType_ArtsPlus = 3,
	BuffType_RechargeBoost = 4,
	BuffType_AbsorbDamage = 5,
	BuffType_NullifyReaction = 6,
	BuffType_DebuffCancel = 7,
	BuffType_BackAttackUp = 8,
	BuffType_DrawAggro = 9,
	BuffType_Invincible = 10,
	BuffType_Taunt = 11,
	BuffType_Stench = 12,
	BuffType_ShackleDriver = 13,
	BuffType_ShackleBlade = 14,
	BuffType_NullifyHeal = 15,
	BuffType_MonadoArmor = 16,
	BuffType_SuperStrength = 17,
	BuffType_Doom = 21,
	BuffType_GuardRecovery = 22,
	BuffType_PhysicalDefenseDown = 23,
	BuffType_EtherDefenseDown = 24,
	BuffType_ResistanceDown = 25,
	BuffType_AngryArts = 35,
	BuffType_COUNT,
};

MM_ENUM_BITMAP(BuffType, BuffTypeBitmap);

enum ReactionType : uint8
{
	ReactionType_None = 0,
	ReactionType_Knockback = 1,
	ReactionType_Blow = 2,
	ReactionType_Break = 3,
	ReactionType_Down = 4,
	ReactionType_Rising = 5,
	ReactionType_Smash = 6,
	ReactionType_COUNT,
};

MM_ENUM_BITMAP(ReactionType, ReactionTypeBitmap);

enum FightComboType : uint8
{
	FightComboType_None = 0,
	FightComboType_Break = 1,
	FightComboType_Down = 2,
	FightComboType_Rising = 3,
	FightComboType_Smash = 4,
	FightComboType_COUNT,
};

MM_ENUM_BITMAP(FightComboType, FightComboTypeBitmap);

enum UniteComboId : uint8
{
	UniteComboId_2Stages = 1,
	UniteComboId_3Stages = 2,
	UniteComboId_4Stages = 3,
	UniteComboId_5Stages = 4,
	UniteComboId_6Stages = 5,
	UniteComboId_7Stages = 6,
};

enum ElementalEffectType : uint8
{
	ElementalEffectType_None = 0,
	ElementalEffectType_SealSelfDestruct = 1,
	ElementalEffectType_SealStench = 2,
	ElementalEffectType_SealBlow = 3,
	ElementalEffectType_SealShackleDriver = 4,
	ElementalEffectType_SealBackAttack = 5,
	ElementalEffectType_SealShackleBlade = 6,
	ElementalEffectType_SealKizunaDown = 7,
	ElementalEffectType_SealReinforcements = 8,
	ElementalEffectType_COUNT,
};

MM_ENUM_BITMAP(ElementalEffectType, ElementalEffectTypeBitmap);

enum ReactionResistType : uint8
{
	ReactionResistType_None,
	ReactionResistType_Nullify,
	ReactionResistType_Resist,
};

enum PouchBuffType : uint8
{
	PouchBuffType_DamageArmor,
	PouchBuffType_HpRecoveryUp,
	PouchBuffType_PhysicalDamageTakenDown,
	PouchBuffType_EtherDamageTakenDown,
	PouchBuffType_DriverArtsRecast,
	PouchBuffType_PartyGaugeGainUp,
	PouchBuffType_BaseKizunaUp,
	PouchBuffType_KizunaGainUp,
	PouchBuffType_KizunaLossDown,
	PouchBuffType_BladeArtsRecast,
	PouchBuffType_SupportArtsEffectUp,
	PouchBuffType_BladeArtsDamageUp,
	PouchBuffType_COUNT
};

enum EnhanceType : uint16
{
	EnhanceType_MaxHPBoost,
	EnhanceType_StrengthBoost,
	EnhanceType_EtherBoost,
	EnhanceType_DexterityBoost,
	EnhanceType_AgilityBoost,
	EnhanceType_LuckBoost,
	EnhanceType_CriticalRateBoost,
	EnhanceType_PhysicalDefenseBoost,
	EnhanceType_EtherDefenseBoost,
	EnhanceType_GuardRateBoost,
	EnhanceType_MaxHPUp,
	EnhanceType_StrengthUp,
	EnhanceType_EtherUp,
	EnhanceType_DexterityUp,
	EnhanceType_AgilityUp,
	EnhanceType_LuckUp,
	EnhanceType_CriticalRateUp,
	EnhanceType_PhysicalDefenseUp,
	EnhanceType_EtherDefenseUp,
	EnhanceType_GuardRateUp,
	EnhanceType_FamilyDamageUp,
	EnhanceType_FamilyExecution = EnhanceType_FamilyDamageUp + 9,
	EnhanceType_ElementalComboDamageUp = EnhanceType_FamilyExecution + 9,
	EnhanceType_UniteComboEffectUp,
	EnhanceType_EtherCounter,
	EnhanceType_CounterPhysical,
	EnhanceType_AutoAttackDamageHeal,
	EnhanceType_ArtDamageHeal,
	EnhanceType_KillHeal,
	EnhanceType_CriticalDamageAbsorb,
	EnhanceType_CriticalDamageUp,
	EnhanceType_AutoAttackRepeatChance,
	EnhanceType_FrontDamageUp,
	EnhanceType_SideDamageUp,
	EnhanceType_BackDamageUp,
	EnhanceType_SurpriseAttackDamageUp,
	EnhanceType_DownDamageUp,
	EnhanceType_RisingDamageUp,
	EnhanceType_SmashDamageUp,
	EnhanceType_HigherLevelDamageUp,
	EnhanceType_FriendDeadDamageUp,
	EnhanceType_GuardBreak,
	EnhanceType_NullifyReflect,
	EnhanceType_HpLessEqualDamageUp,
	EnhanceType_BattleStartDamageUp = EnhanceType_HpLessEqualDamageUp + 10,
	EnhanceType_EnemyDeadCountDamageUp,
	EnhanceType_BreakDurationUp,
	EnhanceType_DownDurationUp,
	EnhanceType_RisingDurationUp,
	EnhanceType_AutoAttackDamageUp,
	EnhanceType_BeingTargetDamageUp,
	EnhanceType_IndoorsDamageUp,
	EnhanceType_OutdoorsDamageUp,
	EnhanceType_BladeChangeCountDamageUp,
	EnhanceType_BladeOppositeGenderDamageUp,
	EnhanceType_EnemyDownResistDown,
	EnhanceType_EnemyRisingResistDown,
	EnhanceType_AttributeDamageTakenDown,
	EnhanceType_GuardNoDamage = EnhanceType_AttributeDamageTakenDown + 9,
	EnhanceType_GuardHealAttribute,
	EnhanceType_GuardReflectAttribute = EnhanceType_GuardHealAttribute + 9,
	EnhanceType_HpLessEqualAvoidUp = EnhanceType_GuardReflectAttribute + 9,
	EnhanceType_MoveAvoidUp = EnhanceType_HpLessEqualAvoidUp + 10,
	EnhanceType_HpLessEqualGuardRateUp,
	EnhanceType_PartyCloseDamageTakenDown = EnhanceType_HpLessEqualGuardRateUp + 10,
	EnhanceType_HpLessEqualDamageTakenDown,
	EnhanceType_HpGreaterEqualDamageUp = EnhanceType_HpLessEqualDamageTakenDown + 10,
	EnhanceType_SpikeDamageDown = EnhanceType_HpGreaterEqualDamageUp + 10,
	EnhanceType_BreakResistUp,
	EnhanceType_DownResistUp,
	EnhanceType_RisingResistUp,
	EnhanceType_SmashResistUp,
	EnhanceType_BlowResistUp,
	EnhanceType_KnockbackResistUp,
	EnhanceType_PierceResist,
	EnhanceType_PreventElementalEffect,
	EnhanceType_AutoAttackHateDown,
	EnhanceType_AutoAttackHateUp,
	EnhanceType_ArtsHateDown,
	EnhanceType_ArtsHateUp,
	EnhanceType_HateReductionUp,
	EnhanceType_TimerHateUp,
	EnhanceType_StartHateUp,
	EnhanceType_ReviveHealUp,
	EnhanceType_ReviveTargetHealUp,
	EnhanceType_DriverArtHeal,
	EnhanceType_MoveHeal,
	EnhanceType_ArtsHealUp,
	EnhanceType_NonPotionHealUp,
	EnhanceType_ReceiveHitHealChance,
	EnhanceType_AutoAttackCancelComboDriverArtHeal,
	EnhanceType_CancelComboRecastUp,
	EnhanceType_AutoAttackCancelArtDamageUp,
	EnhanceType_SurviveOncePerBattle,
	EnhanceType_NightAccuracyUp,
	EnhanceType_DayAccuracyUp,
	EnhanceType_ExpRateUp,
	EnhanceType_WpRateUp,
	EnhanceType_BladeArtsButtonChallengeExcellentPartyGaugeUp,
	EnhanceType_CriticalPartyGaugeUp,
	EnhanceType_ArtsPartyGaugeUp,
	EnhanceType_EnemyCountDamageUp,
	EnhanceType_ReflectDamageUp,
	EnhanceType_ChainAttackStartPowerUp,
	EnhanceType_ChainAttackStartCriticalHitRateUp,
	EnhanceType_ChainAttackHeal,
	EnhanceType_ChainAttackRevive,
	EnhanceType_ChainAttackEndPartyGaugeUp,
	EnhanceType_EtherCannonRangeUp,
	EnhanceType_DeadPartyHeal,
	EnhanceType_DriverArtStartReady,
	EnhanceType_FirstDriverArtDamageUp = EnhanceType_DriverArtStartReady + btl::ARTS_SLOT_MAX,
	EnhanceType_ArtsResetRandomRecast,
	EnhanceType_EnemyGuardNoRepel,
	EnhanceType_GoldDropRateUp,
	EnhanceType_ItemDropRateUp,
	EnhanceType_WeaponAttackUp,
	EnhanceType_DeadNoKizunaDown = EnhanceType_WeaponAttackUp + 50,
	EnhanceType_ArtsButtonChallengeSuccessKizunaUp,
	EnhanceType_PartyMissKizunaUp,
	EnhanceType_PartyHitAffinityUp,
	EnhanceType_SupportArtsProbabilityUp,
	EnhanceType_SupportArtsDurationUp,
	EnhanceType_KizunaMaxBarrier,
	EnhanceType_KizunaMaxDamageUp,
	EnhanceType_KizunaMaxAvoidUp,
	EnhanceType_PlayerInitiativeKizunaUp,
	EnhanceType_EnemyInitiativeKizunaUp,
	EnhanceType_BladeCoolTimeDown,
	EnhanceType_BladeChangePartyHeal,
	EnhanceType_KizunaLinkRangeUp,
	EnhanceType_BladeArtsDamageUp,
	EnhanceType_HitSpawnPotion = EnhanceType_BladeArtsDamageUp + 4,
	EnhanceType_PotionHealUp,
	EnhanceType_HpLessEqualExecution,
	EnhanceType_KizunaMaxPartyAccuracyAvoidUp = EnhanceType_HpLessEqualExecution + 10,
	EnhanceType_TimerKizunaMaxPartyHeal,
	EnhanceType_ElementalComboDamageDown,
	EnhanceType_EvadeDamageUp,
	EnhanceType_KizunaMaxArtsRecastRechargeUp,
	EnhanceType_AttackHateDown,
	EnhanceType_DefenseUp,
	EnhanceType_PerfectHitEvadeChance,
	EnhanceType_ReflectAttack,
	EnhanceType_KizunaMaxPerfectAvoid,
	EnhanceType_DownRisingDamageUp,
	EnhanceType_Execution,
	EnhanceType_KizunaMaxPartyDamageTakenDown,
	EnhanceType_KizunaMaxPartyAttackRangeDamageUp,
	EnhanceType_KillHealParty,
	EnhanceType_KizunaMaxPartyHealUp,
	EnhanceType_TimerHateUpAttackHateUp,
	EnhanceType_FriendLowHpDamageUpDamageTakenDown,
	EnhanceType_BladeArtsBlockMove,
	EnhanceType_LowHpBladeArtsDamageUp,
	EnhanceType_PreventReaction,
	EnhanceType_UniteComboPartyHeal,
	EnhanceType_GoldCollectedAttackPowerUp,
	EnhanceType_HitDropGold,
	EnhanceType_EnemyRecastRechargeDown,
	EnhanceType_BossNamedEnemyBattleDamageUp,
	EnhanceType_ArtsRecastKeep,
	EnhanceType_PierceArtsDamageUp,
	EnhanceType_KizunaMaxDamageUpDamageTakenUp,
	EnhanceType_Pierce,
	EnhanceType_FlipEnemyDefense,
	EnhanceType_PartyDamageUpOnWeakAttribute,
	EnhanceType_PartyBlowOnHit,
	EnhanceType_AutoAttackSpeedUp,
	EnhanceType_AutoAttackRepeatDamageUp,
	EnhanceType_DownEnemyDamageUpDurationUp,
	EnhanceType_DriverArtDrainHP,
	EnhanceType_HitHateDown,
	EnhanceType_CriticalArtsSpAttackRecharge,
	EnhanceType_BladeArtKizunaUp,
	EnhanceType_EnemyBreakResistDown,
	EnhanceType_TimerHpLessEqualHeal,
	EnhanceType_BladeArtsAccumDamageUp,
	EnhanceType_KnockbackOnHit,
	EnhanceType_KizunaMaxAccuracyUp,
	EnhanceType_HealPotionTimeoutUp,
	EnhanceType_FemaleCountDamageUp,
	EnhanceType_KizunaMaxDamageUpDamageTakenDown,
	EnhanceType_ChainAttackSelectPartyCriticalRateUp,
	EnhanceType_BladeChangeAppearDamage,
	EnhanceType_DriverArtsCancelCombo,
	EnhanceType_CancelComboWindowUp,
	EnhanceType_HitHealParty,
	EnhanceType_BladeChangeComboBufferTimeAdd,
	EnhanceType_KizunaMaxPartyDamageUp,
	EnhanceType_AwakeningDriver,
	EnhanceType_AwakeningParty,
	EnhanceType_GuardHealAttackedArtsRecastUp,
	EnhanceType_RangedAttackEvadeChance,
	EnhanceType_SelfItemDropRateUp,
	EnhanceType_BladeChangeReadyArtsCoolDown,
	EnhanceType_EtherArtsDamageDown,
	EnhanceType_PhysicalArtsDamageUp,
	EnhanceType_EtherArtsDamageUp,
	EnhanceType_WeakAttributeDamageUp,
	EnhanceType_WeakAttributeDamageTakenUp,
	EnhanceType_EatCountDamageUp,
	EnhanceType_ArtsAttributeAddUp,
	EnhanceType_AngryResetHate,
	EnhanceType_DamageHateUp,
	EnhanceType_TimerHpHeal,
	EnhanceType_MoveSpeedUp,
	EnhanceType_AngryElementalComboDurationDown,
	EnhanceType_PerfectAvoidAdd,
	EnhanceType_FoeCountDamageUp,
	EnhanceType_AngrySpread,
	EnhanceType_StenchEscape,
	EnhanceType_TauntResistUp,
	EnhanceType_ShackleDriverResistUp,
	EnhanceType_ShackleBladeResistUp,
	EnhanceType_CancelComboDamageSelf,
	EnhanceType_BuffDurationUp,
	EnhanceType_MultiHitDamageSplit,
	EnhanceType_PartyRangeDamageUp,
	EnhanceType_PartyRangeDamageTakenDown,
	EnhanceType_ArtsRecastRechargeUp,
	EnhanceType_HitSpawnPotion2,
	EnhanceType_ChainAttackAntiResistantAttributeOneHit,
	EnhanceType_ChainAttackResistantAttributeNearbyDamage,
	EnhanceType_ChainAttackResistantAttributePrioritizeDamaged,
	EnhanceType_StenchResistUp,
	EnhanceType_InvHpRateDamageUp,
	EnhanceType_FightComboIgnorePrereq,
	EnhanceType_ElementalComboElementBallAdd,
	EnhanceType_DeadKeepHate,
	EnhanceType_MindEye,
	EnhanceType_PartyGaugeDown,
	EnhanceType_DeadCountDamageUp,
	EnhanceType_AutoAttackArtsSpeedUp,
	EnhanceType_SpAttackAccumDamageUp,
	EnhanceType_FutureView,
	EnhanceType_BladeArtsRemoveElementalAwake,
	EnhanceType_KizunaMaxCriticalRateUp,
	EnhanceType_CriticalAccumDamageUp,
	EnhanceType_EvadeAreaDamage,
	EnhanceType_EvadeHealChance,
	EnhanceType_EvadeArtsRecastUp,
	EnhanceType_PartyDamageUpRising,
	EnhanceType_HealPotionDamageUp,
	EnhanceType_ItemCollectRangeUp,
	EnhanceType_NullifyHealResistUp,
	EnhanceType_DoomResistUp,
	EnhanceType_PartyGaugeDownResist,
	EnhanceType_DamageDealtUpDamageTakenUp,
	EnhanceType_DamageUpDamageTakenDown,
	EnhanceType_PartyDebuffResistUp,
	EnhanceType_CancelComboDamageUp,
	EnhanceType_PartyGaugeLimitUp,
	EnhanceType_BladeArtsRemoveAngry,
	EnhanceType_OCG,
	EnhanceType_KizunaMaxDamageCriticalRateUp,
	EnhanceType_TerrainDamageDown,
	EnhanceType_KizunaMaxDamageUpAvoidUp,
	EnhanceType_CriticalDamageUpHitHealParty,
	EnhanceType_COUNT,
};

MM_ENUM_BITMAP(EnhanceType, EnhanceTypeBitmap);

enum EnhanceRateMode : uint8
{
	EnhanceRateMode_Percent,
	EnhanceRateMode_Value,
	EnhanceRateMode_One,
	EnhanceRateMode_Zero,
};

enum EnhanceCombineMode : uint8
{
	EnhanceCombineMode_Add,
	EnhanceCombineMode_Max,
	EnhanceCombineMode_Min,
};

struct EnhanceEffect
{
	float Rate = 0.0f;
	uint16 Value = 0;
	uint8 NameId = 0;
	bool bBuff = false;
	bool bUI = false;
	bool bPartyGauge = false;
};

struct Enhance
{
	btl::EnhanceType Type;
	btl::EnhanceRateMode RateMode;
	btl::EnhanceCombineMode CombineMode;
	btl::EnhanceEffect Effect;
};

enum HitEffectType : uint8
{
	HitEffectType_None,
	HitEffectType_Slash,
	HitEffectType_Blunt,
};

enum SeType : uint8
{
	SeType_None = 0,
	SeType_CommonSystem = 1,
	SeType_CommonWeapon = 2,
	SeType_CommonAttribute = 3,
	SeType_Attribute_Start = 4,
	SeType_Weapon_Start = 12,
#ifdef SWITCH2_EDITION
	SeType_OCG = 225,
#else
	SeType_OCG = 223,
#endif
};

enum CommonSystemSe : uint32
{
	CommonSystemSe_HitSlash = 1,
	CommonSystemSe_HitSlashArts = 2,
	CommonSystemSe_HitBlunt = 3,
	CommonSystemSe_HitBluntArts = 4,
	CommonSystemSe_HitMechSlash = 5,
	CommonSystemSe_HitMechSlashArts = 6,
	CommonSystemSe_HitMechBlunt = 7,
	CommonSystemSe_HitMechBluntArts = 8,
	CommonSystemSe_HitAttributeFire = 10,
	CommonSystemSe_HitAttributeWater = 11,
	CommonSystemSe_HitAttributeWind = 12,
	CommonSystemSe_HitAttributeEarth = 13,
	CommonSystemSe_HitAttributeVolt = 14,
	CommonSystemSe_HitAttributeIce = 15,
	CommonSystemSe_HitAttributeLight = 16,
	CommonSystemSe_HitAttributeDark = 17,
	CommonSystemSe_HitBulletFire = 18,
	CommonSystemSe_HitBulletWater = 19,
	CommonSystemSe_HitBulletWind = 20,
	CommonSystemSe_HitBulletEarth = 21,
	CommonSystemSe_HitBulletVolt = 22,
	CommonSystemSe_HitBulletIce = 23,
	CommonSystemSe_HitBulletLight = 24,
	CommonSystemSe_HitBulletDark = 25,
	CommonSystemSe_NoDamage = 26,
	CommonSystemSe_Reflect = 27,
	CommonSystemSe_Absorb = 28,
	CommonSystemSe_BladeGuard = 29,
	CommonSystemSe_Guard = 30,
	CommonSystemSe_ComboBallBreak = 31,
	CommonSystemSe_KizunaMax = 32,
	CommonSystemSe_KizunaLost = 33,
	CommonSystemSe_KizunaUp = 34,
	CommonSystemSe_KizunaDown = 35,
	CommonSystemSe_KizunaLinkStart = 36,
	CommonSystemSe_KizunaLinkEnd = 37,
	CommonSystemSe_Hate = 50,
	CommonSystemSe_Buff = 53,
	CommonSystemSe_Debuff = 54,
	CommonSystemSe_ChainAttack = 57,
	CommonSystemSe_Angry = 60,
	CommonSystemSe_LandingS = 61,
	CommonSystemSe_LandingSWater = 62,
	CommonSystemSe_LandingM = 63,
	CommonSystemSe_LandingMWater = 64,
	CommonSystemSe_LandingL = 65,
	CommonSystemSe_LandingLWater = 66,
	CommonSystemSe_LandingLL = 67,
	CommonSystemSe_LandingLLWater = 68,
	CommonSystemSe_CancelCombo = 70,
	CommonSystemSe_PassWeapon = 72,
	CommonSystemSe_ReturnWeapon = 75,
	CommonSystemSe_ElementalComboStage1 = 77,
	CommonSystemSe_ElementalComboStage2 = 78,
	CommonSystemSe_ElementalComboStage3 = 79,
	CommonSystemSe_BladeChangeTora = 129,
	CommonSystemSe_Slow = 130,
	CommonSystemSe_ElementalComboSlow = 131,
	CommonSystemSe_ResistantAttributeBreak = 133,
};

static constexpr uint32 SE_TYPE_COMMON_SYSTEM = 60000;
static constexpr uint32 SE_TYPE_COMMON_WEAPON = 60001;
static constexpr uint32 SE_TYPE_WEAPON = 60002;
static constexpr uint32 SE_TYPE_ATTRIBUTE = 60003;
static constexpr uint32 SE_TYPE_CHARACTER = 60004;

enum KizunaFluctuateType : uint8
{
	KizunaFluctuateType_None = 0,
	KizunaFluctuateType_Kill = 1,
	KizunaFluctuateType_Critical = 2,
	KizunaFluctuateType_BladeArts = 3,
	KizunaFluctuateType_Guard = 4,
	KizunaFluctuateType_Avoid = 5,
	KizunaFluctuateType_Link = 6,
	KizunaFluctuateType_WeakAttribute = 7,
	KizunaFluctuateType_DriverArts = 8,
	KizunaFluctuateType_ElementalCombo = 9,
	KizunaFluctuateType_FightCombo = 10,
	KizunaFluctuateType_ButtonChallengeGood = 11,
	KizunaFluctuateType_ButtonChallengeGreat = 12,
	KizunaFluctuateType_ButtonChallengeExcellent = 13,
	KizunaFluctuateType_SufferCritical = 14,
	KizunaFluctuateType_SufferAvoid = 15,
	KizunaFluctuateType_SufferGuard = 16,
	KizunaFluctuateType_SufferWeakAttribute = 17,
	KizunaFluctuateType_SufferFriendDown = 18,
	KizunaFluctuateType_LinkLoss = 19,
	KizunaFluctuateType_SufferElementalCombo = 20,
	KizunaFluctuateType_SufferFightCombo = 21,
	KizunaFluctuateType_LinkRecover = 22,
};

enum PartyGaugeFluctuateType : uint8
{
	PartyGaugeFluctuateType_None = 0,
	PartyGaugeFluctuateType_FightCombo = 1,
	PartyGaugeFluctuateType_ElementalCombo = 2,
	PartyGaugeFluctuateType_Critical = 3,
	PartyGaugeFluctuateType_Enhance = 4,
	PartyGaugeFluctuateType_Decay = 5,
	PartyGaugeFluctuateType_Break = 7,
	PartyGaugeFluctuateType_Down = 8,
	PartyGaugeFluctuateType_Rising = 9,
	PartyGaugeFluctuateType_ElementalComboStage1 = 10,
	PartyGaugeFluctuateType_ElementalComboStage2 = 11,
	PartyGaugeFluctuateType_HealPotion = 12,
	PartyGaugeFluctuateType_Rescue = 250,
	PartyGaugeFluctuateType_ChainAttack = 251,
	PartyGaugeFluctuateType_BattleStartMax = 252,
	PartyGaugeFluctuateType_OCG = 253,
};

enum TrustFluctuateType : uint8
{
	TrustFluctuateType_None = 0,
	TrustFluctuateType_EnemyDead = 1,
	TrustFluctuateType_KizunaMax = 2,
	TrustFluctuateType_BladeArts1 = 3,
	TrustFluctuateType_BladeArts2 = 4,
	TrustFluctuateType_BladeArts3 = 5,
	TrustFluctuateType_SpAttack = 6,
};

enum IdeaFluctuateType : uint8
{
	IdeaFluctuateType_None = 0,
	IdeaFluctuateType_EnemyDead = 1,
	IdeaFluctuateType_NamedEnemyDead = 2,
	IdeaFluctuateType_BossEnemyDead = 3,
};

enum HateFluctuateType : uint8
{
	HateFluctuateType_Damage,
	HateFluctuateType_Attack,
	HateFluctuateType_PlayerHeal,
	HateFluctuateType_Heal,
	HateFluctuateType_PlayerArts,
	HateFluctuateType_Arts,
};

enum BladeArtsRecastType : uint8
{
	BladeArtsRecastType_None = 0,
	BladeArtsRecastType_DriverArts = 1,
	BladeArtsRecastType_CancelAutoAttack1 = 2,
	BladeArtsRecastType_CancelAutoAttack2 = 3,
	BladeArtsRecastType_CancelAutoAttack3 = 4,
	BladeArtsRecastType_Break = 5,
	BladeArtsRecastType_Down = 6,
	BladeArtsRecastType_Rising = 7,
	BladeArtsRecastType_Smash = 8,
	BladeArtsRecastType_WeakAttribute = 9,
	BladeArtsRecastType_ButtonChallengeGood = 10,
	BladeArtsRecastType_ButtonChallengeGreat = 11,
	BladeArtsRecastType_ButtonChallengeExcellent = 12,
	BladeArtsRecastType_CancelCombo = 13,
	BladeArtsRecastType_CancelBladeChange = 14,
	BladeArtsRecastType_CancelBladeArts = 15,
};

enum AdditionalEnhanceType : uint8
{
	AdditionalEnhanceType_Arts,
	AdditionalEnhanceType_BulletArts,
	AdditionalEnhanceType_BladeArts,
	AdditionalEnhanceType_Angry1,
	AdditionalEnhanceType_Angry2,
	AdditionalEnhanceType_Angry3,
	AdditionalEnhanceType_COUNT,
};

MM_ENUM_BITMAP(AdditionalEnhanceType, AdditionalEnhanceBitmap);

enum SpecialEnhanceType : uint8
{
	SpecialEnhanceType_PartyCloseDamageTakenDown,
	SpecialEnhanceType_HateReductionUp,
	SpecialEnhanceType_HateUp,
	SpecialEnhanceType_KizunaMaxPartyDamageTakenDown,
	SpecialEnhanceType_KizunaMaxPartyAttackRangeDamageUp,
	SpecialEnhanceType_KizunaMaxPartyHealUp,
	SpecialEnhanceType_EnemyRecastRechargeDown,
	SpecialEnhanceType_PartyDamageUpOnWeakAttribute,
	SpecialEnhanceType_PartyBlowOnHit,
	SpecialEnhanceType_KizunaMaxPartyDamageUp,
	SpecialEnhanceType_KizunaMaxCriticalRateUp,
	SpecialEnhanceType_PartyDamageUpRising,
	SpecialEnhanceType_PartyDebuffResistUp,
	SpecialEnhanceType_PartyRangeDamageUp,
	SpecialEnhanceType_PartyRangeDamageTakenDown,
	SpecialEnhanceType_EvadeDamageUp,
	SpecialEnhanceType_ArtsDamageUp,
	SpecialEnhanceType_SpAttackDamageUp,
	SpecialEnhanceType_CriticalDamageUp,
	SpecialEnhanceType_HealPotionDamageUp,
	SpecialEnhanceType_CancelComboDamageUp,
	SpecialEnhanceType_COUNT,
};

enum SpecialEffectType : uint8
{
	SpecialEffectType_EtherAffinityPlayer,
	SpecialEffectType_EtherAffinityEnemy,
	SpecialEffectType_SpBenkeiWeapon,
	SpecialEffectType_COUNT,
};

enum AttackPosition : uint8
{
	AttackPosition_Front,
	AttackPosition_Left,
	AttackPosition_Right,
	AttackPosition_Back,
	AttackPosition_COUNT,
};

MM_ENUM_BITMAP(AttackPosition, AttackPositionBitmap);

enum FutureViewResult : uint8
{
	FutureViewResult_None,
	FutureViewResult_Prevent,
	FutureViewResult_Ensure,
};

enum ConditionType : uint8
{
	ConditionType_AnchorShotPowerup = 0,
	ConditionType_ElementalCombo = 1,
	ConditionType_ChainAttack = 2,
	ConditionType_NoHikariToHomura = 3,
	ConditionType_NoHomuraToHikari = 4,
	ConditionType_Hikari = 5,
	ConditionType_Awakening = 6,
	ConditionType_Jiji = 8,
	ConditionType_DropCrystal = 10,
	ConditionType_TrinityAttack = 11,
	ConditionType_SoloDriver = 13,
	ConditionType_DropEmptyOrb = 14,
	ConditionType_PneumaSpAttack = 15,
};

enum AchievementType : uint8
{
	AchievementType_BladeArts,
	AchievementType_SpAttack,
	AchievementType_BladeSupportArts,
	AchievementType_Kizuna,
	AchievementType_FightCombo,
	AchievementType_DriverCombo,
	AchievementType_FightComboFinish,
	AchievementType_ElementalCombo,
	AchievementType_BladeCombo,
	AchievementType_ElementalComboFinish,
	AchievementType_FusionCombo,
	AchievementType_ChainAttack,
	AchievementType_ButtonChallenge,
	AchievementType_Help,
	AchievementType_Potion,
	AchievementType_Avoid,
	AchievementType_Guard,
	AchievementType_BladeChange,
	AchievementType_Recover,
	AchievementType_BackAttack,
	AchievementType_Overkill,
};

enum EnemyBookType : uint8
{
	EnemyBookType_InBattle,
	EnemyBookType_BossTime,
	EnemyBookType_DefeatEnemy,
	EnemyBookType_DeadPlayer,
};

enum HateType : uint8
{
	HateType_Normal,
	HateType_Arts,
	HateType_COUNT,
};

enum OCGAddTimeType : uint8
{
	OCGAddTimeType_ElementalComboStage1,
	OCGAddTimeType_ElementalComboStage2,
	OCGAddTimeType_ElementalComboStage3,
	OCGAddTimeType_Break,
	OCGAddTimeType_Down,
	OCGAddTimeType_Rising,
	OCGAddTimeType_Smash,
	OCGAddTimeType_UniteCombo2Stages,
	OCGAddTimeType_UniteCombo3Stages,
	OCGAddTimeType_UniteCombo4Stages,
	OCGAddTimeType_UniteCombo5Stages,
	OCGAddTimeType_UniteCombo6Stages,
	OCGAddTimeType_UniteCombo7Stages,
};

enum BattleChallengeScoreType : uint8
{
	BattleChallengeScoreType_None = 0,
	BattleChallengeScoreType_Break = 1,
	BattleChallengeScoreType_Down = 2,
	BattleChallengeScoreType_Rising = 3,
	BattleChallengeScoreType_Smash = 4,
	BattleChallengeScoreType_ElementalComboStage1 = 5,
	BattleChallengeScoreType_ElementalComboStage2 = 6,
	BattleChallengeScoreType_ElementalComboStage3 = 7,
	BattleChallengeScoreType_DeadFightCombo = 8,
	BattleChallengeScoreType_DeadElementalCombo = 9,
	BattleChallengeScoreType_DeadUniteCombo = 10,
	BattleChallengeScoreType_DeadChainAttack = 11,
	BattleChallengeScoreType_Potion = 12,
};

MM_NAMESPACE_END()
