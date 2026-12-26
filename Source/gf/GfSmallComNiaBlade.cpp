#include "GfSmallComNiaBlade.h"

#include "GfAppendHandles.h"
#include "GfDataBlade.h"
#include "GfDataDriver.h"
#include "GfGameParty.h"
#include "GfGameRide.h"
#include "GfGameUtil.h"
#include "GfMountManager.h"
#include "GfObjAcc.h"
#include "GfObjCommon.h"
#include "GfPauseManager.h"
#include "GfReqCommand.h"
#include "GfReqSmallComManager.h"

#include "mm/Path.h"

GfSmallComHandle GfSmallComNiaBlade::Create(bool bInEnable)
{
	return GfReqSmallComManager::AddRequest(mm::New<GfSmallComNiaBlade>(MM_TAG_ALLOC(GfMem_Program), bInEnable));
}

GfSmallComNiaBlade::GfSmallComNiaBlade(bool bInEnable)
	: GfSmallCom(GfSmallComType_NiaBlade)
{
	bEnable = bInEnable;
}

bool GfSmallComNiaBlade::Update(const fw::UpdateInfo& InUpdateInfo)
{
	GfPartySetupParams Params;

	if (bEnable)
	{
		Params.PositionInfo = GfGameParty::GetCurrentPartyPosition();

		if (GfGameRide::IsRideOnPair())
		{
			GfGameRide::SetRideOn(false);
		}

		Params.PartyInfo = GfGameParty::GetCurrentPartyInfo();

		if (GfDataBlade::IsActivateUnuse(GfBladeId_Nia))
		{
			GfDataBlade::SetActivateReserve(GfBladeId_Nia);
		}

		if (GfDataDriver::IsActivateUnuse(GfDriverId_Nia))
		{
			return true;
		}

		uint32 BladeSlotCount = GfDataDriver::GetBladeSlotCount(GfDriverId_Nia);

		for (uint32 i = 0; i < BladeSlotCount; ++i)
		{
			if (uint32 BladeId = GfDataDriver::GetBladeId(GfDriverId_Nia, i))
			{
				GfDataDriver::UnsetBlade(BladeId);
			}
		}

		GfDataDriver::SetActivateUnuse(GfDriverId_Nia);

		uint32 NiaPartyIndex = 0;

		for (uint32 i = 0; i < GF_PARTY_MAX; ++i)
		{
			if (Params.PartyInfo.Members[i].DriverId == GfDriverId_Nia)
			{
				Params.PartyInfo.Members[i] = GfPartyMemberInfo();
				NiaPartyIndex = i;
			}
		}

		if (NiaPartyIndex < GF_PARTY_ACTIVE_MAX)
		{
			bool bPartyEmpty = true;

			for (uint32 i = 0; i < GF_PARTY_ACTIVE_MAX; ++i)
			{
				if (Params.PartyInfo.Members[i].DriverId)
				{
					bPartyEmpty = false;

					break;
				}
			}

			if (bPartyEmpty)
			{
				for (uint32 i = GF_PARTY_ACTIVE_MAX; i < GF_PARTY_MAX; ++i)
				{
					if (Params.PartyInfo.Members[i].DriverId)
					{
						Params.PartyInfo.Members[0] = Params.PartyInfo.Members[i];
						Params.PartyInfo.Members[i] = GfPartyMemberInfo();

						break;
					}
				}
			}
		}
	}
	else
	{
		if (GfDataBlade::GetDriverId(GfBladeId_Nia) == GfDriverId_Rex)
		{
			GfDataDriver::UnsetBlade(GfBladeId_Nia);
		}

		if (GfDataDriver::IsActivateUnuse(GfDriverId_Nia))
		{
			GfDataDriver::SetActivateReserve(GfDriverId_Nia, NO_INDEX);
		}

		if (GfDataBlade::IsActivateUnuse(GfBladeId_Nia))
		{
			return true;
		}

		bool bAllBladeSet = true;

		for (uint32 i = 0; i < GF_DRIVER_BLADE_SLOT_MAX; ++i)
		{
			if (not GfDataDriver::GetBladeId(GfDriverId_Nia, i))
			{
				bAllBladeSet = false;

				break;
			}
		}

		if (GfDataBlade::IsActivateReserve(GfBladeId_Byakko))
		{
			if (bAllBladeSet)
			{
				GfDataDriver::UnsetBlade(GfDataDriver::GetBladeId(GfDriverId_Nia, 2));
			}

			GfGameUtil::EquipDriverBladeForce(GfDriverId_Nia);
		}
		else if (not bAllBladeSet)
		{
			GfGameUtil::EquipDriverBladeForce(GfDriverId_Nia);
		}

		uint32 PrevDriverId = GfDataBlade::GetDriverId(GfBladeId_Nia);

		GfDataBlade::SetActivateUnuse(GfBladeId_Nia);

		Params.PartyInfo = GfGameParty::GetCurrentPartyInfo();

		for (uint32 i = 0; i < GF_PARTY_MAX; ++i)
		{
			if (Params.PartyInfo.Members[i].DriverId == PrevDriverId)
			{
				for (uint32 j = 0; j < GF_DRIVER_BLADE_SLOT_MAX; ++j)
				{
					if (Params.PartyInfo.Members[i].BladeIds[j] == GfBladeId_Nia)
					{
						Params.PartyInfo.Members[i].BladeIds[j] = 0;

						break;
					}
				}

				break;
			}
		}

		static constexpr uint32 InsertPartyIndices[] = { 3, 4, 0, 1, 2 };

		for (uint32 i = 0; i < mm::CountOf(InsertPartyIndices); ++i)
		{
			uint32 PartyIndex = InsertPartyIndices[i];

			if (not Params.PartyInfo.Members[PartyIndex].DriverId)
			{
				Params.PartyInfo.Members[PartyIndex].DriverId = GfDriverId_Nia;

				uint32 BladeSlotCount = GfDataDriver::GetBladeSlotCount(GfDriverId_Nia);

				for (uint32 j = 0; j < BladeSlotCount; ++j)
				{
					Params.PartyInfo.Members[PartyIndex].BladeIds[j] = GfDataDriver::GetBladeId(GfDriverId_Nia, j);
				}

				break;
			}
		}
	}

	GfReqCommand::ReqChangeParty(Params);

	return true;
}
