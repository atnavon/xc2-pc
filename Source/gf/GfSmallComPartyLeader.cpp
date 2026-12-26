#include "GfSmallComPartyLeader.h"

#include "GfDataDriver.h"
#include "GfDataObjAcc.h"
#include "GfGameParty.h"
#include "GfPlayFactory.h"
#include "GfReqCommand.h"
#include "GfReqSmallComManager.h"

GfSmallComHandle GfSmallComPartyLeader::Create(GfObjType InObjType, uint32 InObjId)
{
	return GfReqSmallComManager::AddRequest(mm::New<GfSmallComPartyLeader>(MM_TAG_ALLOC(GfMem_Program), InObjType, InObjId));
}

GfSmallComPartyLeader::GfSmallComPartyLeader(GfObjType InObjType, uint32 InObjId)
	: GfSmallCom(GfSmallComType_PartyLeader)
{
	ObjType = InObjType;
	ObjId = InObjId;
}

bool GfSmallComPartyLeader::Update(const fw::UpdateInfo& InUpdateInfo)
{
	if (ObjType == GfObjType_Blade)
	{
		for (uint32 i = 0; i < GF_PARTY_ACTIVE_MAX; ++i)
		{
			GfDataObjAcc DriverDataAcc(GfGameParty::GetHandleDriver(i));

			if (uint32 DriverId = DriverDataAcc.GetId())
			{
				uint32 BladeSlotCount = GfDataDriver::GetBladeSlotCount(DriverId);

				for (uint32 j = 0; j < BladeSlotCount; ++j)
				{
					if (ObjId == DriverDataAcc.GetBladeId(j))
					{
						if (j != DriverDataAcc.GetActiveBladeSlot())
						{
							GfPlayFactory::CreateResetBladeForBladeSwitch(i, j);
						}

						break;
					}
				}
			}
		}
	}

	GfPartySetupParams PartySetupParams;

	PartySetupParams.PartyInfo = GfGameParty::GetCurrentPartyInfo();

	uint32 LeaderPartyIndex = GfGameParty::GetPartyIndex(ObjType, ObjId);

	if (LeaderPartyIndex != NO_INDEX and LeaderPartyIndex != 0)
	{
		mm::Swap(PartySetupParams.PartyInfo.Members[0], PartySetupParams.PartyInfo.Members[LeaderPartyIndex]);
	}

	GfReqCommand::ReqChangeParty(PartySetupParams);

	return true;
}
