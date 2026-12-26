#pragma once

#include "btl.h"

MM_NAMESPACE(btl)

static constexpr uint32 ARTS_HIT_FRAME_INVALID = 1000;

enum ArtsDataType : uint8
{
	ArtsDataType_Driver,
	ArtsDataType_Blade,
	ArtsDataType_Enemy,
	ArtsDataType_SpAttack,
	ArtsDataType_Support,
};

enum ArtsFlag : uint8
{
	ArtsFlag_Art,
	ArtsFlag_Pierce,
	ArtsFlag_FightCombo,
	ArtsFlag_NoRepel,
	ArtsFlag_Shoot,
	ArtsFlag_NoTarget,
	ArtsFlag_NoMove,
	ArtsFlag_AnchorShot,
	ArtsFlag_AnchorShotPowerup,
	ArtsFlag_NoDead,
	ArtsFlag_AttributeSe,
	ArtsFlag_BackAttack,
	ArtsFlag_SelfDestruct,
	ArtsFlag_CallEnemy,
	ArtsFlag_NoCollision,
	ArtsFlag_NoWeapon,
	ArtsFlag_IK,
	ArtsFlag_FutureView,
	ArtsFlag_COUNT,
};

MM_ENUM_BITMAP(ArtsFlag, ArtsFlags);

enum ArtsBladeFlag : uint8
{
	ArtsBladeFlag_Common,
	ArtsBladeFlag_Return,
	ArtsBladeFlag_COUNT,
};

MM_ENUM_BITMAP(ArtsBladeFlag, ArtsBladeFlags);

enum ArtsSpAttackFlag : uint8
{
	ArtsSpAttackFlag_ActMirror,
	ArtsSpAttackFlag_ActMirrorSp,
	ArtsSpAttackFlag_Return,
	ArtsSpAttackFlag_WeaponTransfer,
	ArtsSpAttackFlag_NoPraise,
	ArtsSpAttackFlag_COUNT,
};

MM_ENUM_BITMAP(ArtsSpAttackFlag, ArtsSpAttackFlags);

enum ArtsTargetType : uint8
{
	ArtsTargetType_Range = 0,
	ArtsTargetType_Forward = 1,
	ArtsTargetType_None = 2,
	ArtsTargetType_Party = 3,
	ArtsTargetType_RangeBattle = 4,
	ArtsTargetType_RangeBattleNoMain = 5,
};

enum ArtsRangeType : uint8
{
	ArtsRangeType_None = 0,
	ArtsRangeType_Circle = 1,
	ArtsRangeType_Front = 2,
	ArtsRangeType_Back = 3,
	ArtsRangeType_FrontBack = 4,
	ArtsRangeType_UpDown = 5,
	ArtsRangeType_TargetCircle = 6,
};

enum ArtsEffectType : uint8
{
	ArtsEffectType_None = 0,
	ArtsEffectType_SuperArmor = 1,
	ArtsEffectType_Avoid = 2,
	ArtsEffectType_Guard = 3,
	ArtsEffectType_NoDamageGuard = 4,
	ArtsEffectType_Reflect = 5,
	ArtsEffectType_Blow = 6,
	ArtsEffectType_Rising = 7,
	ArtsEffectType_SelfDown = 8,
	ArtsEffectType_AlwaysBackAttack = 9,
	ArtsEffectType_NoDamage = 10,
	ArtsEffectType_SelfBreak = 11,
	ArtsEffectType_SelfRising = 12,
	ArtsEffectType_EtherResist = 13,
	ArtsEffectType_EtherAffinity = 14,
	ArtsEffectType_DamageAbsorb = 15,
	ArtsEffectType_DamageRelease = 16,
	ArtsEffectType_Absorb = 17,
	ArtsEffectType_GimmickDirection = 18,
};

enum ArtsTimingEffectType : uint8
{
	ArtsTimingEffectType_None,
	ArtsTimingEffectType_Break,
	ArtsTimingEffectType_Down,
	ArtsTimingEffectType_Rising,
	ArtsTimingEffectType_Smash,
	ArtsTimingEffectType_KnockbackLvl1,
	ArtsTimingEffectType_KnockbackLvl2,
	ArtsTimingEffectType_KnockbackLvl3,
	ArtsTimingEffectType_KnockbackLvl4,
	ArtsTimingEffectType_KnockbackLvl5,
	ArtsTimingEffectType_BlowLvl1,
	ArtsTimingEffectType_BlowLvl2,
	ArtsTimingEffectType_BlowLvl3,
	ArtsTimingEffectType_BlowLvl4,
	ArtsTimingEffectType_BlowLvl5,
	ArtsTimingEffectType_FaceAttacker = 15,
	ArtsTimingEffectType_CopyAttribute = 17,
	ArtsTimingEffectType_Escape = 18,
	ArtsTimingEffectType_AngryTarget = 19,
	ArtsTimingEffectType_ElementalComboRub = 20,
	ArtsTimingEffectType_KizunaDownLvl1 = 21,
	ArtsTimingEffectType_KizunaDownLvl2 = 22,
	ArtsTimingEffectType_KizunaDownLvl3 = 23,
	ArtsTimingEffectType_KizunaDownLvl4 = 24,
	ArtsTimingEffectType_KizunaDownLvl5 = 25,
	ArtsTimingEffectType_Summon = 26,
	ArtsTimingEffectType_LevelUp = 27,
	ArtsTimingEffectType_WeaponRightToLeft = 28,
	ArtsTimingEffectType_SelfDestruct = 29,
	ArtsTimingEffectType_ValidAttackRangeDisable = 30,
	ArtsTimingEffectType_ValidAttackRangeEnable = 31,
	ArtsTimingEffectType_ShootBulletDisable = 32,
	ArtsTimingEffectType_ShootBulletEnable = 33,
	ArtsTimingEffectType_ElementalComboMimic = 34,
	ArtsTimingEffectType_RandomAttribute = 35,
	ArtsTimingEffectType_TurnToTarget = 36,
	ArtsTimingEffectType_Angry = 37,
	ArtsTimingEffectType_CircleEffect = 38,
	ArtsTimingEffectType_HideExtMesh = 39,
	ArtsTimingEffectType_SpBenkeiWeapon = 40,
	ArtsTimingEffectType_TurnArea = 41,
	ArtsTimingEffectType_TurnAreaRandom = 42,
	ArtsTimingEffectType_TeleportRandom = 43,
	ArtsTimingEffectType_TeleportReset = 44,
	ArtsTimingEffectType_ElementalComboDurationDown = 45,
	ArtsTimingEffectType_RemoveResistantAttribute = 46,
	ArtsTimingEffectType_DispOff = 47,
	ArtsTimingEffectType_DispOn = 48,
};

enum ArtsBulletEffectPointType : uint8
{
	ArtsBulletEffectPointType_Attack,
	ArtsBulletEffectPointType_Muzzle,
	ArtsBulletEffectPointType_Weapon,
};

enum ArtsRotationAssist : uint8
{
	ArtsRotationAssist_None = 0,
	ArtsRotationAssist_Start = 1,
	ArtsRotationAssist_End = 2,
	ArtsRotationAssist_StartEnd = 3,
};

struct ArtsDataTiming
{
	uint16 HitFrame;
	uint8 DamageIndex;
	uint8 DamageRate;
	btl::ArtsTimingEffectType Reaction;
	uint8 BulletEffectPointIndex;
	uint8 HitDirectorId;
};

class ArtsData : public mm::NoCopy
{
public:
	ArtsData();
	~ArtsData();
	void Initialize(btl::ArtsDataType InType, uint32 InId);
	void Finalize();
	void SetCacheAge(uint8 InAge);
	uint32 GetId() const;
	btl::ArtsDataType GetType() const;
	uint8 GetCacheAge() const;
	GfArtsType GetArtsType() const;
	GfAttribute GetAttribute() const;
	uint32 GetWeaponTypeId() const;
	btl::ArtsRangeType GetRangeType() const;
	btl::ArtsTargetType GetTargetType() const;
	uint32 GetNameId() const;
	btl::FightComboType GetFightCombo() const;
	btl::ReactionType GetReaction() const;
	uint32 GetRadius() const;
	uint32 GetLength() const;
	uint32 GetAttributeAddCount() const;
	btl::ArtsEffectType GetEffect() const;
	uint32 GetSuperArmorLevel() const;
	btl::BuffType GetDebuff() const;
	uint32 GetBulletId() const;
	uint32 GetBulletEffectId() const;
	uint32 GetBulletCount() const;
	uint32 GetBulletAngle() const;
	btl::ArtsBulletEffectPointType GetBulletEffectPointType() const;
	uint32 GetCircleEffectId() const;
	uint32 GetHitEffectId() const;
	uint32 GetIcon() const;
	uint32 GetDistance() const;
	uint32 GetSeIndex() const;
	uint32 GetVoiceDelayFrame() const;
	uint32 GetVoiceIndex() const;
	uint32 GetLoopCount() const;
	uint32 GetStartRecast() const;
	uint32 GetGravityOffStage() const;
	uint32 GetGravityOffFrame() const;
	uint32 GetGravityOnStage() const;
	uint32 GetGravityOnFrame() const;
	uint32 GetIKStartStage() const;
	uint32 GetIKStartFrame() const;
	uint32 GetIKEndStage() const;
	uint32 GetIKEndFrame() const;
	int32 GetHitRev() const;
	int32 GetCriticalRev() const;
	uint32 GetMoveRev() const;
	int32 GetHate() const;
	float GetActSpeed() const;
	uint32 GetActIndex() const;
	uint32 GetDamage(uint32 InLevel) const;
	uint32 GetRecast(uint32 InLevel) const;
	uint32 GetEnhanceId(uint32 InLevel) const;
	bool CheckHealArts(uint32 InLevel) const;
	uint32 GetTotalTimingDamageRate() const;
	uint32 GetLastDamageTimingIndex() const;
	uint32 GetTimingCount() const;
	uint32 GetTimingHitFrame(uint32 InIndex) const;
	uint32 GetTimingDamageIndex(uint32 InIndex) const;
	uint32 GetTimingDamageRate(uint32 InIndex) const;
	uint32 GetTimingHitDirectorId(uint32 InIndex) const;
	btl::ArtsTimingEffectType GetTimingEffect(uint32 InIndex) const;
	uint32 GetTimingBulletEffectPointIndex(uint32 InIndex) const;
	float GetTimingHitWeightRate(uint32 InIndex) const;
	bool IsValid() const;
	bool IsAnchorShot() const;
	bool IsAnchorShotPowerup() const;
	bool IsArt() const;
	bool IsAutoAttack() const;
	bool IsPierce() const;
	bool IsShoot() const;
	bool IsBulletMulti() const;
	bool IsAttributeSe() const;
	bool IsBackAttack() const;
	bool IsSelfDestruct() const;
	bool IsCallEnemy() const;
	bool IsNoMove() const;
	bool IsNoWeapon() const;
	bool IsNoTarget() const;
	bool IsNoCollision() const;
	bool IsNoDead() const;
	bool IsNoRepel() const;
	bool IsAlwaysFightCombo() const;
	bool IsIK() const;
	bool IsFutureView() const;
	bool IsBladeReturn() const;
	uint32 GetDriverId() const;
	uint32 GetBladeDirectorStartFrame() const;
	uint32 GetBladeDirectorEndFrame() const;
	const char* GetBladeDirectorCameraName() const;
	uint32 GetBladeDirectorDynamicsSlow() const;
	uint32 GetBladeDirectorArtsCameraId() const;
	uint32 GetBladeButtonChallengeId() const;
	btl::ButtonChallengeMode GetBladeButtonChallengeMode() const;
	uint32 GetEnemySummonId() const;
	uint32 GetEnemySeIndex() const;
	btl::ArtsRotationAssist GetEnemyRotationAssist() const;
	bool IsSpAttackActMirror() const;
	bool IsSpAttackActMirrorSp() const;
	bool IsSpAttackReturn() const;
	bool IsSpAttackWeaponTransfer() const;
	bool IsSpAttackNoPraise() const;
	uint32 GetSpAttackDriverActIndex() const;
	uint32 GetSpAttackBladeActIndex() const;
	uint32 GetSpAttackTrinityBladeActIndex() const;
	uint32 GetSpAttackDriverArtsId(uint32 InDriverObjId) const;
	uint32 GetSpAttackButtonChallengeId(uint32 InDriverObjId) const;
	btl::ButtonChallengeMode GetSpAttackButtonChallengeMode() const;
	const char* GetSpAttackDirectorCameraName(uint32 InIndex) const;
	uint8 GetSpAttackDirectorCameraFadeFrame() const;
	uint8 GetSpAttackSlowDirectorId() const;
	uint8 GetSpAttackVoId() const;

private:
	uint16 Id;
	uint16 NameId;
	uint16 CaptionId;
	uint16 Icon;
	uint16 TotalTimingDamageRate;
	uint16 Distance;
	uint16 Radius;
	uint16 Length;
	uint8 Type;
	uint8 ArtsType;
	uint8 TargetType;
	uint8 StartRecast;
	uint8 ActIndex;
	uint8 WeaponTypeId;
	uint8 TimingCount;
	uint8 RangeType;
	uint8 Attribute;
	uint8 AttributeAddCount;
	uint8 LoopCount;
	btl::BuffType DebuffType;
	uint8 Effect;
	uint16 BulletId;
	uint16 BulletEffectId;
	uint8 BulletCount;
	uint8 BulletEffectPointType;
	uint8 BulletMulti;
	uint8 BulletAngle;
	uint8 IKStartStage;
	uint8 IKStartFrame;
	uint8 IKEndStage;
	uint8 IKEndFrame;
	uint8 SuperArmorLevel;
	uint8 LastDamageTimingIndex;
	uint8 CircleEffectId;
	uint16 HitEffectId;
	uint16 VoiceDelayFrame;
	uint16 VoiceIndex;
	uint8 SeIndex;
	uint8 GravityOffStage;
	uint8 GravityOnStage;
	uint16 GravityOffFrame;
	uint16 GravityOnFrame;
	btl::ArtsFlags Flags;
	btl::FightComboType FightComboType;
	btl::ReactionType ReactionType;
	int8 Hate;
	int8 HitRev;
	int8 CriticalRev;
	uint8 MoveRev;
	uint8 CacheAge;
	btl::ArtsDataTiming Timings[btl::ATTACK_TIMING_MAX];
	uint16 Damage[btl::ARTS_LEVEL_MAX_WITH_AWAKENING];
	uint16 Recast[btl::ARTS_LEVEL_MAX_WITH_AWAKENING];
	uint16 EnhanceIds[btl::ARTS_LEVEL_MAX_WITH_AWAKENING];
	union
	{
		struct
		{
			uint8 Id;
			float ActSpeed;
			uint8 MoveCancelFrame;
			uint8 Condition;
		} Driver;
		struct
		{
			uint16 SummonId;
			uint16 SeIndex;
			btl::ArtsRotationAssist RotationAssist;
		} Enemy;
		struct
		{
			btl::ArtsBladeFlags Flags;
			const char* DirectorCameraName;
			uint8 DirectorStartFrame;
			uint8 DirectorEndFrame;
			uint16 DirectorDynamicsSlow;
			uint16 DirectorArtsCameraId;
			uint16 ButtonChallengeId;
			btl::ButtonChallengeMode ButtonChallengeMode;
		} Blade;
		struct
		{
			uint8 DriverActIndex;
			uint8 BladeActIndex;
			uint8 TrinityBladeActIndex;
			uint16 ArtsIdRex;
			uint16 ArtsIdNia;
			uint16 ArtsIdSieg;
			uint16 ArtsIdMelef;
			uint16 ButtonChallengeIdRex;
			uint16 ButtonChallengeIdNia;
			uint16 ButtonChallengeIdSieg;
			uint16 ButtonChallengeIdMelef;
			btl::ButtonChallengeMode ButtonChallengeMode;
			const char* DirectorCameraName[3];
			uint8 DirectorCameraFadeFrame;
			uint8 SlowDirectorId;
			uint16 VoId;
			btl::ArtsSpAttackFlags Flags;
		} SpAttack;
	};
};

MM_NAMESPACE_END()
