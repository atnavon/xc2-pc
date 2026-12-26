#include "GfPcAiTaskFieldWallFall.h"

#include "GfComPropertyPc.h"
#include "GfPcAiCommon.h"

GfPcAiTaskFieldWallFall::GfPcAiTaskFieldWallFall(const char* InName)
	: GfPcAiTaskField(InName)
{
}

GfPcAiTaskFieldWallFall::~GfPcAiTaskFieldWallFall()
{
}

bool GfPcAiTaskFieldWallFall::TestCondition(const GfPcAiBlackboardField& InBlackboard)
{
	if (not InBlackboard.Flags.Test(GfPcAiBlackboardFieldFlag_WallFall))
	{
		return false;
	}

	if (not InBlackboard.PropertyComponent->IsWall())
	{
		return false;
	}

	return true;
}

void GfPcAiTaskFieldWallFall::Update(GfPcAiBlackboardField& InBlackboard)
{
	Elapsed += InBlackboard.UpdateInfo->ElapsedGameTime;

	if (Elapsed >= InBlackboard.PropertyComponent->GetAiWallParams()->FallDelay)
	{
		InBlackboard.PropertyComponent->SetInputFlag(GfPcInput_FieldWallRelease);
	}
}

void GfPcAiTaskFieldWallFall::OnChangeActive(GfPcAiBlackboardField& InBlackboard, bool bInActive)
{
	if (not bInActive)
	{
		Elapsed = 0.0f;
	}
}

void GfPcAiTaskFieldWallFall::OnSetup(GfPcAiBlackboardField& InBlackboard)
{
	Elapsed = 0.0f;
}
