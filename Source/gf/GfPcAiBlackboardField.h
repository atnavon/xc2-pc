#pragma once

#include "gf.h"

#include "ai/Blackboard.h"

#include "fw/Transform.h"

#include "mm/InlineQueue.h"

MM_NAMESPACE(gf)

enum GfPcAiBlackboardFieldFlag : uint8
{
	GfPcAiBlackboardFieldFlag_Stuck,
	GfPcAiBlackboardFieldFlag_Obstacle,
	GfPcAiBlackboardFieldFlag_Jump,
	GfPcAiBlackboardFieldFlag_Follow,
	GfPcAiBlackboardFieldFlag_WallClimb,
	GfPcAiBlackboardFieldFlag_WallFall,
	GfPcAiBlackboardFieldFlag_BigJump,
	GfPcAiBlackboardFieldFlag_WaterWarp,
	GfPcAiBlackboardFieldFlag_WallJump,
	GfPcAiBlackboardFieldFlag_WaterWarpBuddy,
	GfPcAiBlackboardFieldFlag_FollowMove,
	GfPcAiBlackboardFieldFlag_COUNT,
};

MM_ENUM_BITMAP(GfPcAiBlackboardFieldFlag, GfPcAiBlackboardFieldFlags);

class GfPcAiBlackboardField : public ai::Blackboard
{
public:
	MM_RTTI_CHILD(GfPcAiBlackboardField, ai::Blackboard);

	GfComPropertyPc* PropertyComponent = nullptr;
	navi::Obj* NaviObj = nullptr;
	GfFieldLocalSteer* LocalSteer = nullptr;
	const fw::UpdateInfo* UpdateInfo = nullptr;
	GfPcAiBlackboardFieldFlags Flags;
	float FollowDist = 0.0f;
	float GoalDist = 0.0f;
	float WaitTime = 0.0f;
	mm::Vec3 FollowPos = mm::Vec3::Zero;
	mm::Vec3 GoalPos = mm::Vec3::Zero;
	mm::Vec3 RetreatPos = mm::Vec3::Zero;
	mm::Plane WallPlane = mm::Plane::Zero;
	mm::Vec3 WallEnterPos = mm::Vec3::Zero;
	mm::Vec3 WallLeavePos = mm::Vec3::Zero;
	mm::InlineQueue<fw::Transform, 10> WallFollowTransforms;

	bool GetWallFollowTransform(fw::Transform& OutTransform);
	bool IsWallEndMove();
	void ResetLocalSteer();
	void UpdateLocalSteer();
};

MM_NAMESPACE_END()
