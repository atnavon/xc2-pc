#include "GfSmallComChangeTarget.h"

#include "GfGameManager.h"
#include "GfReqSmallComManager.h"

GfSmallComHandle GfSmallComChangeTarget::Create(GfObjHandle InObjHandle)
{
	return GfReqSmallComManager::AddRequestParallel(mm::New<GfSmallComChangeTarget>(MM_TAG_ALLOC(GfMem_Program), InObjHandle));
}

GfSmallComChangeTarget::GfSmallComChangeTarget(GfObjHandle InObjHandle)
	: GfSmallCom(GfSmallComType_ChangeTarget)
{
	ObjHandle = InObjHandle;
}

bool GfSmallComChangeTarget::Update(const fw::UpdateInfo& InUpdateInfo)
{
	GfGameManager::SetTarget(ObjHandle);

	return true;
}
