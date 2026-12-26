#pragma once

#include "gf.h"

#include "GfAnimCommon.h"
#include "GfObjCommon.h"
#include "GfPcCommon.h"

#include "fw/Message.h"

#include "mm/InlineVector.h"

MM_NAMESPACE(gf)

struct GfMsg : fw::Message
{
	explicit GfMsg(uint32 InId, GfObjComponentType InTargetComponent)
		: fw::Message(InId)
		, TargetComponent(InTargetComponent)
	{
	}

	GfObjComponentType TargetComponent = GfObjComponentType_COUNT;
};

#define GF_MSG_BEGIN(name, id, component) \
struct name : GfMsg \
{ \
	FW_MSG_ID_DEF(id) \
	explicit name() \
		: GfMsg(id, component) \
	{ \
	};

#define GF_MSG_END \
}

GF_MSG_BEGIN(GfMsgPcGetState, 0x1000005, GfObjComponentType_Behavior)
GfPcState State = GfPcState(-1);
GF_MSG_END;

GF_MSG_BEGIN(GfMsgPcResetState, 0x1000007, GfObjComponentType_Behavior)
GF_MSG_END;

GF_MSG_BEGIN(GfMsgPcGetLookPoint, 0x1000008, GfObjComponentType_Behavior)
mm::Vec3 Point = mm::Vec3::Zero;
bool bValid = false;
GF_MSG_END;

GF_MSG_BEGIN(GfMsgPcApplyFieldDamage, 0x1000009, GfObjComponentType_Behavior)
uint8 DamageRate = 0;
GF_MSG_END;

GF_MSG_BEGIN(GfMsgPcBattleStart, 0x100000A, GfObjComponentType_Behavior)
GfPcBattleStartCondition Condition = GfPcBattleStartCondition_DrawWeapon;
btl::ReactionType ReactionType = btl::ReactionType_None;
uint8 ReactionLevel = 0;
GF_MSG_END;

GF_MSG_BEGIN(GfMsgPcBattleEnd, 0x100000B, GfObjComponentType_Behavior)
GF_MSG_END;

GF_MSG_BEGIN(GfMsgPcFieldGetAccessType, 0x100000C, GfObjComponentType_Behavior);
GfPcAccessType Type = GfPcAccessType_None;
bool bValid = true;
bool bSalvage = false;
GF_MSG_END;

GF_MSG_BEGIN(GfMsgPcFieldNotifyAction, 0x100000D, GfObjComponentType_Behavior);
GfPcFieldActionType Type;
GF_MSG_END;

GF_MSG_BEGIN(GfMsgPcFieldNotifyWallEvent, 0x100000F, GfObjComponentType_Behavior);
GfPcWallEventType Type;
mm::Plane WallPlane = mm::Plane::Zero;
fw::Transform Transform = fw::Transform::Identity;
GF_MSG_END;

GF_MSG_BEGIN(GfMsgPcFieldNotifyWallJump, 0x1000010, GfObjComponentType_Behavior);
GfPcWallJumpInfo Info;
GF_MSG_END;

GF_MSG_BEGIN(GfMsgPcFieldNotifyBigJump, 0x1000011, GfObjComponentType_Behavior);
GfPcBigJumpInfo Info;
GF_MSG_END;

GF_MSG_BEGIN(GfMsgPcFieldNotifyWallJumpStart, 0x1000012, GfObjComponentType_Behavior);
const GfPcWallJumpInfo* Info = nullptr;
GF_MSG_END;

GF_MSG_BEGIN(GfMsgPcFieldWallJump, 0x1000013, GfObjComponentType_Behavior);
bool bSuccess = false;
GF_MSG_END;

GF_MSG_BEGIN(GfMsgPcFieldNotifyWarp, 0x1000014, GfObjComponentType_Behavior);
GfPcWarpInfo Info;
GF_MSG_END;

GF_MSG_BEGIN(GfMsgPcFieldNotifyBigJumpStart, 0x1000015, GfObjComponentType_Behavior);
const GfPcBigJumpInfo* Info = nullptr;
GF_MSG_END;

GF_MSG_BEGIN(GfMsgPcFieldBigJump, 0x1000016, GfObjComponentType_Behavior);
bool bSuccess = false;
GF_MSG_END;

GF_MSG_BEGIN(GfMsgPcFieldNotifyWaterWarp, 0x1000017, GfObjComponentType_Behavior);
const GfPcWarpInfo* Info = nullptr;
GF_MSG_END;

GF_MSG_BEGIN(GfMsgPcFieldWaterWarp, 0x1000018, GfObjComponentType_Behavior);
bool bSuccess = false;
GF_MSG_END;

GF_MSG_BEGIN(GfMsgPcFieldWarp, 0x1000019, GfObjComponentType_Behavior);
fw::Transform Transform;
bool bImmediate = true;
bool bSuccess = false;
GF_MSG_END;

GF_MSG_BEGIN(GfMsgPcFieldChangeControlMode, 0x100001B, GfObjComponentType_Behavior);
GfPcControlMode Mode;
GF_MSG_END;

GF_MSG_BEGIN(GfMsgPcFieldNotifyChangePlayerId, 0x100001D, GfObjComponentType_Property);
uint32 FormationIndex = NO_INDEX;
GF_MSG_END;

GF_MSG_BEGIN(GfMsgPcFieldNotifySkillEvent, 0x100001E, GfObjComponentType_Behavior);
GfPcSkillEventType Type;
GF_MSG_END;

GF_MSG_BEGIN(GfMsgPcFieldRelaySurvive, 0x100001F, GfObjComponentType_Behavior);
const fw::Message* SrcMsg = nullptr;
GF_MSG_END;

GF_MSG_BEGIN(GfMsgPcFieldNotifyWaterWarpBuddy, 0x1000020, GfObjComponentType_Behavior);
const GfPcWarpInfo* Info = nullptr;
GF_MSG_END;

GF_MSG_BEGIN(GfMsgPcFieldWaterWarpBuddy, 0x1000021, GfObjComponentType_Behavior);
bool bSuccess = false;
GF_MSG_END;

GF_MSG_BEGIN(GfMsgPcFieldNotifyExtraEvent, 0x1000022, GfObjComponentType_Behavior);
GfPcExtraEventType Type;
GF_MSG_END;

GF_MSG_BEGIN(GfMsgPcFieldSetUniqueMotion, 0x1000023, GfObjComponentType_Behavior);
uint16 Index = 0;
bool bSuccess = false;
GF_MSG_END;

GF_MSG_BEGIN(GfMsgPcFieldTestEnableUniqueMotion, 0x1000024, GfObjComponentType_Behavior);
bool bEnable = false;
GF_MSG_END;

GF_MSG_BEGIN(GfMsgPcFieldNotifyRiderEvent, 0x1000025, GfObjComponentType_Behavior);
GfPcRiderEventType Type;
GF_MSG_END;

GF_MSG_BEGIN(GfMsgPcFieldReqFallDeadMotion, 0x1000026, GfObjComponentType_Behavior);
GF_MSG_END;

GF_MSG_BEGIN(GfMsgPcGetElevatorLift, 0x1000027, GfObjComponentType_Behavior);
mm::InlineVector<GfObjHandle, 16> LiftObjHandles;
bool bLiftSwitch = false;
GF_MSG_END;

GF_MSG_BEGIN(GfMsgPcFieldGetAccessTarget, 0x1000028, GfObjComponentType_Behavior);
GfObjHandle ObjHandle;
GF_MSG_END;

GF_MSG_BEGIN(GfMsgPcFieldElevatorWarp, 0x1000029, GfObjComponentType_Behavior);
const GfMsgPcGetElevatorLift* ElevatorLift = nullptr;
GfObjHandle ObjHandle;
GF_MSG_END;

GF_MSG_BEGIN(GfMsgPcFieldGetFallMaxHeight, 0x100002A, GfObjComponentType_Behavior);
float MaxHeight = 0.0f;
bool bValid = false;
GF_MSG_END;

GF_MSG_BEGIN(GfMsgPcFieldSetFallMaxHeight, 0x100002B, GfObjComponentType_Behavior);
float MaxHeight = 0.0f;
GF_MSG_END;

GF_MSG_BEGIN(GfMsgGameChangeTarget, 0x100002C, GfObjComponentType_Property);
GfObjHandle ObjHandle;
GF_MSG_END;

GF_MSG_BEGIN(GfMsgGameTalkAction, 0x100002E, GfObjComponentType_Behavior);
GfObjTalkActionType Type;
GF_MSG_END;

GF_MSG_BEGIN(GfMsgGameLipAction, 0x100002F, GfObjComponentType_Behavior);
GfObjLipActionType Type;
GF_MSG_END;

GF_MSG_BEGIN(GfMsgGameSetLipWeight, 0x1000030, GfObjComponentType_Behavior);
float Weight = 0.0f;
GF_MSG_END;

GF_MSG_BEGIN(GfMsgGameRideEvent, 0x1000031, GfObjComponentType_COUNT);
GfGameRideEventType Type;
GF_MSG_END;

GF_MSG_BEGIN(GfMsgObjDamage, 0x1000035, GfObjComponentType_Property);
GfDamageType Type = GfDamageType_Battle;
uint32 HpDamage = 0;
uint32 DisplayDamage = 0;
GfAttribute Attribute = GfAttribute_None;
btl::ReactionType ReactionType = btl::ReactionType_None;
uint8 ReactionLevel = 0;
uint8 DirectType = 0;
bool bDispUI = false;
bool bArt = false;
bool bHeal = false;
bool bCritical = false;
bool bEnhance = false;
bool bGuard = false;
bool bSpike = false;
bool bDot = false;
bool bNoDamage = false;
bool bEnterBattle = false;
bool bChainAttackTarget = false;
GfObjHandle SrcObjHandle;
mm::Vec3* Position = nullptr;
float FallHeight = 0.0f;
GF_MSG_END;

GF_MSG_BEGIN(GfMsgObjHealHp, 0x1000036, GfObjComponentType_Property);
GfHealType Type;
uint32 HpHeal = 0;
bool bRevive = false;
bool bFullHeal = false;
bool bAnyHeal = false;
bool bCritical = false;
GfObjHandle SrcObjHandle;
mm::Vec3* Position = nullptr;
GF_MSG_END;

GF_MSG_BEGIN(GfMsgObjMaxHp, 0x1000037, GfObjComponentType_Property);
uint32 HpMax = 0;
GF_MSG_END;

GF_MSG_BEGIN(GfMsgObjSetHp, 0x1000038, GfObjComponentType_Property);
uint32 Hp = 0;
GF_MSG_END;

GF_MSG_BEGIN(GfMsgObjDead, 0x1000039, GfObjComponentType_Property);
GfDeadType Type = GfDeadType_Battle;
GF_MSG_END;

GF_MSG_BEGIN(GfMsgObjNotifyDamage, 0x100003A, GfObjComponentType_Behavior);
const fw::Message* SrcMsg = nullptr;
GfObjHandle SrcObjHandle;
GfAttribute Attribute = GfAttribute_None;
GF_MSG_END;

GF_MSG_BEGIN(GfMsgObjNotifyDead, 0x100003B, GfObjComponentType_Behavior);
GfDeadType Type = GfDeadType_Battle;
const fw::Message* SrcMsg = nullptr;
GfObjHandle SrcObjHandle;
GfAttribute Attribute = GfAttribute_None;
bool bVolumeFade = false;
GF_MSG_END;

GF_MSG_BEGIN(GfMsgObjNotifyHealHp, 0x100003C, GfObjComponentType_Behavior);
const fw::Message* SrcMsg = nullptr;
uint32 HpPrev = 0;
GF_MSG_END;

GF_MSG_BEGIN(GfMsgObjFlushProperty, 0x100003E, GfObjComponentType_Property);
GF_MSG_END;

GF_MSG_BEGIN(GfMsgObjAlpha, 0x100003D, GfObjComponentType_Property);
GfObjAlphaType Type;
float Value = 0.0f;
GF_MSG_END;

GF_MSG_BEGIN(GfMsgObjColiEnter, 0x100003F, GfObjComponentType_Behavior);
GfObjHandle ContactObjHandle;
const fw::ContactEnterInfo* Info = nullptr;
GF_MSG_END;

GF_MSG_BEGIN(GfMsgObjColiLeave, 0x1000040, GfObjComponentType_Behavior);
GfObjHandle ContactObjHandle;
const fw::ContactLeaveInfo* Info = nullptr;
GF_MSG_END;

GF_MSG_BEGIN(GfMsgObjColiContact, 0x1000041, GfObjComponentType_Behavior);
GfObjHandle ContactObjHandle;
const fw::ContactEnterInfo* Info = nullptr;
GF_MSG_END;

GF_MSG_BEGIN(GfMsgObjNotifyAsmCallback, 0x1000042, GfObjComponentType_Behavior);
const anm::AsmNotify* Notify = nullptr;
GF_MSG_END;

GF_MSG_BEGIN(GfMsgObjChangeWeapon, 0x1000043, GfObjComponentType_Behavior);
GfObjHandle MountObjHandle;
GfObjMountType MountType = GfObjMountType_None;
GF_MSG_END;

GF_MSG_BEGIN(GfMsgObjLure, 0x1000044, GfObjComponentType_Behavior);
GF_MSG_END;

GF_MSG_BEGIN(GfMsgObjNotifyChangeAttribute, 0x1000045, GfObjComponentType_Property);
GfAttribute Attribute = GfAttribute_None;
GfAttribute PrevAttribute = GfAttribute_None;
GF_MSG_END;

GF_MSG_BEGIN(GfMsgObjStopAutoHeal, 0x1000046, GfObjComponentType_Property);
bool bStop = true;
GF_MSG_END;

GF_MSG_BEGIN(GfMsgObjInvincible, 0x1000047, GfObjComponentType_Property);
bool bInvincible = false;
bool bAllowBattleFallHitDamage = false;
GF_MSG_END;

GF_MSG_BEGIN(GfMsgObjLimitHp, 0x1000048, GfObjComponentType_Property);
uint32 HpLimit = 0;
GF_MSG_END;

GF_MSG_BEGIN(GfMsgObjGetVelocity, 0x1000049, GfObjComponentType_Behavior);
mm::Vec3 Velocity = mm::Vec3::Zero;
GF_MSG_END;

GF_MSG_BEGIN(GfMsgObjSetAsmPlaybackSpeed, 0x100004A, GfObjComponentType_Animation);
float Speed = 1.0f;
GfAnimLayer Layer = GfAnimLayer_Main;
GF_MSG_END;

GF_MSG_BEGIN(GfMsgObjFlushSound, 0x100004B, GfObjComponentType_Sound);
GF_MSG_END;

GF_MSG_BEGIN(GfMsgFxCancel, 0x100004C, GfObjComponentType_Effect);
GF_MSG_END;

GF_MSG_BEGIN(GfMsgFxFootprint, 0x100004D, GfObjComponentType_Effect);
uint32 GroundIndex = 0;
bool bRapidMove = false;
GF_MSG_END;

GF_MSG_BEGIN(GfMsgFxHit, 0x100004E, GfObjComponentType_Effect);
mm::Vec3 Position = mm::Vec3::Zero;
bool bArt = false;
bool bAbsorb = false;
bool bReflect = false;
uint32 EffectId = 0;
uint8 EffectType = 0;
uint8 DamageIndex = 0;
GfAttribute Attribute = GfAttribute_None;
GF_MSG_END;

GF_MSG_BEGIN(GfMsgFxCombo, 0x1000050, GfObjComponentType_Effect);
const char* EffectName = nullptr;
fw::EffectHandle EffectHandle;
GF_MSG_END;

GF_MSG_BEGIN(GfMsgFxComboBuff, 0x1000051, GfObjComponentType_Effect);
const char* EffectName = nullptr;
fw::EffectHandle EffectHandle;
GF_MSG_END;

GF_MSG_BEGIN(GfMsgFxWeapon, 0x1000054, GfObjComponentType_Effect);
bool bDetach = false;
GF_MSG_END;

GF_MSG_BEGIN(GfMsgFxRimBloom, 0x1000056, GfObjComponentType_Effect);
uint32 RimBloomId = 0;
bool bOverride = false;
bool bStarted = false;
GF_MSG_END;

GF_MSG_BEGIN(GfMsgFxRimBloomEnd, 0x1000057, GfObjComponentType_Effect);
GF_MSG_END;

GF_MSG_BEGIN(GfMsgFxRimBloomTarget, 0x1000058, GfObjComponentType_Effect);
GF_MSG_END;

GF_MSG_BEGIN(GfMsgFxWaterSplash, 0x1000059, GfObjComponentType_Effect);
bool bBig = false;
GF_MSG_END;

GF_MSG_BEGIN(GfMsgFxFootprintEvent, 0x100005B, GfObjComponentType_Effect);
bool bRight = false;
GF_MSG_END;

MM_NAMESPACE_END()
