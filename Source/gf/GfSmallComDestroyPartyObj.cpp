#include "GfSmallComDestroyPartyObj.h"

#include "GfEventManager.h"
#include "GfGameParty.h"
#include "GfObjUtil.h"
#include "GfReqSmallComManager.h"

GfSmallComHandle GfSmallComDestroyPartyObj::Create()
{
	return GfReqSmallComManager::AddRequest(mm::New<GfSmallComDestroyPartyObj>(MM_TAG_ALLOC(GfMem_Program)));
}

GfSmallComDestroyPartyObj::GfSmallComDestroyPartyObj()
	: GfSmallCom(GfSmallComType_DestroyPartyObj)
{
}

bool GfSmallComDestroyPartyObj::Update(const fw::UpdateInfo& InUpdateInfo)
{
	if (not bPendingDestroy)
	{
		bPendingDestroy = true;

		GfGameParty::DestroyParty(PendingDestroyObjHandles);
	}

	for (GfObjHandle ObjHandle : PendingDestroyObjHandles)
	{
		if (GfObjUtil::GetObj(ObjHandle))
		{
			return false;
		}
	}

	GfEventManager::CallPartyChange();

	return true;
}
