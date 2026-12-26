#include "GfSmallComMount.h"

#include "GfMountManager.h"
#include "GfObjCommon.h"
#include "GfReqSmallComManager.h"

GfSmallComHandle GfSmallComMount::Create(GfObjHandle InObjHandle, GfObjMountType InMountType)
{
	return GfReqSmallComManager::AddRequest(mm::New<GfSmallComMount>(MM_TAG_ALLOC(GfMem_Program), InObjHandle, InMountType));
}

GfSmallComMount::GfSmallComMount(GfObjHandle InObjHandle, GfObjMountType InMountType)
	: GfSmallCom(GfSmallComType_Mount)
{
	ObjHandle = InObjHandle;
	MountType = InMountType;
}

bool GfSmallComMount::Update(const fw::UpdateInfo& InUpdateInfo)
{
	GfMountManager::ExecMount(ObjHandle, GfObjMountSlot_Weapon, MountType);

	return true;
}
