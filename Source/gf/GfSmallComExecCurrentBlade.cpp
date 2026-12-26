#include "GfSmallComExecCurrentBlade.h"

#include "GfDataBlade.h"
#include "GfDataDriver.h"
#include "GfDataObjAcc.h"
#include "GfGameParty.h"
#include "GfGameUtil.h"
#include "GfObjUtil.h"
#include "GfReqCommand.h"
#include "GfReqSmallComManager.h"

GfSmallComHandle GfSmallComExecCurrentBlade::Create(uint32 InBladeId)
{
	return GfReqSmallComManager::AddRequest(mm::New<GfSmallComExecCurrentBlade>(MM_TAG_ALLOC(GfMem_Program), InBladeId));
}

GfSmallComExecCurrentBlade::GfSmallComExecCurrentBlade(uint32 InBladeId)
	: GfSmallCom(GfSmallComType_ExecCurrentBlade)
{
	BladeId = InBladeId;
}

bool GfSmallComExecCurrentBlade::Update(const fw::UpdateInfo& InUpdateInfo)
{
	uint32 DriverId = GfDataBlade::GetDriverId(BladeId);

	if (not DriverId)
	{
		return true;
	}

	uint32 BladeSlot = GfDataDriver::GetBladeSlot(DriverId, BladeId);

	if (BladeSlot == NO_INDEX)
	{
		return true;
	}

	GfObjHandle DriverObjHandle = GfGameParty::GetHandleDriverById(DriverId);

	if (GfObjUtil::IsValid(DriverObjHandle))
	{
		GfGameUtil::SetActiveBladeSlot(DriverObjHandle, BladeSlot);

		GfPartySetupParams PartySetupParams;

		PartySetupParams.PartyInfo = GfGameParty::GetCurrentPartyInfo();

		GfReqCommand::ReqChangeParty(PartySetupParams);
	}
	else
	{
		GfDataObjAcc DriverDataAcc(GfObjType_Driver, DriverId);

		DriverDataAcc.SetActiveBladeSlot(BladeSlot);
	}

	return true;
}
