#include "GfSmallComSetBlade.h"

#include "GfDataDriver.h"
#include "GfGameManager.h"
#include "GfGameParty.h"
#include "GfObjCommon.h"
#include "GfReqCommand.h"
#include "GfReqSmallComManager.h"

GfSmallComHandle GfSmallComSetBlade::Create(const GfSetBladeParams& InParams)
{
	if (not InParams.DriverId)
	{
		return GfSmallComHandle();
	}

	return GfReqSmallComManager::AddRequestParallel(mm::New<GfSmallComSetBlade>(MM_TAG_ALLOC(GfMem_Program), InParams));
}

GfSmallComSetBlade::GfSmallComSetBlade(const GfSetBladeParams& InParams)
	: GfSmallCom(GfSmallComType_SetBlade)
{
	Params = InParams;
}

bool GfSmallComSetBlade::Update(const fw::UpdateInfo& InUpdateInfo)
{
	uint32 PartyIndex = GfGameParty::GetDriverPartyIndex(Params.DriverId);
	GfPartySetupParams PartySetupParams;
	GfPartyInfo& PartyInfo = PartySetupParams.PartyInfo;
	GfPartyMemberInfo& PartyMemberInfo = PartySetupParams.PartyInfo.Members[PartyIndex];

	PartyInfo = GfGameParty::GetCurrentPartyInfo();

	for (uint32 i = 0; i < GF_DRIVER_BLADE_SLOT_MAX_WITH_RULE; ++i)
	{
		PartyMemberInfo.BladeIds[i] = Params.BladeIds[i];
	}

	uint32 NewActiveBladeId = Params.ActiveBladeId;

	PartyMemberInfo.BladeSlot = NO_INDEX;

	for (uint32 i = 0; i < GF_DRIVER_BLADE_SLOT_MAX_WITH_RULE; ++i)
	{
		if (Params.BladeIds[i] == NewActiveBladeId)
		{
			PartyMemberInfo.BladeSlot = i;

			break;
		}
	}

	if (PartyMemberInfo.BladeSlot == NO_INDEX)
	{
		uint32 CurActiveBladeId = GfDataDriver::GetBladeId(Params.DriverId, NO_INDEX);

		if (CurActiveBladeId)
		{
			for (uint32 i = 0; i < GF_DRIVER_BLADE_SLOT_MAX_WITH_RULE; ++i)
			{
				if (Params.BladeIds[i] == CurActiveBladeId)
				{
					PartyMemberInfo.BladeSlot = i;

					NewActiveBladeId = CurActiveBladeId;

					break;
				}
			}
		}
	}

	if (PartyMemberInfo.BladeSlot == NO_INDEX)
	{
		for (uint32 i = 0; i < GF_DRIVER_BLADE_SLOT_MAX_WITH_RULE; ++i)
		{
			if (Params.BladeIds[i])
			{
				PartyMemberInfo.BladeSlot = i;

				NewActiveBladeId = Params.BladeIds[i];

				break;
			}
		}
	}

	GfReqCommand::ReqChangeParty(PartySetupParams);

	return true;
}
