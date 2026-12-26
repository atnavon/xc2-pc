#include "GfSmallComCurrentBlade.h"

#include "GfDataBlade.h"
#include "GfDataDriver.h"
#include "GfReqSmallComManager.h"
#include "GfSmallComPartyChange.h"

GfSmallComHandle GfSmallComCurrentBlade::Create(uint32 InBladeId)
{
	GfSmallComPartyChange::SetCurrentBlade(InBladeId);

	return GfReqSmallComManager::AddRequest(mm::New<GfSmallComCurrentBlade>(MM_TAG_ALLOC(GfMem_Program), InBladeId));
}

GfSmallComCurrentBlade::GfSmallComCurrentBlade(uint32 InBladeId)
	: GfSmallCom(GfSmallComType_CurrentBlade)
{
	BladeId = InBladeId;
}

bool GfSmallComCurrentBlade::Update(const fw::UpdateInfo& InUpdateInfo)
{
	uint32 BladeSlot = GfDataBlade::GetBladeSlot(BladeId);
	uint32 DriverId = GfDataBlade::GetDriverId(BladeId);

	if (DriverId and BladeSlot != NO_INDEX)
	{
		GfDataDriver::SetActiveBladeSlot(DriverId, BladeSlot, true);
	}

	if (BladeId == GfBladeId_Hikari)
	{
		GfDataBlade::SetHikariCurrent(true);
	}
	else if (BladeId == GfBladeId_Homura)
	{
		GfDataBlade::SetHikariCurrent(false);
	}

	return true;
}
