#pragma once

#include "gf.h"

MM_NAMESPACE(gf)

enum GfEnemyActType : uint8
{
	GfEnemyActType_Walk,
	GfEnemyActType_Float,
	GfEnemyActType_Wade,
	GfEnemyActType_Fly,
};

enum GfEnemyMoveFlags : uint8
{
	GfEnemyMoveFlag_None = 0x0,
	GfEnemyMoveFlag_Insect = 0x1,
	GfEnemyMoveFlag_Circle = 0x2,
	GfEnemyMoveFlag_PitchUp = 0x4,
	GfEnemyMoveFlag_PitchDown = 0x8,
	GfEnemyMoveFlag_Roll = 0x10,
	GfEnemyMoveFlag_Fly = 0x20,
};

enum GfEnemyMoveSpeed : uint8
{
	GfEnemyMoveSpeed_Idle,
	GfEnemyMoveSpeed_Walk,
	GfEnemyMoveSpeed_Run,
};

enum GfEnemyIdleFlags : uint8
{
	GfEnemyIdleFlag_None = 0x0,
	GfEnemyIdleFlag_RepeatUnique = 0x1,
	GfEnemyIdleFlag_RepeatSpecial = 0x2,
};

enum GfEnemyRoutePointIdleType : uint8
{
	GfEnemyRoutePointIdleType_None = 0,
	GfEnemyRoutePointIdleType_Idle = 1,
	GfEnemyRoutePointIdleType_UniqueA = 2,
	GfEnemyRoutePointIdleType_UniqueB = 3,
	GfEnemyRoutePointIdleType_SpecialA = 4,
	GfEnemyRoutePointIdleType_SpecialB = 5,
	GfEnemyRoutePointIdleType_Landing = 6,
};

enum GfEnemyPopAction : uint8
{
	GfEnemyPopAction_Default,
	GfEnemyPopAction_SpecialA,
	GfEnemyPopAction_SpecialB,
	GfEnemyPopAction_IdleSpawnBelow,
	GfEnemyPopAction_IdleSpawnAbove,
	GfEnemyPopAction_SpawnBelow,
	GfEnemyPopAction_SpawnAbove,
};

enum GfEnemyAreaMoveType : uint8
{
	GfEnemyAreaMoveType_None,
	GfEnemyAreaMoveType_Walk,
	GfEnemyAreaMoveType_FlyInsect,
	GfEnemyAreaMoveType_FlyCircle,
	GfEnemyAreaMoveType_Float,
};

enum GfEnemyMoveType : uint8
{
	GfEnemyMoveType_None,
	GfEnemyMoveType_Default,
	GfEnemyMoveType_ForceWalk,
	GfEnemyMoveType_ForceRun,
};

struct GfEnemyMoveParams
{
	float IdleToWalk;
	float WalkToRun;
	float IdleToRun;
	float RunToWalk;
	float WalkToIdle;
	float RunToIdle;
};

MM_NAMESPACE_END()
