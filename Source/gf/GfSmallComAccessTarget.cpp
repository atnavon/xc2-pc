#include "GfSmallComAccessTarget.h"

#include "GfGameManager.h"
#include "GfReqSmallComManager.h"

#include "mm/Path.h"

GfSmallComHandle GfSmallComAccessTarget::Create(GfObjHandle InObjHandle)
{
	return GfReqSmallComManager::AddRequest(mm::New<GfSmallComAccessTarget>(MM_TAG_ALLOC(GfMem_Program), InObjHandle));
}

GfSmallComAccessTarget::GfSmallComAccessTarget(GfObjHandle InObjHandle)
	: GfSmallCom(GfSmallComType_AccessTarget)
{
	ObjHandle = InObjHandle;
}

bool GfSmallComAccessTarget::Update(const fw::UpdateInfo& InUpdateInfo)
{
	GfGameManager::SetAccessTarget(ObjHandle);

	return true;
}
