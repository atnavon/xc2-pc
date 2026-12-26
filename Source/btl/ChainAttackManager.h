#pragma once

#include "btl.h"

#include "gf/GfSingleton.h"

#include "mm/InlineQueue.h"
#include "mm/InlineVector.h"

MM_NAMESPACE(btl)

enum ChainAttackFlag : uint8
{
	ChainAttackFlag_Attack,
	ChainAttackFlag_Dead,
	ChainAttackFlag_FullBurst,
	ChainAttackFlag_CameraChange,
	ChainAttackFlag_Narrator,
	ChainAttackFlag_BladeChange,
	ChainAttackFlag_Status,
	ChainAttackFlag_Extend,
	ChainAttackFlag_Setup,
	ChainAttackFlag_Result,
	ChainAttackFlag_Overkill,
	ChainAttackFlag_COUNT,
};

MM_ENUM_BITMAP(ChainAttackFlag, ChainAttackFlags);

struct ChainAttackGroupBlade
{
	float Recast = 0.0f;
	uint16 Id = 0;
	uint8 Slot = NO_INDEX;
};

struct ChainAttackGroup
{
	btl::ChainAttackGroupBlade Blades[GF_DRIVER_BLADE_SLOT_MAX];
	uint8 ArtsLevel = 1;
	uint8 ActiveBladeIndex = 0;
	bool bDummyBlade = false;
};

struct ChainAttackInitialGroupState
{
	mm::Vec3 DriverPosition = mm::Vec3::Zero;
	mm::Vec3 BladePosition = mm::Vec3::Zero;
	mm::Vec3 DriverDirection = mm::Vec3::Zero;
	mm::Vec3 BladeDirection = mm::Vec3::Zero;
	bool bInsideBattleLock = false;
};

struct ChainAttackDropData
{
	GfObjHandle ObjHandle;
	mm::Vec3 Position = mm::Vec3::Zero;
	float Rotation = 0.0f;
	float Angle = MM_PI;
	uint32 ParamIndex = 0;
	uint32 Gold = 0;
	uint32 GoldCount = 0;
	uint32 EtherCube = 0;
	uint32 EtherCubeCount = 0;
	mm::InlineQueue<uint32, 20> ItemIds;
	mm::InlineQueue<uint32, 12> HealPotionLevels;
};

class ChainAttackManager : public GfSingleton<btl::ChainAttackManager>
{
public:
	static void PreUpdate(const fw::UpdateInfo& InUpdateInfo);
	static void Update(const fw::UpdateInfo& InUpdateInfo);
	static void Start(GfObjHandle InTargetObjHandle);
	static void Reset(uint32 InState);
	static void ElementalBurst(GfAttribute InAttribute, bool bInSlow);
	static bool StartDirectorProc(const fw::UpdateInfo& InUpdateInfo);
	static void UpdateStartDirectorEffect(uint32 InIndex);
	static void RecoveryKizuna(uint32 InIndex);
	static void ModifyPosition();
	static void ModifyPositionGroup(uint32 InIndex);
	static void ModifyPositionForward(GfObjHandle InDriverObjHandle);
	static void ModifyPositionBackward(GfObjHandle InDriverObjHandle, GfObjHandle InBladeObjHandle);
	static void UpdateDropPos();
	static void DropAllItem();
	static void AddDropData(GfObjHandle InObjHandle, uint32 InGold, uint32 InGoldCount, const uint32* InItemIds, uint32 InItemCount, uint32 InEtherCube, uint32 InEtherCubeCount, uint32 InParamIndex, const mm::Vec3& InPosition, float InRotation, float InAngle);
	static void AddDropHealPotionData(GfObjHandle InObjHandle, uint32 InCount, uint32 InLevelMin, uint32 InLevelMax, uint32 InParamIndex, const mm::Vec3& InPosition, float InRotation, float InAngle);
	static void SetDead();
	static void AddDamageRate(int32 InRate);
	static void AddCriticalBonus(float InBonus);
	static void AddTotalDamage(uint32 InDamage);
	static void AddOverkillDamage(uint32 InDamage);
	static void PlayNarratorVoice(bool bInForce, uint32 InParam1, uint32 InParam2);
	static void NextRoundButtonChallengeResultProc(bool bInFail);
	static bool IsProc(bool bInNoStartWait);
	static bool IsExit(uint32 InIndex = NO_INDEX);
	static bool IsBladeReady(uint32 InIndex = NO_INDEX);
	static bool IsStatus();
	static bool IsResult();
	static bool IsStartWait();
	static bool IsStopTime();
	static bool IsSelectAction();
	static bool IsStartDirector();
	static bool IsStartDirectorAfterFadeOut();
	static bool IsFullBurst();
	static uint32 GetGroupIndex(uint32 InIndex = NO_INDEX);
	static uint32 GetPartyGauge();
	static uint32 GetArtsLevel(uint32 InGroupIndex);
	static float GetArtsRecast(uint32 InGroupIndex, uint32 InBladeSlot);
	static float GetCriticalBonus();
	static float GetDamageRate();
	static float GetBonusRate(GfObjHandle InObjHandle);
	static uint32 GetTotalDamage();
	static uint32 GetBurstCount();
	static uint32 GetOverkillBonus();
	static GfAttribute GetResistantAttribute(uint32 InIndex);
	static uint32 GetResistantAttributeIndex(GfAttribute InAttribute);
	static uint32 GetResistantAttributeCount();
	static GfAttributeBitmap GetBurstAttributeBitmap();
	static GfObjHandle GetTargetObjHandle();
	static GfObjHandle GetDriverObjHandle(uint32 InIndex = NO_INDEX);
	static GfObjHandle GetBladeObjHandle(uint32 InSlot = NO_INDEX, uint32 InIndex = NO_INDEX);
	static btl::ChainAttackGroup& GetGroup(uint32 InIndex = NO_INDEX);

	ChainAttackManager();
	virtual ~ChainAttackManager() override;

private:
	GfObjHandle TargetObjHandle;
	btl::ChainAttackFlags Flags;
	uint8 State = 0;
	uint8 StartDirectorState = 0;
	float TimeoutElapsed = 0.0f;
	float TimeoutRemaining = 0.0f;
	uint8 GroupCount = 0;
	uint8 RoundCount = 0;
	uint8 RoundElementalBurstCount = 0;
	uint8 ElementalBurstCount = 0;
	uint8 ActiveIndex = 0;
	uint8 GroupIndices[btl::PLAYER_GROUP_MAX] = {};
	uint8 GroupBladeAchievBitmaps[btl::PLAYER_GROUP_MAX] = {};
	uint16 DamageRate = btl::CHAIN_ATTACK_BASE_DAMAGE_RATE;
	uint16 PartyGauge = 0;
	uint16 OverkillBonus = 0;
	uint32 OverkillDamage = 0;
	uint32 OverkillStartHp = 0;
	uint32 TotalDamage = 0;
	float StartDirectorElapsedFrame = 0.0f;
	float ElapsedTime = 0.0f;
	float RemainingTime = 0.0f;
	float ResultElapsed = 0.0f;
	float ResultDuration = 0.0f;
	float CriticalBonus = 0.0f;
	GfAttributeBitmap BurstAttributeBitmap;
	fw::EffectHandle GlowEffectHandle;
	fw::EffectHandle StartDirectorEffectHandle;
	fw::EffectHandle StartDirectorMindEyeEffectHandles[btl::PLAYER_GROUP_MAX];
	btl::SlowHandle OverkillSlowHandle;
	btl::SlowHandle ElementalBurstSlowHandle;
	btl::SlowHandle FullBurstSlowHandle;
	btl::ButtonChallengeHandle NextRoundButtonChallengeHandle;
	mm::Ref<GfMenuCallContext> StartDirectorCallContext;
	mm::Ref<GfMenuCallContext> StatusCallContext;
	mm::Ref<GfMenuCallContext> OverkillCallContext;
	mm::Ref<GfGimmickCamera> FullBurstCamera;
	mm::Ref<GfMenuCallContext> FullBurstCallContext;
	mm::Ref<GfGimmickCamera> StartDirectorCamera;
	GfChainAttack* ChainAttack = nullptr;
	btl::ChainAttackGroup Groups[btl::PLAYER_GROUP_MAX];
	btl::ChainAttackInitialGroupState InitialGroupStates[btl::PLAYER_GROUP_MAX];
	mm::InlineVector<GfAttribute, GfAttribute_COUNT> ResistantAttributeOrder;
	mm::InlineVector<btl::ChainAttackDropData, 32> DropData;
};

MM_NAMESPACE_END()
