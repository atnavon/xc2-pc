#pragma once

#include "btl.h"

MM_NAMESPACE(btl)

class Utility : public mm::NoInstance
{
public:
	static GfObjHandle GetControlCharacterHandle();
	static bool IsCameraProc();
	static bool IsSatisfyCondition(btl::ConditionType InType);
	static uint32 GetConditionParameter(btl::ConditionType InType);
	static bool IsBanOperateForField();
	static bool IsBattleStart(GfObjHandle InObjHandle);
	static bool IsTrinityBlade(GfObjHandle InObjHandle);
	static bool IsEnablePreciousDrop();
	static bool IsDummyDriver(GfObjHandle InObjHandle);
	static bool IsDummyBlade(GfObjHandle InObjHandle);
	static bool IsEnableAwakening(btl::CharacterHandle InCharacterHandle);
	static bool IsEnableMindEye(btl::CharacterHandle InCharacterHandle = btl::CharacterHandle());
	static bool IsEnableOCG(btl::CharacterHandle InCharacterHandle = btl::CharacterHandle());
	static bool IsEnableDeadSequence();
	static bool IsEnableEventStart();
	static bool IsEnableEnemyBattle();
	static bool IsBattleAutoHeal();
	static bool IsCharacterAutoHeal(GfObjHandle InObjHandle);
	static bool IsEnableFieldBladeChange();
	static uint32 GetPartyIndex(GfObjHandle InObjHandle);
	static uint32 GetBladeSlot(uint32 InPartyIndex, uint32 InSlotIndex);
	static float GetBladeCoolTime(uint32 InBladeId);
	static uint32 GetKizunaStage(uint32 InGaugeValue, float* OutAlpha);
	static uint32 KizunaStageToId(uint32 InStage);
	static uint32 GetTrustRank(uint32 InBladeId);
	static GfAttribute GetAntiAttribute(GfAttribute InAttribute);
	static GfObjHandle GetLeader();
	static bool GetObjectPosition(GfObjHandle InObjHandle, mm::Vec3& OutPosition);
	static bool GetObjectDirection(GfObjHandle InObjHandle, mm::Vec3& OutDirection, bool bInXZ);
	static bool GetNodePosition(GfObjHandle InObjHandle, const char* InName, mm::Vec3& OutPosition);
	static float CalcAngle(const mm::Vec3& InFrom, const mm::Vec3& InTo, bool bInClosestXZ);
	static float CalcYaw(const mm::Vec3& InDirection);
	static bool CalcDirection(const mm::Vec3& InFrom, const mm::Vec3& InTo, mm::Vec3& OutDirection);
	static bool CalcDirectionXZ(const mm::Vec3& InFrom, const mm::Vec3& InTo, mm::Vec3& OutDirection);
	static mm::Vec3 GetDirection(const mm::Vec3& InFrom, const mm::Vec3& InTo);
	static mm::Vec3 GetDirectionXZ(const mm::Vec3& InFrom, const mm::Vec3& InTo);
	static float TurnDirectionAngle(mm::Vec3& InOutDirection, const mm::Vec3& InAxis, float InAngle, bool bIgnoreClose);
	static mm::Vec3 GetTurnDirectionAngle(const mm::Vec3& InDirection, const mm::Vec3& InAxis, float InAngle, bool bIgnoreClose);
	static mm::Vec3 GetPostureDirection(const mm::Quat& InRotation);
	static mm::Vec3 GetCrossDirection(const mm::Vec3& InDirection, bool bInClockwise);
	static bool Normalize(mm::Vec3& InOutVector);
	static bool NormalizeXZ(mm::Vec3& InOutVector);
	static mm::Vec3 Normalized(const mm::Vec3& InVector);
	static mm::Vec3 NormalizedXZ(const mm::Vec3& InVector);
	static mm::Vec3 MakeXZ(const mm::Vec2& InVector);
	static mm::Vec3 RandomVector();
	static mm::Vec3 RandomVectorXZ();
	static bool CheckHitSegment(GfComCollider* InColliderComponent, const mm::Vec3& InStartPosition, const mm::Vec3& InEndPosition, mm::Vec3* OutHitPosition);
	static bool CheckInRange(const mm::Vec3& InPosition, const mm::Vec3& InTargetPosition, float InRange, bool bInXZ);
	static bool CheckInRange(const mm::Vec3& InPosition, GfObjHandle InTargetObjHandle, float InRange, bool bInXZ);
	static bool CheckInRange(const mm::Vec3& InPosition, btl::Character* InTargetCharacter, float InRange, bool bInXZ);
	static bool IsValidLandHeight(const mm::Vec3& InPosition, float InLandHeight);
	static float GetLandHeight(const mm::Vec3& InPosition, float InRange, bool bInWater, bool bInValid);
	static bool GetValidLandHeight(mm::Vec3& OutPosition, const mm::Vec3& InPosition, float InRange);
	static bool GetWaterHeight(mm::Vec3& OutPosition, const mm::Vec3& InPosition, float InRange);
	static bool IsInWater(const mm::Vec3& InPosition, float InRange);
	static const btl::ArtsData& GetArtsData(btl::ArtsDataType InType, uint32 InId);
	static void SetVolumeFadeRate(GfObjHandle InObjHandle, float InRate, uint32 InPartIndex);
	static float GetVolumeFadeAlphaRate(GfObjHandle InObjHandle);
	static GfMenuObjDamageAttackerType GetDamageAttackerType(GfObjHandle InObjHandle, GfObjHandle InSrcObjHandle, bool bInHeal);
	static btl::SeType GetSeType(const char* InPackName);
	static btl::SeType GetAttributeSeType(GfAttribute InAttribute);
	static btl::SeType GetWeaponSeType(uint32 InWeaponTypeId);
	static int32 GetKizunaFluctuateValue(btl::KizunaFluctuateType InFluctuateType, uint32 InTrustRank);
	static bool IsKizunaFluctuateParty(btl::KizunaFluctuateType InFluctuateType);
	static uint32 GetUniteComboId(btl::FightComboType InFightComboType, uint32 InElementalComboId);
	static void AchieveCondition(btl::AchievementType InType, GfObjHandle InObjHandle, uint32 InParam);
	static void RegisterEnemyBook(btl::EnemyBookType InType, GfObjHandle InObjHandle, uint32 InParam);
	static ml::PadButton GetActionButton(const char* InActionName);
	static void SomebodyPraise(btl::CharacterHandle InCharacterHandle, bool bInNoBuddy, bool bInShort);
	static void PickupEtherCube(GfObjHandle InObjHandle, uint32 InCount);
	static void PickupHealPotion(GfObjHandle InObjHandle, uint32 InItemId);
	static bool IsRewardEnemyLevel(uint32 InLevel, uint32 InEnemyLevel);
};

MM_NAMESPACE_END()
