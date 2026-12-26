#pragma once

#include "btl.h"

#include "Effect.h"

#include "gf/GfSingleton.h"

#include "mm/Counter.h"
#include "mm/InlineList.h"

MM_NAMESPACE(btl)

struct EffectInfo
{
	uint32 Index;
	btl::EffectHandle Handle;
};

struct DelayEffectInfo
{
	mm::InlineVector<fw::EffectPack*, 8> EffectPacks;
	GfObjHandle ObjHandle;
	GfObjHandle BuddyObjHandle;
	GfObjHandle TargetObjHandle;
	mm::Str32 EffectName;
	mm::Vec3 Position = mm::Vec3::Zero;
	float Scale = 1.0f;
	float Interval = 0.0f;
	float Remaining = 0.0f;
	btl::AttackHandle AttackHandle;
	btl::ArtsSlotData ArtsSlot;
	uint8 ArtsTimingIndex = 0;
	uint8 SpawnCount = 0;
	uint8 SpawnIndex = 0;
	uint8 EffectCount = 0;
};

class EffectManager : public GfSingleton<btl::EffectManager>
{
public:
	static void Update(const fw::UpdateInfo& InUpdateInfo);
	static void NotifyMapChange();
	static void AddCircleDamageBonus(btl::CharacterHandle InCharacterHandle, uint32 InBonus);
	static float GetCircleDamageBonusRate(btl::CharacterHandle InCharacterHandle);
	static void CreateBullet(const btl::ArtsSlotData& InArtsSlot, const btl::ArtsData& InArtsData, uint32 InTimingIndex, btl::AttackHandle InAttackHandle, GfAttribute InAttribute, GfObjHandle InObjHandle, GfObjHandle InTargetObjHandle, const mm::Vec3& InPosition, const mm::Vec3& InDirection, bool bInMainTargetFirst, bool bInFirst);
	static void CreateCircleEffect(uint32 InCircleId, GfObjHandle InObjHandle);
	static btl::EffectHandle CreateEffect(uint32 InUniqueId);
	static void RegisterCreateEffect(const mm::InlineVector<fw::EffectPack*, 8>& InEffectPacks, const char* InEffectName, const mm::Vec3& InPosition, float InScale, float InInterval, uint32 InSpawnCount, uint32 InEffectCount, GfObjHandle InObjHandle, GfObjHandle InBuddyObjHandle, GfObjHandle InTargetObjHandle, const btl::ArtsSlotData& InArtsSlot, uint32 InTimingIndex, btl::AttackHandle InAttackHandle);
	static btl::Effect* GetEffect(btl::EffectHandle InHandle);
	static bool IsExistCharacterHitEffect(GfObjHandle InObjHandle);

	EffectManager();
	virtual ~EffectManager() override;

private:
	static constexpr uint32 DELAY_EFFECT_MAX = 30;

	mm::FixedCounter<uint32, 1, UINT32_MAX> HandleCounter;
	btl::Effect Effects[btl::CHARACTER_MAX];
	mm::InlineList<btl::EffectInfo, btl::CHARACTER_MAX> ActiveEffects;
	mm::InlineList<btl::DelayEffectInfo, DELAY_EFFECT_MAX> DelayEffects;
	uint16 CircleDamageBonusRates[btl::CHARACTER_MAX] = {};
	bool bCircleDamageBonus = false;
};

MM_NAMESPACE_END()
