#include "GfPcAiTaskFieldFollowTarget.h"

#include "GfComPropertyPc.h"

#include "navi/Obj.h"

GfPcAiTaskFieldFollowTarget::GfPcAiTaskFieldFollowTarget(const char* InName)
	: GfPcAiTaskField(InName)
{
}

GfPcAiTaskFieldFollowTarget::~GfPcAiTaskFieldFollowTarget()
{
}

bool GfPcAiTaskFieldFollowTarget::TestCondition(const GfPcAiBlackboardField& InBlackboard)
{
	if (InBlackboard.Flags.TestAny(GfPcAiBlackboardFieldFlag_BigJump, GfPcAiBlackboardFieldFlag_WallJump, GfPcAiBlackboardFieldFlag_WaterWarp, GfPcAiBlackboardFieldFlag_WaterWarpBuddy))
	{
		return false;
	}

	if (not InBlackboard.NaviObj->IsActive())
	{
		return false;
	}

	return true;
}

void GfPcAiTaskFieldFollowTarget::Update(GfPcAiBlackboardField& InBlackboard)
{
	mm::Vec3 Position = InBlackboard.PropertyComponent->GetTransform().Position;

	InBlackboard.NaviObj->SetAcceptanceRadius(0.2f);
	InBlackboard.NaviObj->SetStartPos(Position);
	InBlackboard.NaviObj->SetEndPos(InBlackboard.GoalPos);
	InBlackboard.GoalDist = mm::Vec3::DistanceXZ(Position, InBlackboard.GoalPos);
	InBlackboard.FollowDist = mm::Vec3::DistanceXZ(Position, InBlackboard.FollowPos);
}
