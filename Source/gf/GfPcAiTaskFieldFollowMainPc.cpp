#include "GfPcAiTaskFieldFollowMainPc.h"

#include "GfComPropertyPc.h"
#include "GfObjUtil.h"
#include "GfPcAiCommon.h"

#include "navi/Obj.h"

GfPcAiTaskFieldFollowMainPc::GfPcAiTaskFieldFollowMainPc(const char* InName)
	: GfPcAiTaskField(InName)
{
}

GfPcAiTaskFieldFollowMainPc::~GfPcAiTaskFieldFollowMainPc()
{
}

bool GfPcAiTaskFieldFollowMainPc::TestCondition(const GfPcAiBlackboardField& InBlackboard)
{
	bool bFollow = InBlackboard.PropertyComponent->IsFollowMainPc(InBlackboard.FollowDist, InBlackboard.GoalDist);

	if (bFollow)
	{
		AdjustElapsed = 0.0f;
		bAdjust = true;
	}
	else if (bAdjust)
	{
		AdjustElapsed += InBlackboard.UpdateInfo->ElapsedGameTime;
	}
	else
	{
		AdjustElapsed = 0.0f;
	}

	const GfPcAiFollowMainParams* Params = InBlackboard.PropertyComponent->GetAiFollowMainParams();

	if (bAdjust and AdjustElapsed >= Params->AdjustTime)
	{
		bAdjust = false;

		bFollow |= InBlackboard.GoalDist >= Params->AdjustDist;
	}

	return bFollow;
}

void GfPcAiTaskFieldFollowMainPc::Update(GfPcAiBlackboardField& InBlackboard)
{
	const GfPcAiFollowMainParams* Params = InBlackboard.PropertyComponent->GetAiFollowMainParams();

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

void GfPcAiTaskFieldFollowMainPc::OnChangeActive(GfPcAiBlackboardField& InBlackboard, bool bInActive)
{
	if (not bInActive)
	{
		AdjustElapsed = 0.0f;
	}

	if (bInActive)
	{
		InBlackboard.ResetLocalSteer();
	}
}

void GfPcAiTaskFieldFollowMainPc::OnSetup(GfPcAiBlackboardField& InBlackboard)
{
	AdjustElapsed = 0.0f;
	bAdjust = false;
}
