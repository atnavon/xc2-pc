#include "GfFieldWarp.h"

#include "GfGameManager.h"
#include "GfMessage.h"
#include "GfObj.h"
#include "GfObjUtil.h"

#include "gmk/Obj.h"
#include "gmk/ObjWarp.h"
#include "gmk/Util.h"

GfFieldWarp::GfFieldWarp()
{
}

GfFieldWarp::~GfFieldWarp()
{
}

void GfFieldWarp::OnFieldSkillSuccess()
{
	if (gmk::Obj* GmkObj = gmk::Util::GetBoundGameObj(ObjHandle))
	{
		SetTargetable(true);

		if (GfObj* PcObj = GfObjUtil::GetObj(GfGameManager::GetControlMover()))
		{
			if (GfObj* WarpObj = GfObjUtil::GetObj(ObjHandle))
			{
				gmk::ObjWarp* GmkWarpObj = GmkObj->As<gmk::ObjWarp>();
				GfMsgPcFieldNotifyWarp NotifyWarpMsg;

				if (ObjHandle == GmkWarpObj->GetGameObjHandle(0))
				{
					NotifyWarpMsg.Info.TargetPosition = GmkWarpObj->GetPos(1);
					NotifyWarpMsg.Info.TargetRotation = GmkWarpObj->GetRot(1);
				}
				else
				{
					NotifyWarpMsg.Info.TargetPosition = GmkWarpObj->GetPos(0);
					NotifyWarpMsg.Info.TargetRotation = GmkWarpObj->GetRot(0);
				}

				NotifyWarpMsg.Info.Id = GmkWarpObj->GetId();

				PcObj->ReceiveMessage(WarpObj, NotifyWarpMsg);

				return;
			}
		}
	}

	End();
}
