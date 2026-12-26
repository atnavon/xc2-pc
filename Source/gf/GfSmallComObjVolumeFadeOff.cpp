#include "GfSmallComObjVolumeFadeOff.h"

#include "GfObjUtil.h"
#include "GfReqSmallComManager.h"

GfSmallComHandle GfSmallComObjVolumeFadeOff::Create(GfObjHandle InObjHandle)
{
	if (not InObjHandle)
	{
		return GfSmallComHandle();
	}

	return GfReqSmallComManager::AddRequestParallel(mm::New<GfSmallComObjVolumeFadeOff>(MM_TAG_ALLOC(GfMem_Program), InObjHandle));
}

GfSmallComObjVolumeFadeOff::GfSmallComObjVolumeFadeOff(GfObjHandle InObjHandle)
	: GfSmallCom(GfSmallComType_ObjVolumeFadeOff)
{
	ObjHandle = InObjHandle;
}

bool GfSmallComObjVolumeFadeOff::Update(const fw::UpdateInfo& InUpdateInfo)
{
	GfObjUtil::SetFlag(ObjHandle, GfObjFlag_VolumeFadeControl, false);

	return true;
}
