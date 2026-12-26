#pragma once

#include "event.h"

MM_NAMESPACE(event)

enum CharaHeadType : uint32
{
	CharaHeadType_None,
	CharaHeadType_Yes,
	CharaHeadType_No,
	CharaHeadType_Side,
	CharaHeadType_Lower,
	CharaHeadType_Down,
};

enum CharaFacialType : uint32
{
	CharaFacialType_Idle,
	CharaFacialType_Happy,
	CharaFacialType_Angry,
	CharaFacialType_Sad,
	CharaFacialType_Surprise,
	CharaFacialType_Surprise2,
	CharaFacialType_Fear,
	CharaFacialType_Ex1,
	CharaFacialType_Ex2,
	CharaFacialType_Ex3,
	CharaFacialType_Ex4,
	CharaFacialType_Ex5,
	CharaFacialType_Ex6,
	CharaFacialType_Ex7,
	CharaFacialType_Ex8,
	CharaFacialType_Ex9,
	CharaFacialType_Ex10,
	CharaFacialType_Ex11,
	CharaFacialType_Ex12,
};

enum CharaIdleType : uint32
{
	CharaIdleType_A,
	CharaIdleType_B,
	CharaIdleType_C,
	CharaIdleType_D,
	CharaIdleType_E,
};

enum CharaActionType : uint32
{
	CharaActionType_None,
	CharaActionType_Talk_A,
	CharaActionType_Action_00,
	CharaActionType_Action_01,
	CharaActionType_Action_02,
	CharaActionType_Action_03,
	CharaActionType_Action_04,
	CharaActionType_Action_05,
	CharaActionType_Action_06,
	CharaActionType_Action_07,
	CharaActionType_Action_08,
	CharaActionType_Action_09,
	CharaActionType_Action_10,
	CharaActionType_Action_11,
	CharaActionType_Action_12,
	CharaActionType_Action_13,
	CharaActionType_Action_14,
	CharaActionType_Action_15,
	CharaActionType_Action_16,
	CharaActionType_Action_17,
	CharaActionType_Action_18,
	CharaActionType_Action_19,
	CharaActionType_Battle,
	CharaActionType_Talk_B,
	CharaActionType_Talk_C,
	CharaActionType_Talk_D,
};

enum CharaAimType : uint32
{
	CharaAimType_Normal,
	CharaAimType_Neck,
	CharaAimType_NormalMotion,
	CharaAimType_NeckMotion,
};

enum CharaWinkType : uint32
{
	CharaWinkType_Idle,
	CharaWinkType_Open,
	CharaWinkType_Close,
};

enum CharaWalkType : uint32
{
	CharaWalkType_Warp,
	CharaWalkType_Walk,
	CharaWalkType_Run,
	CharaWalkType_WalkStart,
	CharaWalkType_RunStart,
	CharaWalkType_WalkEnd,
	CharaWalkType_RunEnd,
	CharaWalkType_WalkSync,
	CharaWalkType_RunSync,
};

enum CharaTurnType : uint32
{
	CharaTurnType_Warp,
	CharaTurnType_Turn,
};

enum CharaTargetType : uint32
{
	CharaTargetType_Warp,
	CharaTargetType_Linear,
};

MM_NAMESPACE_END()
