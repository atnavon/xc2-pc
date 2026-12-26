#pragma once

#include "btl.h"

#include "ArtsPaletteData.h"
#include "CharacterParameter.h"

MM_NAMESPACE(btl)

enum EnemyParameterFlag : uint8
{
	EnemyParameterFlag_Angry,
	EnemyParameterFlag_ElementalAwake,
	EnemyParameterFlag_StartHate,
	EnemyParameterFlag_EatTarget,
	EnemyParameterFlag_Child,
	EnemyParameterFlag_InvalidHikariSpAttack,
	EnemyParameterFlag_AlwaysAwakening,
	EnemyParameterFlag_InvalidTarget,
	EnemyParameterFlag_InvalidWarp,
	EnemyParameterFlag_LevelDiffDamage,
	EnemyParameterFlag_FallDeadDrop,
	EnemyParameterFlag_LadyTarget,
	EnemyParameterFlag_BattleChallengeTarget,
	EnemyParameterFlag_COUNT,
};

MM_ENUM_BITMAP(EnemyParameterFlag, EnemyParameterFlags);

struct EnemyHateGroupData
{
	bool bDead = false;
	bool bClear = true;
	float Values[btl::HateType_COUNT] = {};
	float DecayRate = 1.0f;
};

class EnemyParameter : public CharacterParameter
{
public:
	EnemyParameter();
	virtual ~EnemyParameter() override;
	virtual void Initialize(GfObjHandle InObjHandle, btl::CharacterParameterHandle InHandle) override;
	virtual void InitializeArtsPalettes() override;
	virtual void InitializeAttack() override;
	virtual bool InitializeEnhance() override;
	virtual void SetResistantAttribute(GfAttribute InAttribute, uint32 InSourceGroupIndex, bool bInEnhance) override;
	virtual void BattleStart() override;
	virtual void BattleEnd() override;
	virtual void BattleEndInitialize() override;
	virtual void PreUpdate(const fw::UpdateInfo& InUpdateInfo) override;
	virtual void Update(const fw::UpdateInfo& InUpdateInfo, bool bInHateDecay) override;
	virtual void PostUpdate(const fw::UpdateInfo& InUpdateInfo) override;
	virtual void UpdateBuddy() override;
	virtual void UpdateLadyTarget() override;
	virtual int32 ApplyStatusEnhanceAndDifficulty(int32 InValue, btl::EnhanceType InMulType, btl::EnhanceType InAddType) const override;
	virtual void SetupBGM() override;
	virtual bool SetAngry(bool bInEnable, float InDuration = -1.0f) override;
	virtual void UseAngryArts() override;
	virtual void EndElementalAwake() override;
	virtual float GetElementalAwakeAttackRate() const override;
	virtual float GetElementalAwakeRecastRate() const override;
	virtual float GetElementalAwakeReduceElementalComboFrame() const override;
	virtual GfAttribute GetAttribute() const override;
	virtual uint32 GetWeaponId(uint32 InBladeSlot) const override;
	virtual btl::ArtsPaletteData& GetArtsPalette(uint32 InIndex) override;
	virtual uint32 GetArtsPaletteCount() override;
	virtual uint32 GetHateGroupIndex() override;
	virtual void AddHate(uint32 InGroupIndex, btl::HateType InType, float InValue) override;
	virtual void MulHate(uint32 InGroupIndex, btl::HateType InType, float InRate) override;
	virtual void ResetHate(uint32 InGroupIndex, bool bInResetStart) override;
	virtual void SetOverwriteAttribute(GfAttribute InAttribute) override;
	virtual bool IsEnemyParameter() const override;
	virtual bool IsInvalidTarget() const override;
	virtual bool IsInvalidWarp() const override;
	virtual bool IsLadyTarget() override;
	virtual bool IsEnableLevelDiffDamage() const override;
	virtual bool IsAngry() const override;
	virtual bool IsAngryArts() const override;
	virtual bool IsElementalAwake() const override;
	virtual bool IsBoss() const override;
	virtual bool IsNamed() const override;
	virtual bool IsBossOrNamed() const override;
	virtual bool IsEatTarget() const override;
	virtual bool IsFallDeadDrop() const override;
	virtual uint32 GetDeadSeIndex() const override;
	virtual uint32 GetEatCount() const override;
	virtual void IncEatCount() override;
	virtual bool IsChild() const override;
	virtual bool IsAlwaysAwakening() const override;
	virtual bool IsInvalidHikariSpAttack() const override;
	virtual bool IsBattleChallengeTarget() const override;
	virtual void SetBuddy(GfObjHandle InObjHandle, bool bInDummy) override;
	virtual uint32 GetChallengeScore() const override;
	virtual uint32 GetChallengeEtherCube() const override;
	virtual uint32 GetBgmConditionId() override;
	void UpdateHate(const fw::UpdateInfo& InUpdateInfo, bool bInHateDecay);
	void CheckChangeAttribute();
	void SetupElementalAwakeParam();
	void ResistantAttributeHateProc(uint32 InGroupIndex);

private:
	const GfEnemyData* EnemyData = nullptr;
	btl::ArtsPaletteData ArtsPaletteData;
	btl::EnemyParameterFlags EnemyFlags;
	uint16 AngryAuraId = 0;
	uint8 AngryArtsCount = 0;
	uint8 EatCount = 0;
	uint8 DeadSeIndex = 0;
	uint8 ElementalAwakeId = 0;
	uint8 ElementalAwakeResistantAttributeCount = 0;
	float ElementalAwakeAttackRate = 1.0f;
	float ElementalAwakeRecastRate = 1.0f;
	float ElementalAwakeReduceElementalComboFrame = 0.0f;
	float AngryRemaining = 0.0f;
	float AngryNoBattleElapsed = 0.0f;
	float HateChangeRemaining = 0.0f;
	GfAttribute OverwriteAttribute = GfAttribute_COUNT;
	GfAttribute PrevAttribute = GfAttribute_COUNT;
	GfAttribute AngryAttribute = GfAttribute_COUNT;
	uint16 ChallengeScore = 0;
	uint16 ChallengeEtherCube = 0;
	uint16 SpecialBgmConditionId = 0;
	uint32 HateGroupIndex = NO_INDEX;
	uint32 LadyTargetGroupIndex = NO_INDEX;
	btl::EnemyHateGroupData HateGroups[btl::PLAYER_GROUP_MAX];
};

MM_NAMESPACE_END()
