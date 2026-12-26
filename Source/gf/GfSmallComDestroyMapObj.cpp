#include "GfSmallComDestroyMapObj.h"

#include "GfMapManager.h"
#include "GfReqSmallComManager.h"

GfSmallComHandle GfSmallComDestroyMapObj::Create()
{
	return GfReqSmallComManager::AddRequest(mm::New<GfSmallComDestroyMapObj>(MM_TAG_ALLOC(GfMem_Program)));
}

GfSmallComDestroyMapObj::GfSmallComDestroyMapObj()
	: GfSmallCom(GfSmallComType_DestroyMapObj)
{
}

bool GfSmallComDestroyMapObj::Update(const fw::UpdateInfo& InUpdateInfo)
{
	GfMapManager::DestroyObj();

	return true;
}
