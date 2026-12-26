#pragma once

#include "btl.h"

#include "mm/InlineArray.h"
#include "mm/InlineBitmap.h"

MM_NAMESPACE(btl)

static constexpr uint32 ELEM_COMBO_ATTACK_MAX = 20;
static constexpr uint32 ELEM_COMBO_STAGE_MAX = 3;

struct ElementalComboElementData
{
	uint32 Value = 0;
	uint32 AttackDamage = 0;
	float Ratio = 0.0f;
	float DelayRemainingFrame = 0.0f;
	GfAttribute Attribute = GfAttribute_None;
	uint8 ComboId = 0;
	uint8 ComboStage = btl::ELEM_COMBO_STAGE_MAX;
	uint8 State = 0;
	btl::CharacterHandle SourceCharacterHandle;
	btl::AttackHandle AttackHandles[btl::ELEM_COMBO_ATTACK_MAX];
	uint32 AttackDamageMax[btl::ELEM_COMBO_ATTACK_MAX] = {};
};

struct ElementalComboStageTiming
{
	uint16 HitFrame = 0;
	uint8 DamageRate = 0;
	bool bReaction = false;
};

struct ElementalComboStageData
{
	uint8 ComboId = 0;
	GfAttribute Attribute = GfAttribute_None;
	btl::ReactionType ReactionType = btl::ReactionType_None;
	uint8 ReactionLevel = 0;
	uint8 TimingIndex = 0;
	uint8 TimingCount = 0;
	bool bSuspend = false;
	uint16 TotalTimingDamageRate = 0;
	uint16 IntervalFrame = 0;
	uint32 AttackDamage = 0;
	uint32 CarryDamage = 0;
	float TimingDamage = 0.0f;
	float DamageRate = 1.0f;
	float IntervalDamage = 0.0f;
	float IntervalElapsedFrame = 0.0f;
	float ElapsedFrame = 0.0f;
	float TimeRemainingFrame = 0.0f;
	float TimeDurationFrame = 0.0f;
	float TimeRemainingRatio = 0.0f;
	float TimeRemainingSpeed = 1.0f;
	float EndDelayElapsedFrame = 0.0f;
	btl::CharacterHandle SourceCharacterHandle;
	fw::EffectHandle EffectHandle;
	btl::ElementalComboStageTiming Timings[btl::ATTACK_TIMING_MAX];
	mm::InlineBitmap<btl::CHARACTER_MAX> DamageCharacterBitmap;
};

struct ElementalComboBallEffectData
{
	mm::Vec3 Position = mm::Vec3::Zero;
	mm::Vec3 Axis = mm::Vec3::Zero;
	float Angle = 0.0f;
	float Distance = 0.0f;
	float Slope = 0.0f;
	float Speed = 0.0f;
	float Scale = 0.0f;
	fw::EffectHandle Handle;
	bool bDestroy = false;
};

class ElementalComboManager
{
public:
	explicit ElementalComboManager(btl::Character* InCharacter);
	~ElementalComboManager();
	void Initialize(GfObjHandle InObjHandle);
	void Reset(bool bInOutOfBattle);
	void ResetElement(GfAttribute InAttribute = GfAttribute_COUNT);
	void ResetComboData();
	void Update(float InDeltaFrame);
	void UpdateElement(GfAttribute InAttribute, float InDeltaFrame);
	void UpdateStage(float InDeltaFrame);
	void UpdateElementalEffect(float InDeltaFrame);
	void CreateBallEffect(GfAttribute InAttribute);
	void UpdateBallEffect(GfAttribute InAttribute, float InDeltaFrame);
	void DestroyBallEffect(GfAttribute InAttribute = GfAttribute_COUNT);
	void CreateBreakEffect(GfAttribute InAttribute);
	void SetPauseBallMove(bool bInEnable);
	void MulTimeRemainingSpeed(float InRate);
	void AddElement(btl::CharacterHandle InSourceCharacterHandle, GfAttribute InAttribute, uint32 InAddValue, btl::AttackHandle InAttackHandle, uint32 InAdvanceStage);
	uint32 ResistantAttributeBreakDamage(GfAttribute InAttribute, btl::Character* InSourceCharacter, bool bInWeakDamage, bool bInFullBurst);
	void Advance(btl::CharacterHandle InSourceCharacterHandle, GfAttribute InAttribute, btl::AttackHandle InAttackHandle, bool bInAllRoute);
	void Rub(const btl::ElementalComboManager& InSource, float InRate);
	void ApplyBonus(uint32 InComboId, int32 InDamageBonus, int32 InTimeBonus);
	void DamageProc(uint32 InStage, float InDamage, float InRate, bool bInReaction, bool bInInterval);
	void SetElementalValue(GfAttribute InAttribute, uint32 InValue);
	bool IsFullElementalValue(GfAttribute InAttribute = GfAttribute_COUNT) const;
	bool IsEnableStart() const;
	bool IsEnableCombo(GfAttribute InAttribute, uint32 InStage, bool bInActive, bool bInAllRoute) const;
	uint32 GetComboId(bool bInActive) const;
	uint32 GetNextComboId(GfAttribute InAttribute, bool bInActive, bool bInAllRoute) const;
	uint32 GetStage() const;
	uint32 GetAdvanceComboId() const;
	uint32 GetResistantAttributeDamage(GfAttribute InAttribute) const;
	float GetRemainingTimeRatio() const;
	bool IsSuspend() const;

private:
	btl::Character* Character = nullptr;
	GfObjHandle ObjHandle;
	uint8 ElementValueMax = 0;
	uint8 AdvanceComboId = 0;
	uint8 ActiveStage = 0;
	uint8 RimBloomStage = 0;
	GfAttribute ElementalEffectAttribute = GfAttribute_None;
	bool bOutOfBattle = false;
	bool bPauseBallMove = false;
	float NoComboRemainingFrame = 0.0f;
	float BallScale = 0.0f;
	float ElementalEffectDelayRemaining = 0.0f;
	mm::InlineArray<btl::ElementalComboElementData, GfAttribute_COUNT - 1> Elements;
	mm::InlineArray<btl::ElementalComboStageData, btl::ELEM_COMBO_STAGE_MAX> Stages;
	mm::InlineArray<btl::ElementalComboBallEffectData, GfAttribute_COUNT - 1> BallEffects;
	mm::InlineArray<uint8, GfAttribute_COUNT - 1> ResistantAttributeDamage;
};

MM_NAMESPACE_END()
