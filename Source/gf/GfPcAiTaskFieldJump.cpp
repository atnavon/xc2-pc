#include "GfPcAiTaskFieldJump.h"

#include "GfComPropertyPc.h"
#include "GfGameInsideBattleLock.h"
#include "GfPcAiCommon.h"

GfPcAiTaskFieldJump::GfPcAiTaskFieldJump(const char* InName)
	: GfPcAiTaskField(InName)
{
}

GfPcAiTaskFieldJump::~GfPcAiTaskFieldJump()
{
}

bool GfPcAiTaskFieldJump::TestCondition(const GfPcAiBlackboardField& InBlackboard)
{
	if (not InBlackboard.Flags.Test(GfPcAiBlackboardFieldFlag_Obstacle))
	{
		return false;
	}

	if (not InBlackboard.Flags.Test(GfPcAiBlackboardFieldFlag_Jump))
	{
		return false;
	}

	return not GfGameInsideBattleLock::IsActive();
}

void GfPcAiTaskFieldJump::Update(GfPcAiBlackboardField& InBlackboard)
{
	const GfPcAiJumpParams* AiJumpParams = InBlackboard.PropertyComponent->GetAiJumpParams();

	float Speed = mm::Math::Max(mm::Vec3::Length(InBlackboard.PropertyComponent->GetVelocity()), AiJumpParams->SpeedMin);

	InBlackboard.PropertyComponent->SetInputFlag(GfPcInput_FieldJump);
	InBlackboard.PropertyComponent->SetVelocity(InBlackboard.PropertyComponent->GetLocalFrontDir() * Speed);
}
