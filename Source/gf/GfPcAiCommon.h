#pragma once

#include "gf.h"

MM_NAMESPACE(gf)

enum GfPcAiBehaviorNode : uint32
{
	GfPcAiBehaviorNode_RootSequence,
	GfPcAiBehaviorNode_SensorTask,
	GfPcAiBehaviorNode_CheckWarpSelector,
	GfPcAiBehaviorNode_CheckWarpTask,
	GfPcAiBehaviorNode_CheckWarpWaterDeadTask,
	GfPcAiBehaviorNode_MoveSelector,
	GfPcAiBehaviorNode_WallSelector,
	GfPcAiBehaviorNode_WallFallTask,
	GfPcAiBehaviorNode_WallJumpWaitTask,
	GfPcAiBehaviorNode_WallPrepareTask,
	GfPcAiBehaviorNode_WallEscapeTask,
	GfPcAiBehaviorNode_WallFollowTask,
	GfPcAiBehaviorNode_RetreatTask,
	GfPcAiBehaviorNode_JumpTask,
	GfPcAiBehaviorNode_FollowSequence,
	GfPcAiBehaviorNode_FollowTargetTask,
	GfPcAiBehaviorNode_FollowTask,
	GfPcAiBehaviorNode_IdleTurnTask,
	GfPcAiBehaviorNode_IdleTask,
	GfPcAiBehaviorNode_COUNT,
};

struct GfPcAiFollowMainParams
{
	float FollowDist;
	float StopDist;
	float PowDistMin;
	float PowDistMax;
	float AdjustTime;
	float AdjustDist;
	float FollowWalkDist;
};

struct GfPcAiFollowBuddyParams
{
	float StopDist;
	float PowDistMin;
	float PowDistMax;
	float FollowWalkDist;
};

struct GfPcAiJumpParams
{
	float SpeedMin;
};

struct GfPcAiWallParams
{
	float PrepareRange;
	float DistanceMin;
	float FallDelay;
	float ClimbEndSafeRange;
	float EscapeRange;
	float NearRange;
	uint32 Delay;
};

struct GfPcAiBigJumpParams
{
	float BaseWaitTime;
	float WaitTimeRange;
};

struct GfPcAiWaterWarpParams
{
	float BaseWaitTime;
	float WaitTimeRange;
};

MM_NAMESPACE_END()
