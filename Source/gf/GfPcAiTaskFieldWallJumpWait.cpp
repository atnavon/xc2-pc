#include "GfPcAiTaskFieldWallJumpWait.h"

#include "GfComPropertyPc.h"
#include "GfMessage.h"
#include "GfObj.h"

GfPcAiTaskFieldWallJumpWait::GfPcAiTaskFieldWallJumpWait(const char* InName)
	: GfPcAiTaskField(InName)
{
}

GfPcAiTaskFieldWallJumpWait::~GfPcAiTaskFieldWallJumpWait()
{
}

bool GfPcAiTaskFieldWallJumpWait::TestCondition(const GfPcAiBlackboardField& InBlackboard)
{
	if (not InBlackboard.Flags.Test(GfPcAiBlackboardFieldFlag_WallJump))
	{
		return false;
	}

	return true;
}

void GfPcAiTaskFieldWallJumpWait::Update(GfPcAiBlackboardField& InBlackboard)
{
	const GfPcWallJumpInfo* WallJumpInfo = InBlackboard.PropertyComponent->GetWallJumpInfo();

	if (not InBlackboard.PropertyComponent->IsWallNearPlayer(WallJumpInfo->TargetPosition) and not InBlackboard.PropertyComponent->IsWallJumpAnyPlayer())
	{
		GfMsgPcFieldWallJump WallJumpMsg;

		InBlackboard.PropertyComponent->GetObj()->ReceiveMessage(WallJumpMsg);

		if (WallJumpMsg.bSuccess)
		{
			InBlackboard.Flags.Clear(GfPcAiBlackboardFieldFlag_WallJump);
		}
	}
}
