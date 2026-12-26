#include "GfSmallComDestroyFieldObj.h"

#include "GfFieldManager.h"
#include "GfReqSmallComManager.h"

GfSmallComHandle GfSmallComDestroyFieldObj::Create()
{
	return GfReqSmallComManager::AddRequest(mm::New<GfSmallComDestroyFieldObj>(MM_TAG_ALLOC(GfMem_Program)));
}

GfSmallComDestroyFieldObj::GfSmallComDestroyFieldObj()
	: GfSmallCom(GfSmallComType_DestroyFieldObj)
{
}

bool GfSmallComDestroyFieldObj::Update(const fw::UpdateInfo& InUpdateInfo)
{
	GfFieldManager::DestroyObj();

	return true;
}
