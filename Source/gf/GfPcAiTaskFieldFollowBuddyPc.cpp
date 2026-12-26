#include "GfPcAiTaskFieldFollowBuddyPc.h"

#include "GfComPropertyPc.h"
#include "GfPcAiCommon.h"

#include "navi/Obj.h"

GfPcAiTaskFieldFollowBuddyPc::GfPcAiTaskFieldFollowBuddyPc(const char* InName)
	: GfPcAiTaskField(InName)
{
}

GfPcAiTaskFieldFollowBuddyPc::~GfPcAiTaskFieldFollowBuddyPc()
{
}

bool GfPcAiTaskFieldFollowBuddyPc::TestCondition(const GfPcAiBlackboardField& InBlackboard)
{
	return InBlackboard.PropertyComponent->IsFollowBuddyPc(InBlackboard.GoalDist);
}

void GfPcAiTaskFieldFollowBuddyPc::Update(GfPcAiBlackboardField& InBlackboard)
{
	const GfPcAiFollowBuddyParams* Params = InBlackboard.PropertyComponent->GetAiFollowBuddyParams();

	if ((InBlackboard.Flags.Test(GfPcAiBlackboardFieldFlag_FollowMove)) or InBlackboard.FollowDist >= Params->FollowWalkDist)
	{
		InBlackboard.PropertyComponent->SetInputAiFollow(InBlackboard.NaviObj, InBlackboard.GoalDist);
	}
	else
	{
		InBlackboard.PropertyComponent->SetInputDirPow(InBlackboard.NaviObj->GetMoveVec(), 0.1f);
	}

	InBlackboard.UpdateLocalSteer();

	InBlackboard.Flags.Set(GfPcAiBlackboardFieldFlag_Follow);
}

void GfPcAiTaskFieldFollowBuddyPc::OnChangeActive(GfPcAiBlackboardField& InBlackboard, bool bInActive)
{
	if (bInActive)
	{
		InBlackboard.ResetLocalSteer();
	}
}
