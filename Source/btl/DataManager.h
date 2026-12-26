#pragma once

#include "btl.h"

#include "ArtsData.h"
#include "GroupData.h"
#include "PlayerParameter.h"

#include "gf/GfSingleton.h"

#include "mm/InlineVector.h"

MM_NAMESPACE(btl)

struct EnemyGroupInfo
{
	GfObjHandle DriverObjHandle;
	GfObjHandle BladeObjHandle;
	bool bReleaseDriver = false;
	bool bReleaseBlade = false;
};

struct PouchSlotBuffData
{
	uint16 PouchBuffSetId = 0;
	uint8 DriverFavorite = 0;
	uint8 BladeFavorite = 0;
};

struct PouchBuffData
{
	float Params[btl::PouchBuffType_COUNT] = {};
	float TimingElapsed = 0.0f;
	btl::PouchSlotBuffData Slots[GF_DRIVER_POUCH_MAX] = {};
	bool bTiming = false;
};

class DataManager : public GfSingleton<btl::DataManager>
{
public:
	static void PreUpdate(const fw::UpdateInfo& InUpdateInfo);
	static void Update(const fw::UpdateInfo& InUpdateInfo);
	static void PostUpdate(const fw::UpdateInfo& InUpdateInfo);
	static void NotifyMapChange();
	static void InitializeComboRequestUI();
	static btl::CharacterParameterHandle RegisterCharacterParameter(GfObjHandle InObjHandle);
	static void UnregisterCharacterParameter(btl::CharacterParameterHandle InHandle);
	static btl::CharacterParameter* GetCharacterParameter(btl::CharacterParameterHandle InHandle);
	static btl::CharacterParameter* GetCharacterParameter(GfObjHandle InObjHandle);
	static const btl::ArtsData& GetArtsData(btl::ArtsDataType InType, uint32 InId);
	static btl::ArtsData* GetCacheArtsData(btl::ArtsDataType InType, uint32 InId);
	static btl::ArtsData* GetCacheWriteData(btl::ArtsDataType InType, uint32 InId);
	static void UpdateCacheAge(btl::ArtsDataType InType, const btl::ArtsData* InNewData);
	static void ClearArtsCache();
	static bool GetEnhanceData(uint32 InEnhanceId, btl::Enhance& OutEffect, bool bInAdd);
	static void SetupItemPouchEffect();
	static void UpdatePouchBuff(float InDeltaFrame);
	static bool IsPouchBuffTiming(uint32 InGroupIndex);
	static float GetPouchBuffParam(btl::PouchBuffType InType, uint32 InGroupIndex);
	static uint32 RegisterEnemyGroup(GfObjHandle InDriverObjHandle, GfObjHandle InBladeObjHandle);
	static void ReleaseEnemyGroup(GfObjHandle InObjHandle);
	static void SetPartyGauge(uint32 InValue, bool bInCombatGain = false);
	static void AddPartyGauge(float InValue, uint32 InGroupIndex = NO_INDEX, bool bInCombatGain = false);
	static void FluctuatePartyGauge(btl::PartyGaugeFluctuateType InFluctuateType, uint32 InGroupIndex = NO_INDEX);
	static void UpdatePartyGauge(float InDeltaFrame);
	static uint32 GetPartyGauge();
	static void SetElementalEffect(btl::ElementalEffectType InElementalEffectType, btl::CharacterHandle InCharacterHandle);
	static void SetSpecialEffect(btl::SpecialEffectType InType, bool bInEnable);
	static bool IsSpecialEffect(btl::SpecialEffectType InType);
	static void SetKizunaStage(uint32 InStage, bool bInBuddyOnly);
	static void RequestFinishCoolTime();
	static void RequestPermit(uint32 InGroupIndex, GfObjHandle InTargetObjHandle);
	static void ResetRequestPermit(uint32 InGroupIndex);
	static bool IsExistRequestPermit();
	static btl::GroupData& GetGroup(uint32 InIndex);
	static uint32 GetEnemyGroupIndex(GfObjHandle InObjHandle);
	static uint32 GetPermitGroupIndex();
	static GfObjHandle GetPermitTargetObjHandle();
	static uint32 GetPermitElementalComboId();
	static uint32 GetPermitElementalComboStage();
	static btl::ElementalEffectType GetElementalEffectType();

	DataManager();
	virtual ~DataManager() override;

private:
	static constexpr uint32 ARTS_CACHE_DRIVER_MAX = 100;
	static constexpr uint32 ARTS_CACHE_BLADE_MAX = 45;
	static constexpr uint32 ARTS_CACHE_ENEMY_MAX = 30;
	static constexpr uint32 ARTS_CACHE_SP_ATTACK_MAX = 30;

	uint8 PlayerArtsPaletteCheckRoundRobin = 0;
	bool bFinishCoolTime = false;
	bool bPermitReset = false;
	bool bChainAttackPartyGauge = false;
	float ArtsCacheClearTime = 0.0f;
	float PartyGaugeFraction = 0.0f;
	float PartyGaugeDecayElapsedFrame = 0.0f;
	float HateDecayElapsed = 0.0;
	GfObjHandle PermitObjHandle;
	GfObjHandle PermitTargetObjHandle;
	uint8 PermitGroupIndex = NO_INDEX;
	uint8 PermitElementalComboId = 0;
	uint8 PermitElementalComboStage = 0;
	btl::ElementalEffectType ElementalEffectType = btl::ElementalEffectType_None;
	mm::Ref<GfMenuCallContext> ElementalComboRequestCallContext;
	bool bSpecialEffects[btl::SpecialEffectType_COUNT] = {};
	btl::PlayerParameter PlayerParameters[GF_PARTY_ACTIVE_MAX + GF_DRIVER_BLADE_SLOT_MAX_WITH_RULE * GF_PARTY_ACTIVE_MAX];
	btl::EnemyParameter* EnemyParameters[btl::ENEMY_CHARACTER_END - btl::ENEMY_CHARACTER_START + 1] = {};
	btl::GroupData Groups[btl::GROUP_MAX];
	btl::EnemyGroupInfo EnemyGroups[btl::ENEMY_GROUP_MAX];
	btl::PouchBuffData PouchBuffs[btl::PLAYER_GROUP_MAX];
	mm::InlineVector<uint8, ARTS_CACHE_DRIVER_MAX> DriverArtsCacheIndices;
	btl::ArtsData DriverArtsCache[ARTS_CACHE_DRIVER_MAX];
	mm::InlineVector<uint8, ARTS_CACHE_BLADE_MAX> BladeArtsCacheIndices;
	btl::ArtsData BladeArtsCache[ARTS_CACHE_BLADE_MAX];
	mm::InlineVector<uint8, ARTS_CACHE_ENEMY_MAX> EnemyArtsCacheIndices;
	btl::ArtsData EnemyArtsCache[ARTS_CACHE_ENEMY_MAX];
	mm::InlineVector<uint8, ARTS_CACHE_SP_ATTACK_MAX> BladeSpAttackCacheIndices;
	btl::ArtsData BladeSpAttackCache[ARTS_CACHE_SP_ATTACK_MAX];
};

MM_NAMESPACE_END()
