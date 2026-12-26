#pragma once

#include "btl.h"

#include "gf/GfSingleton.h"

MM_NAMESPACE(btl)

struct HateRingEnemyData
{
	GfObjHandle ObjHandle;
	uint32 HateGroupIndex = NO_INDEX;
	fw::EffectHandle ArrowEffectHandle;
	fw::EffectHandle ArcEffectHandle;
	float ArrowElapsedFrame = 0.0f;
	mm::Vec3 ArrowPosition = mm::Vec3::Zero;
};

struct HateRingPlayerGroupData
{
	mm::Vec3 Position = mm::Vec3::Zero;
	uint32 HateEnemyCount = 0;
	fw::EffectHandle RingEffectHandle;
};

class HateRingManager : public GfSingleton<btl::HateRingManager>
{
public:
	static void Update(const fw::UpdateInfo& InUpdateInfo);
	static void UpdatePlayerGroup(uint32 InGroupIndex, const mm::Vec3& InPosition, const mm::Vec3& InDirection);
	static void UpdateEnemy(btl::CharacterHandle InCharacterHandle, GfObjHandle InObjHandle, uint32 InHateGroupIndex);
	static void UpdateArrow(btl::HateRingEnemyData& InEnemyData, float InDeltaTime);
	static void Reset(btl::HateRingEnemyData& InEnemyData);
	static void CreateArrowEffect(btl::HateRingEnemyData& InEnemyData);
	static void DestroyArrowEffect(btl::HateRingEnemyData& InEnemyData);
	static void UpdateArrowEffect(btl::HateRingEnemyData& InEnemyData, const mm::Vec3& InPosition);
	static void CreateArcEffect(btl::HateRingEnemyData& InEnemyData);
	static void DestroyArcEffect(btl::HateRingEnemyData& InEnemyData);
	static void UpdateArcEffect(btl::HateRingEnemyData& InEnemyData);
	static void CreateRingEffect(btl::HateRingPlayerGroupData& InPlayerGroupData);
	static void DestroyRingEffect(btl::HateRingPlayerGroupData& InPlayerGroupData);
	static void UpdateRingEffect(btl::HateRingPlayerGroupData& InPlayerGroupData);
	static GfObjHandle GetHateTargetObjHandle(btl::CharacterHandle InCharacterHandle);
	static uint32 GetHateEnemyCount(uint32 InGroupIndex);

	HateRingManager();
	virtual ~HateRingManager() override;

private:
	btl::HateRingEnemyData Enemies[btl::CHARACTER_MAX];
	btl::HateRingPlayerGroupData PlayerGroups[btl::PLAYER_GROUP_MAX];
};

MM_NAMESPACE_END()
