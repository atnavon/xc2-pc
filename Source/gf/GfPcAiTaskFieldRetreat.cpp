#include "GfPcAiTaskFieldRetreat.h"

#include "GfComPropertyPc.h"

#include "navi/Obj.h"

GfPcAiTaskFieldRetreat::GfPcAiTaskFieldRetreat(const char* InName)
	: GfPcAiTaskField(InName)
{
}

GfPcAiTaskFieldRetreat::~GfPcAiTaskFieldRetreat()
{
}

bool GfPcAiTaskFieldRetreat::TestCondition(const GfPcAiBlackboardField& InBlackboard)
{
	if (not InBlackboard.Flags.Test(GfPcAiBlackboardFieldFlag_WallClimb))
	{
		return false;
	}

	return mm::Vec3::Distance(InBlackboard.PropertyComponent->GetTransform().Position, InBlackboard.RetreatPos) > 1.0f;
}

void GfPcAiTaskFieldRetreat::Update(GfPcAiBlackboardField& InBlackboard)
{
	mm::Vec3 StartPos = InBlackboard.PropertyComponent->GetTransform().Position;
	mm::Vec3 GoalPos = InBlackboard.RetreatPos;

	InBlackboard.NaviObj->SetAcceptanceRadius(0.2f);
	InBlackboard.NaviObj->SetStartPos(StartPos);
	InBlackboard.NaviObj->SetEndPos(GoalPos);

	float GoalDistance = mm::Math::Abs(mm::Vec3::Dot(GoalPos - StartPos, InBlackboard.NaviObj->GetMoveVec()));
	float InputPow = InBlackboard.PropertyComponent->SetInputAiFollow(InBlackboard.NaviObj, GoalDistance);

	if (GoalDistance < 3.0f and InputPow > 0.1f)
	{
		InBlackboard.PropertyComponent->SetInputDirPow(InBlackboard.NaviObj->GetMoveVec(), 0.1f);
	}

	InBlackboard.Flags.Set(GfPcAiBlackboardFieldFlag_Follow);
}
