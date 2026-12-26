#pragma once

#include "btl.h"

MM_NAMESPACE(btl)

enum AIState : uint8
{
	AIState_Battle,
	AIState_DriverArts,
	AIState_Reaction,
	AIState_Dead,
	AIState_BladeChange,
	AIState_BladeArts,
	AIState_SpAttack,
	AIState_Rescue,
	AIState_ChainAttack,
	AIState_Turn,
	AIState_Move,
	AIState_MoveFree,
	AIState_Water,
	AIState_CancelComboTime,
	AIState_ProcAI,
	AIState_Scout,
	AIState_ElementalAwake,
};

class AIUtility : public mm::NoInstance
{
public:
	static bool IsValidId(int32 InScriptId);
	static GfObjHandle GetCharacterObjHandle(int32 InScriptId);
	static int32 GetCharacterIndex(GfObjHandle InObjHandle);
	static int32 GetCharacterId(GfObjHandle InObjHandle);
	static int32 GetTargetCharacterId(GfObjHandle InObjHandle);
	static int32 GetBackAttackerCharacterId(GfObjHandle InObjHandle);
	static int32 GetTargetingCharacterId(GfObjHandle InObjHandle);
	static int32 GetEatTargetCharacterId(GfObjHandle InObjHandle, float InRange);
	static int32 GetLinkCharacterId(GfObjHandle InObjHandle);
	static int32 GetRescueTargetCharacterId(GfObjHandle InObjHandle);
	static int32 SearchVoiceCodeCharacterId(int32 InVoiceCode);
	static int32 GetStampCharacterId(int32 InStamp);
	static uint32 GetDriverId(GfObjHandle InObjHandle);
	static uint32 GetBladeId(GfObjHandle InObjHandle);
	static uint32 GetTargetingCharacterCount(GfObjHandle InObjHandle);
	static uint32 GetPlayerCount();
	static uint32 GetEnemyCount();
	static uint32 GetUsingArtsEnemyCount();
	static uint32 GetUsingArtsPlayerCount();
	static uint32 CheckCharacterCount(GfObjHandle InObjHandle, uint32 InDirection, btl::CharacterListMode InMode);
	static uint32 GetPartyCountByHpRate(uint32 InHpPercent, GfObjHandle InObjHandle, btl::CharacterListMode InMode);
	static float GetHpPercent(GfObjHandle InObjHandle);
	static float GetVerticalDistance(GfObjHandle InObjHandle1, GfObjHandle InObjHandle2);
	static uint32 GetChallengeId();
	static uint32 GetLevel(GfObjHandle InObjHandle);
	static uint32 GetAttribute(GfObjHandle InObjHandle);
	static uint32 GetVoiceCode(GfObjHandle InObjHandle);
	static uint32 GetFightCombo(GfObjHandle InObjHandle);
	static uint32 GetElementalCombo(GfObjHandle InObjHandle);
	static uint32 GetReaction(GfObjHandle InObjHandle);
	static uint32 GetTargetDirection(GfObjHandle InObjHandle1, GfObjHandle InObjHandle2);
	static uint32 GetAutoAttackState(GfObjHandle InObjHandle);
	static uint32 GetBladeArtsLevel(GfObjHandle InObjHandle);
	static uint32 GetPlayVoiceId(GfObjHandle InObjHandle);
	static int32 GetStamp(GfObjHandle InObjHandle);
	static uint32 GetKizunaStage(GfObjHandle InObjHandle);
	static uint32 GetResistantAttributeCount(GfObjHandle InObjHandle);
	static bool GetGimmickPoint(mm::Vec3& OutPosition, uint32 InPointId);
	static bool GetCharacterGimmickPoint(GfObjHandle InObjHandle, mm::Vec3& OutPosition);
	static bool IsBuff(GfObjHandle InObjHandle, uint32 InBuff);
	static bool IsPartyMember(uint32 InObjId);
	static bool IsEnableButtonChallenge();
	static bool IsBattleOpening(GfObjHandle InObjHandle);
	static bool IsInAttackRange(GfObjHandle InObjHandle);
	static bool IsFly(GfObjHandle InObjHandle);
	static bool IsAngry(GfObjHandle InObjHandle);
	static bool CheckState(GfObjHandle InObjHandle, btl::AIState InState);
	static bool IsEnableArts(GfObjHandle InObjHandle, uint32 InSlotIndex);
	static bool IsEnableArtsById(GfObjHandle InObjHandle, uint32 InArtsId);
	static bool IsEnableBladeArts(GfObjHandle InObjHandle, uint32 InArtsLevel);
	static void AddBladeArtsRecast(GfObjHandle InObjHandle, float InValue, bool bInRate);
	static void AddKizuna(GfObjHandle InObjHandle, float InValue);
	static bool StartMoveTarget(GfObjHandle InObjHandle, int32 InTargetId, float InRange, float InDuration);
	static bool StartMoveFront(GfObjHandle InObjHandle, int32 InTargetId, float InRange, float InDuration);
	static bool StartMoveBack(GfObjHandle InObjHandle, int32 InTargetId, float InRange, float InDuration);
	static bool StartMoveSide(GfObjHandle InObjHandle, int32 InTargetId, float InRange, float InDuration);
	static bool StartMoveLeft(GfObjHandle InObjHandle, int32 InTargetId, float InRange, float InDuration);
	static bool StartMoveRight(GfObjHandle InObjHandle, int32 InTargetId, float InRange, float InDuration);
	static bool StartMoveBackward(GfObjHandle InObjHandle, float InRange, float InDuration);
	static bool StartMoveFriendBack(GfObjHandle InObjHandle, float InRange, float InDuration);
	static bool StartMoveSatellite(GfObjHandle InObjHandle, bool bInRight, float InDuration);
	static bool StartMovePosition(GfObjHandle InObjHandle, const mm::Vec3& InPosition, float InDuration);
	static bool StartMovePositionBackward(GfObjHandle InObjHandle, const mm::Vec3& InPosition, float InDuration);
	static bool StopMove(GfObjHandle InObjHandle, bool bInAnimationLoopEnd);
	static bool TurnTarget(GfObjHandle InObjHandle);
	static bool TurnDirection(GfObjHandle InObjHandle, const mm::Vec3& InDirection);
	static void SetScout(GfObjHandle InObjHandle, bool bInEnable);
	static void SetUseNavi(GfObjHandle InObjHandle, bool bInEnable);
	static bool SetAngry(GfObjHandle InObjHandle, float InDuration);
	static void SetSuperArmor(GfObjHandle InObjHandle, float InTime);
	static bool StartActionArts(GfObjHandle InObjHandle, uint32 InSlotIndex, int32 InTargetId);
	static bool StartActionArtsById(GfObjHandle InObjHandle, uint32 InArtsId, int32 InTargetId);
	static bool StartActionAttack(GfObjHandle InObjHandle);
	static bool StartActionEscape(GfObjHandle InObjHandle);
	static bool StartActionRescue(GfObjHandle InObjHandle, int32 InTargetId);
	static bool StartActionBladeChange(GfObjHandle InObjHandle, uint32 InSlotIndex);
	static bool StartActionBladeArts(GfObjHandle InObjHandle);
	static bool PlayVoice(GfObjHandle InObjHandle, uint32 InVoId);
	static bool RegisterButtonChallenge(uint32 InId, bool bInSequence);
	static uint32 GetButtonChallengeResult();
	static void SetResistantAttribute(GfAttribute InAttribute);
	static void SetBladeArtsRecastByLevel(GfObjHandle InObjHandle, uint32 InLevel, bool bInReset);
};

MM_NAMESPACE_END()
