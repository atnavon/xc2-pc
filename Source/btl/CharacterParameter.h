#pragma once

#include "btl.h"

#include "ArtsData.h"

#include "gf/GfObjCommon.h"

#include "mm/InlineBitmap.h"

MM_NAMESPACE(btl)

enum CharacterParameterFlag : uint8
{
	CharacterParameterFlag_Active,
	CharacterParameterFlag_Battle,
	CharacterParameterFlag_Blade,
	CharacterParameterFlag_ProgressCoolTime,
	CharacterParameterFlag_LowHp,
	CharacterParameterFlag_LowHpVoice,
	CharacterParameterFlag_DummyBuddy,
	CharacterParameterFlag_Debuff,
	CharacterParameterFlag_SkipArtsAdditionalEnhance,
	CharacterParameterFlag_SelfFightCombo,
	CharacterParameterFlag_AutoAttackArts,
	CharacterParameterFlag_Dummy,
	CharacterParameterFlag_EnhanceInit,
	CharacterParameterFlag_Forward,
	CharacterParameterFlag_AttackInit,
	CharacterParameterFlag_COUNT,
};

MM_ENUM_BITMAP(CharacterParameterFlag, CharacterParameterFlags);

struct FightComboData
{
	btl::FightComboType Type = btl::FightComboType_None;
	btl::CharacterHandle AttackerHandle;
	btl::AttackHandle AttackHandle;
	float Duration = 0.0f;
	float Remaining = 0.0f;
	float ExtendMax = 0.0f;
	float Slow = 0.0f;
	uint32 DamageBonus = 0;
};

struct BuffData
{
	btl::BuffType Id = btl::BuffType_None;
	btl::CharacterHandle SourceCharacterHandle;
	uint16 Interval = 0;
	float RemainingFrame = 0.0f;
	float Value = 0.0f;
};

struct SpecialEnhanceData
{
	float Rate = 0.0f;
	uint32 Value = 0;
};

struct AdditionalEnhanceData
{
	uint32 EnhanceId = 0;
	btl::Enhance Enhance;
};

class CharacterParameter
{
public:
	CharacterParameter();
	virtual ~CharacterParameter();
	virtual void Reset();
	virtual void Initialize(GfObjHandle InObjHandle, btl::CharacterParameterHandle InHandle);
	virtual void InitializeArtsPalettes() = 0;
	virtual void InitializeAttack();
	virtual bool InitializeEnhance();
	virtual void ResetRecast();
	virtual void SetResistantAttribute(GfAttribute InAttribute, uint32 InSourceGroupIndex, bool bInEnhance);
	virtual void BattleStart();
	virtual void BattleEnd();
	virtual void BattleEndInitialize();
	virtual void PreUpdate(const fw::UpdateInfo& InUpdateInfo);
	virtual void Update(const fw::UpdateInfo& InUpdateInfo, bool bInHateDecay);
	virtual void PostUpdate(const fw::UpdateInfo& InUpdateInfo);
	virtual void UpdateBuddy();
	virtual void UpdateLadyTarget();
	virtual int32 ApplyStatusEnhance(int32 InValue, btl::EnhanceType InMulType, btl::EnhanceType InAddType) const;
	virtual int32 ApplyStatusEnhanceAndDifficulty(int32 InValue, btl::EnhanceType InMulType, btl::EnhanceType InAddType) const;
	virtual void SetupBGM();
	virtual bool SetAngry(bool bInEnable, float InDuration = -1.0f);
	virtual void UseAngryArts();
	virtual void EndElementalAwake();
	virtual float GetElementalAwakeAttackRate() const;
	virtual float GetElementalAwakeRecastRate() const;
	virtual float GetElementalAwakeReduceElementalComboFrame() const;
	virtual GfAttribute GetAttribute() const;
	virtual GfAttribute GetWeakAttribute() const;
	virtual uint32 GetActiveBladeSlot() const;
	virtual uint32 GetWeaponId(uint32 InBladeSlot) const;
	virtual uint32 GetAccessoryItemId(uint32 InIndex) const;
	virtual uint32 GetIdeaLevel(GfIdea InIdea) const;
	virtual btl::ArtsPaletteData& GetArtsPalette(uint32 InIndex = NO_INDEX) = 0;
	virtual uint32 GetArtsPaletteCount() = 0;
	virtual uint32 GetHateGroupIndex();
	virtual void AddHate(uint32 InGroupIndex, btl::HateType InType, float InValue);
	virtual void MulHate(uint32 InGroupIndex, btl::HateType InType, float InRate);
	virtual void ResetHate(uint32 InGroupIndex, bool bInResetStart);
	virtual void SetOverwriteAttribute(GfAttribute InAttribute);
	virtual void StartMindEye();
	virtual void EndMindEye(bool bInBlow);
	virtual float GetMindEyeArtsSpeedRate() const;
	virtual float GetMindEyeMoveSpeedRate() const;
	virtual float GetMindEyeAttackRate() const;
	virtual float GetMindEyeHateRate() const;
	virtual float GetMindEyeRestRate() const;
	virtual bool IsMindEye() const;
	virtual void SetHanaBusterRebootTimer();
	virtual void ResetHanaBusterRebootTimer();
	virtual bool IsHanaBusterRebootEnd() const;
	virtual bool IsPlayerParameter() const;
	virtual bool IsEnemyParameter() const;
	virtual bool IsInvalidTarget() const;
	virtual bool IsInvalidWarp() const;
	virtual bool IsLadyTarget();
	virtual bool IsEnableLevelDiffDamage() const;
	virtual bool IsAngry() const;
	virtual bool IsAngryArts() const;
	virtual bool IsElementalAwake() const;
	virtual bool IsForward() const;
	virtual bool IsBackward() const;
	virtual bool IsDriver() const;
	virtual bool IsBlade() const;
	virtual bool IsBoss() const;
	virtual bool IsNamed() const;
	virtual bool IsBossOrNamed() const;
	virtual bool IsEatTarget() const;
	virtual bool IsFallDeadDrop() const;
	virtual uint32 GetDeadSeIndex() const;
	virtual uint32 GetEatCount() const;
	virtual void IncEatCount();
	virtual bool IsChild() const;
	virtual bool IsAlwaysAwakening() const;
	virtual bool IsInvalidHikariSpAttack() const;
	virtual bool IsBattleChallengeTarget() const;
	virtual bool IsApplyMapRev() const;
	virtual void SetBuddy(GfObjHandle InObjHandle, bool bInDummy);
	virtual uint32 GetBladeChangePersonality() const;
	virtual uint32 GetChallengeScore() const;
	virtual uint32 GetChallengeEtherCube() const;
	virtual uint32 GetBgmConditionId();
	virtual uint32 CalcDamageArmor(uint32 InDamage);
	void SetActive(bool bInEnable);
	void InitializeArtsPalette(uint32 InBladeSlot);
	void ResetAttackData();
	void ClearResistantAttribute(GfAttribute InAttribute);
	void ClearAllResistantAttribute();
	void SetLimitHp(uint32 InLimitPct);
	void SetArtsEffect(btl::ArtsEffectType InType);
	void SetSuperArmorLevel(uint32 InLevel);
	void SetFightCombo(btl::FightComboType InFightComboType, btl::CharacterHandle InAttackerHandle, btl::AttackHandle InAttackHandle);
	void ClearFightCombo();
	void ExtendFightCombo(float InDuration);
	void UpdateFightCombo(const fw::UpdateInfo& InUpdateInfo);
	bool IsSuspendFightComboTimer() const;
	bool IsProgressCoolTime() const;
	void SetElementalCombo(uint32 InElementalComboId, btl::CharacterHandle InAttackerHandle);
	void ClearElementalCombo();
	bool CheckUniteCombo(btl::CharacterHandle InAttackerHandle, bool bInFromFightCombo);
	void ClearUniteCombo();
	void AddPerfectAvoid(int32 InCount);
	bool UsePerfectAvoid();
	void ClearPerfectAvoid();
	void AddAbsorbDamage(uint32 InDamage);
	void AddEnhance(uint32 InEnhanceId);
	void ResetEnhance(bool bInForce);
	bool GetEnhanceEffect(btl::EnhanceEffect& OutEffect, btl::EnhanceType InType);
	void SetAdditionalEnhance(btl::AdditionalEnhanceType InType, uint32 InEnhanceId);
	bool GetAdditionalEnhanceEffect(btl::EnhanceEffect& OutEffect, btl::EnhanceType InType, btl::EnhanceRateMode* OutResultMode = nullptr) const;
	void SetSkipArtsAdditionalEnhance(bool bInEnable);
	void SetProgressCoolTime(bool bInEnable);
	void ResetSpecialEnhanceRate(bool bInForce);
	void MinSpecialEnhanceRate(btl::SpecialEnhanceType InType, float InRate, uint32 InValue);
	void MaxSpecialEnhanceRate(btl::SpecialEnhanceType InType, float InRate, uint32 InValue);
	void SetSpecialEnhanceRate(btl::SpecialEnhanceType InType, float InRate, uint32 InValue);
	void AddSpecialEnhanceRate(btl::SpecialEnhanceType InType, float InRate, uint32 InValue);
	float GetSpecialEnhanceRate(btl::SpecialEnhanceType InType, uint32* OutValue = nullptr) const;
	bool IsBuff(btl::BuffType InBuffType) const;
	bool IsBuffInfinite(btl::BuffType InBuffType) const;
	bool IsDebuff() const;
	bool IsDebuffEnable() const;
	void UpdateBuff(const fw::UpdateInfo& InUpdateInfo);
	bool SetBuff(btl::BuffType InBuffType, btl::CharacterHandle InSourceCharacterHandle, const mm::Vec3* InUIPosition, float InValue, float InDuration);
	void ClearBuff(btl::BuffType InBuffType, bool bInExpired, bool bInNotify);
	void ClearAllBuff();
	void CheckDebuff();
	float GetBuffEffect(btl::BuffType InBuffType) const;
	btl::CharacterHandle GetBuffSourceCharacterHandle(btl::BuffType InBuffType) const;
	btl::BuffData* FindBuffData(btl::BuffType InBuffType);
	const btl::BuffData* FindBuffData(btl::BuffType InBuffType) const;
	bool CheckLowHpVoice();
	void SetHp(uint32 InHp) const;
	GfObjHandle GetObjHandle() const;
	GfObjHandle GetBuddyObjHandle() const;
	GfObjHandle GetBuddyObjHandleNoDummy() const;
	btl::Character* GetCharacter() const;
	btl::Character* GetBuddyCharacter() const;
	btl::Character* GetBuddyCharacterNoDummy() const;
	const btl::FightComboData& GetFightCombo() const;
	uint32 GetElementalComboId() const;
	float GetElementalComboElapsed() const;
	float GetClearNamedTime() const;
	uint32 GetUniteComboId() const;
	uint32 GetObjId() const;
	uint32 GetGroupIndex() const;
	btl::GroupData* GetGroup() const;
	uint32 GetFamily() const;
	uint32 GetClassId() const;
	uint32 GetLevel() const;
	uint32 GetStrength() const;
	uint32 GetEther() const;
	uint32 GetDexterity() const;
	uint32 GetAgility() const;
	uint32 GetLuck() const;
	uint32 GetHp() const;
	uint32 GetPhysicalArmor() const;
	uint32 GetEtherArmor() const;
	int32 GetPhysicalResistance() const;
	int32 GetEtherResistance() const;
	uint32 GetCriticalRate() const;
	uint32 GetGuardRate() const;
	uint32 GetMaxHp() const;
	uint32 GetLimitHp() const;
	uint32 GetSuperArmorLevel() const;
	uint32 GetKizunaLinkId() const;
	uint32 GetWeaponType(uint32 InBladeSlot) const;
	uint32 GetWeaponDamage() const;
	uint32 GetWeaponStability() const;
	uint32 GetWeaponEffectType() const;
	uint32 GetWeaponJustRangeMin() const;
	uint32 GetWeaponJustRangeMax() const;
	uint32 GetMaterial() const;
	GfGender GetGender() const;
	GfCharSize GetSize() const;
	uint32 GetAbsorbDamage() const;
	float GetHpRate() const;
	float GetScale() const;
	float GetRadius() const;
	float GetFrontAngle() const;
	float GetChestHeight() const;
	float GetCenterHeight() const;
	float GetCapsuleHeight() const;
	float GetCapsuleRadius() const;
	float GetWalkSpeed() const;
	float GetBackSpeed() const;
	float GetRunSpeed() const;
	float GetBlowRotateSpeed() const;
	float GetKizunaLinkRangeAdd() const;
	mm::Vec3 GetBlowRotateAxis() const;
	btl::ArtsEffectType GetArtsEffect() const;
	btl::ReactionTypeBitmap GetResistReactionBitmap() const;
	btl::ReactionTypeBitmap GetInvalidReactionBitmap() const;
	GfAttributeBitmap GetResistantAttributeBitmap() const;
	bool IsGuardAttackPosition(btl::AttackPosition InAttackPosition) const;
	bool IsActive() const;
	bool IsBattle() const;
	bool IsAutoAttackArts() const;
	bool IsBlowRotate() const;
	bool IsDummyBuddy() const;
	bool IsDummy() const;
	bool IsLimitHp() const;

protected:
	btl::CharacterParameterFlags Flags;
	btl::CharacterParameterHandle Handle;
	btl::CharacterHandle CharacterHandle;
	GfObjHandle ObjHandle;
	GfObjHandle BuddyObjHandle;
	uint32 ObjId = NO_INDEX;
	uint32 GroupIndex = NO_INDEX;
	uint32 BattleId = 0;
	uint32 AbsorbDamage = 0;
	uint16 KizunaLinkId = 0;
	uint8 PerfectAvoidCount = 0;
	uint8 WeaponTypeId = 0;
	uint16 WeaponItemId = 0;
	uint16 AccessoryItemIds[GF_DRIVER_ACCESSORY_MAX] = {};
	uint16 WeaponDamage = 0;
	uint16 KizunaLinkRangeAdd = 0;
	uint8 WeaponStability = 0;
	uint8 WeaponEffectType = 0;
	uint8 WeaponJustRangeMin = 0;
	uint8 WeaponJustRangeMax = 0;
	uint8 Family = 0;
	uint8 Material = 0;
	GfCharSize Size = GfCharSize_S;
	uint8 LimitHpPct = 0;
	uint8 SuperArmorLevel = 0;
	float Scale = 0.0f;
	float Radius = 0.0f;
	float FrontAngle = 0.0f;
	float ChestHeight = 0.0f;
	float CenterHeight = 0.0f;
	float CapsuleHeight = 0.0f;
	float CapsuleRadius = 0.0f;
	float WalkSpeed = 0.0f;
	float BackSpeed = 0.0f;
	float RunSpeed = 0.0f;
	float ElementalComboElapsed = 0.0f;
	float UniteComboElapsed = 0.0f;
	float ClearNamedTime = 0.0f;
	uint8 BlowRotateSpeed = 0;
	uint8 BlowRotateAxisX = 0;
	uint8 BlowRotateAxisY = 0;
	uint8 BlowRotateAxisZ = 0;
	uint8 ElementalComboId = 0;
	uint8 UniteComboId = 0;
	btl::FightComboData FightCombo;
	btl::FightComboData SelfFightCombo;
	btl::ArtsEffectType ArtsEffect = btl::ArtsEffectType_None;
	btl::SpecialEnhanceData SpecialEnhances[btl::SpecialEnhanceType_COUNT];
	btl::AdditionalEnhanceData AdditionalEnhances[btl::AdditionalEnhanceType_COUNT];
	mm::InlineVector<btl::Enhance, 64> EnhanceEffects;
	btl::EnhanceTypeBitmap EnhanceBitmap;
	mm::InlineVector<btl::BuffData, 20> Buffs;
	btl::BuffTypeBitmap BuffBitmap;
	btl::ReactionTypeBitmap ResistReactionBitmap;
	btl::ReactionTypeBitmap InvalidReactionBitmap;
	GfAttributeBitmap ResistantAttributeBitmap;
	btl::AttackPositionBitmap GuardAttackPositionBitmap;
};

MM_NAMESPACE_END()
