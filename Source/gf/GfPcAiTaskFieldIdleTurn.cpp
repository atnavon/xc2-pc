#include "GfPcAiTaskFieldIdleTurn.h"

#include "GfComPropertyPc.h"
#include "GfGameManager.h"
#include "GfObj.h"
#include "GfObjUtil.h"

GfPcAiTaskFieldIdleTurn::GfPcAiTaskFieldIdleTurn(const char* InName)
	: GfPcAiTaskField(InName)
{
}

GfPcAiTaskFieldIdleTurn::~GfPcAiTaskFieldIdleTurn()
{
}

bool GfPcAiTaskFieldIdleTurn::TestCondition(const GfPcAiBlackboardField& InBlackboard)
{
	if (not InBlackboard.PropertyComponent->IsIdle())
	{
		return false;
	}

	if (not InBlackboard.Flags.Test(GfPcAiBlackboardFieldFlag_Follow))
	{
		return false;
	}

	mm::Vec3 LeaderFrontDir = GfObjUtil::GetObj(GfGameManager::GetPartyLeader())->GetPropertyPcComponent()->GetLocalFrontDir();

	return mm::Vec3::Dot(InBlackboard.PropertyComponent->GetLocalFrontDir(), LeaderFrontDir) < 0.0f;
}

void GfPcAiTaskFieldIdleTurn::Update(GfPcAiBlackboardField& InBlackboard)
{
	mm::Vec3 LeaderFrontDir = GfObjUtil::GetObj(GfGameManager::GetPartyLeader())->GetPropertyPcComponent()->GetLocalFrontDir();

	InBlackboard.PropertyComponent->SetInputDirPow(LeaderFrontDir, 1.0f);

	InBlackboard.Flags.Clear(GfPcAiBlackboardFieldFlag_Follow);
}
