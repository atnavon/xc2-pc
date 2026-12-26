#include "GfSmallComSetCameraType.h"

#include "GfEventManager.h"
#include "GfReqSmallComManager.h"

GfSmallComHandle GfSmallComSetCameraType::Create(bool bInTargetLock)
{
	return GfReqSmallComManager::AddRequest(mm::New<GfSmallComSetCameraType>(MM_TAG_ALLOC(GfMem_Program), bInTargetLock));
}

GfSmallComSetCameraType::GfSmallComSetCameraType(bool bInTargetLock)
	: GfSmallCom(GfSmallComType_SetCameraType)
{
	bTargetLock = bInTargetLock;
}

bool GfSmallComSetCameraType::Update(const fw::UpdateInfo& InUpdateInfo)
{
	GfEventManager::CallCameraControl(bTargetLock);

	return true;
}
