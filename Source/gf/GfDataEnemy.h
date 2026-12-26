#pragma once

#include "gf.h"

MM_NAMESPACE(gf)

class GfDataEnemy : public mm::NoInstance
{
public:
	static void SetupEnemyData(GfEnemyData& InEnemyData, uint32 InArrangeId, uint32 InLevel);
	static void SetupGameParamForLevel(GfEnemyData& InEnemyData, uint32 InLevel);
	static uint32 GetResourceIdByArrangeId(uint32 InArrangeId);
	static uint32 GetBladeId(uint32 InArrangeId);
	static uint32 GetEquipBladeId(uint32 InArrangeId);
	static uint32 GetWeaponTypeId(uint32 InArrangeId);
	static bool GetEnhance(mm::InlineVector<uint16, 64>& OutEnhanceIds, uint32 InArrangeId);
	static float GetEnhanceValue(uint32 InArrangeId, float InBaseValue, uint32 InMulEffectId, uint32 InAddEffectId);
	static bool GetWeaponResourceName(mm::Str128& OutName, uint32 InArrangeId, uint32 InWeaponTypeId);
	static const char* GetModelResourceName(uint32 InResourceId);
	static const char* GetMotionResourceName(uint32 InResourceId);
	static const char* GetAddMotionResourceName(uint32 InResourceId);
	static const char* GetSoundResourceName(uint32 InResourceId);
	static const char* GetVoice(uint32 InResourceId);
	static const char* GetLoopEffect(uint32 InResourceId);
	static ui::Str GetName(uint32 InArrangeId);
	static GfRace GetRace(uint32 InResourceId);
	static GfFootstepType GetFootstepType(uint32 InResourceId);
	static uint32 GetDefeatCount(uint32 InArrangeId);
	static bool IncreaseDefeatCount(uint32 InArrangeId);
	static uint32 GetBookDefeatCount(const GfGameData& InGameData, uint32 InArrangeId);
	static bool IsExtraPart(uint32 InResourceId, uint32 InIndex);
	static bool IsHideExtraPart(uint32 InResourceId, uint32 InIndex);
	static bool IsBoss(uint32 InArrangeId);
	static bool IsNamed(uint32 InArrangeId);
	static void SetupNamedDefeatCount();
	static void IncreaseNamedDefeatCount();
	static uint32 GetSavedHp(uint32 InArrangeId);
	static void SetSavedHp(uint32 InArrangeId, uint32 InHp);
};

MM_NAMESPACE_END()
