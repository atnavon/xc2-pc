#include "GfSmallComAddWp.h"

#include "GfGameUtil.h"
#include "GfReqSmallComManager.h"

GfSmallComHandle GfSmallComAddWp::Create(uint32 InDriverId, uint32 InWeaponTypeId, int32 InAmount)
{
	if (InAmount == 0)
	{
		return GfSmallComHandle();
	}

	return GfReqSmallComManager::AddRequestParallel(mm::New<GfSmallComAddWp>(MM_TAG_ALLOC(GfMem_Program), InDriverId, InWeaponTypeId, InAmount));
}

GfSmallComAddWp::GfSmallComAddWp(uint32 InDriverId, uint32 InWeaponTypeId, int32 InAmount)
	: GfSmallCom(GfSmallComType_AddWp)
{
	DriverId = InDriverId;
	WeaponTypeId = InWeaponTypeId;
	Amount = InAmount;
}

bool GfSmallComAddWp::Update(const fw::UpdateInfo& InUpdateInfo)
{
	GfGameUtil::AddWeaponPoint(DriverId, WeaponTypeId, Amount);

	return true;
}
