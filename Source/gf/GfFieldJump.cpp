#include "GfFieldJump.h"

#include "GfGameManager.h"
#include "GfMessage.h"
#include "GfObj.h"
#include "GfObjUtil.h"

#include "gmk/Obj.h"
#include "gmk/ObjJump.h"
#include "gmk/Util.h"

GfFieldJump::GfFieldJump()
{
}

GfFieldJump::~GfFieldJump()
{
}

void GfFieldJump::OnFieldSkillSuccess()
{
	if (gmk::Obj* GmkObj = gmk::Util::GetBoundGameObj(ObjHandle))
	{
		SetTargetable(true);

		if (GfObj* ControlMoverObj = GfObjUtil::GetObj(GfGameManager::GetControlMover()))
		{
			if (GfObj* JumpObj = GfObjUtil::GetObj(ObjHandle))
			{
				gmk::ObjJump* GmkJumpObj = GmkObj->As<gmk::ObjJump>();

				if (GmkJumpObj->GetJumpType() == gmk::JumpType_Wall)
				{
					GfMsgPcFieldNotifyWallJump NotifyWallJumpMsg;

					NotifyWallJumpMsg.Info.TargetPosition = GmkJumpObj->GetEndPos();
					NotifyWallJumpMsg.Info.Id = GmkJumpObj->GetId();

					ControlMoverObj->ReceiveMessage(JumpObj, NotifyWallJumpMsg);

					return;
				}
				else if (GmkJumpObj->GetJumpType() == gmk::JumpType_Big)
				{
					GfMsgPcFieldNotifyBigJump NotifyBigJumpMsg;

					NotifyBigJumpMsg.Info.TargetPosition = GmkJumpObj->GetEndPos();
					NotifyBigJumpMsg.Info.TargetRotation = GmkJumpObj->GetEndRot();
					NotifyBigJumpMsg.Info.Height = GmkJumpObj->GetHeight();
					NotifyBigJumpMsg.Info.Duration = GmkJumpObj->GetDuration();
					NotifyBigJumpMsg.Info.Id = GmkJumpObj->GetId();

					ControlMoverObj->ReceiveMessage(JumpObj, NotifyBigJumpMsg);

					return;
				}
			}
		}
	}

	End();
}
