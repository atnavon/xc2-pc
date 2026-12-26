#include "GfPcAiTaskFieldWallFollow.h"

#include "GfComPropertyPc.h"

GfPcAiTaskFieldWallFollow::GfPcAiTaskFieldWallFollow(const char* InName)
	: GfPcAiTaskField(InName)
{
}

GfPcAiTaskFieldWallFollow::~GfPcAiTaskFieldWallFollow()
{
}

bool GfPcAiTaskFieldWallFollow::TestCondition(const GfPcAiBlackboardField& InBlackboard)
{
	if (not InBlackboard.PropertyComponent->IsOnWall())
	{
		return false;
	}

	return true;
}

void GfPcAiTaskFieldWallFollow::Update(GfPcAiBlackboardField& InBlackboard)
{
	fw::Transform FollowTransform;

	if (InBlackboard.GetWallFollowTransform(FollowTransform))
	{
		mm::Vec2 Input = InBlackboard.PropertyComponent->CalcAiWallFollowInput(FollowTransform.Position);

		if (InBlackboard.PropertyComponent->IsEnableAiWallMove(Input))
		{
			InBlackboard.PropertyComponent->SetInputXY(Input);

			return;
		}
	}

	if (InBlackboard.IsWallEndMove())
	{
		InBlackboard.PropertyComponent->SetInputAiFollowWallEnd(InBlackboard.WallLeavePos);
	}
	else
	{
		InBlackboard.PropertyComponent->SetInputAiIdle();
	}
}
