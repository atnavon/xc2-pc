#include "GfSmallComPartyChange.h"

#include "GfDataBlade.h"
#include "GfDataDriver.h"
#include "GfDataObjAcc.h"
#include "GfEventManager.h"
#include "GfGameManager.h"
#include "GfGameParty.h"
#include "GfGameUtil.h"
#include "GfMenuObjUtil.h"
#include "GfReqCommand.h"
#include "GfReqSmallComManager.h"
#include "GfSmallComExecCurrentBlade.h"

#include "mm/InlineQueue.h"

enum GfPartyChangeType : uint32
{
	GfPartyChangeType_None,
	GfPartyChangeType_AddBlade,
	GfPartyChangeType_RemoveBlade,
	GfPartyChangeType_AddDriver,
	GfPartyChangeType_RemoveDriver,
	GfPartyChangeType_SetCurrentBlade,
};

struct GfPartyChangeInfo
{
	GfPartyChangeType Type;
	uint32 DriverId = 0;
	uint32 BladeId = 0;
	uint32 BladeSlot = NO_INDEX;
	bool bReserve = true;
	bool bRelease = false;
	bool bSetCurrent = false;
	bool bToraBladeFollow = true;
};

static mm::InlineQueue<GfPartyChangeInfo, 16> PartyChangeInfos;

GfSmallComHandle GfSmallComPartyChange::Create()
{
	if (GfSmallComPartyChange::GetPtr())
	{
		return GfSmallComHandle();
	}

	return GfReqSmallComManager::AddRequest(mm::New<GfSmallComPartyChange>(MM_TAG_ALLOC(GfMem_Program)));
}

void GfSmallComPartyChange::AddBlade(uint32 InBladeId, uint32 InDriverId, uint32 InBladeSlot)
{
	if (not InBladeId)
	{
		return;
	}

	GfPartyChangeInfo& PartyChangeInfo = PartyChangeInfos.PushBack();

	PartyChangeInfo.Type = GfPartyChangeType_AddBlade;
	PartyChangeInfo.BladeId = GfDataBlade::GetActCommonBladeIdFromTemplate(InBladeId);
	PartyChangeInfo.DriverId = InDriverId;
	PartyChangeInfo.BladeSlot = InBladeSlot;

	GfSmallComPartyChange::Create();
}

void GfSmallComPartyChange::RemoveBlade(uint32 InDriverId, uint32 InBladeSlot, bool bInReserve)
{
	GfDataObjAcc DriverDataAcc(GfObjType_Driver, InDriverId);

	if (uint32 BladeId = DriverDataAcc.GetBladeId(InBladeSlot))
	{
		RemoveBlade(BladeId, bInReserve);
	}
}

void GfSmallComPartyChange::RemoveBlade(uint32 InBladeId, bool bInReserve)
{
	if (not InBladeId)
	{
		return;
	}

	GfPartyChangeInfo& PartyChangeInfo = PartyChangeInfos.PushBack();

	PartyChangeInfo.Type = GfPartyChangeType_RemoveBlade;
	PartyChangeInfo.BladeId = InBladeId;
	PartyChangeInfo.bReserve = bInReserve;

	GfSmallComPartyChange::Create();
}

void GfSmallComPartyChange::AddDriver(uint32 InDriverId)
{
	GfPartyChangeInfo& PartyChangeInfo = PartyChangeInfos.PushBack();

	PartyChangeInfo.Type = GfPartyChangeType_AddDriver;
	PartyChangeInfo.DriverId = InDriverId;
	PartyChangeInfo.bToraBladeFollow = InDriverId != GfDriverId_Tora;

	if (InDriverId == GfDriverId_Nia)
	{
		RemoveBlade(GfBladeId_Nia, false);
	}

	GfSmallComPartyChange::Create();
}

void GfSmallComPartyChange::RemoveDriver(uint32 InDriverId, bool bInReserve)
{
	GfPartyChangeInfo& PartyChangeInfo = PartyChangeInfos.PushBack();

	PartyChangeInfo.Type = GfPartyChangeType_RemoveDriver;
	PartyChangeInfo.DriverId = InDriverId;
	PartyChangeInfo.bReserve = bInReserve;

	GfSmallComPartyChange::Create();
}

void GfSmallComPartyChange::SetCurrentBlade(uint32 InBladeId)
{
	if (PartyChangeInfos.IsEmpty())
	{
		GfSmallComExecCurrentBlade::Create(InBladeId);

		return;
	}

	for (GfPartyChangeInfo& PartyChangeInfo : PartyChangeInfos)
	{
		if (PartyChangeInfo.Type == GfPartyChangeType_AddBlade and PartyChangeInfo.BladeId == InBladeId)
		{
			PartyChangeInfo.bSetCurrent = true;

			return;
		}
	}

	GfPartyChangeInfo& PartyChangeInfo = PartyChangeInfos.PushBack();

	PartyChangeInfo.Type = GfPartyChangeType_SetCurrentBlade;
	PartyChangeInfo.BladeId = InBladeId;
}

void GfSmallComPartyChange::SetToraBladeFollow()
{
	for (GfPartyChangeInfo& PartyChangeInfo : PartyChangeInfos)
	{
		if (PartyChangeInfo.Type == GfPartyChangeType_AddDriver and PartyChangeInfo.DriverId == GfDriverId_Tora)
		{
			PartyChangeInfo.bToraBladeFollow = true;

			return;
		}
	}
}

GfSmallComPartyChange::GfSmallComPartyChange()
	: GfSmallCom(GfSmallComType_PartyChange)
{
}

bool GfSmallComPartyChange::Update(const fw::UpdateInfo& InUpdateInfo)
{
	bool bPartyChange = false;
	bool bNoToraBladeFollow = true;
	bool bBladeRemove = false;

	for (const GfPartyChangeInfo& PartyChangeInfo : PartyChangeInfos)
	{
		if (PartyChangeInfo.Type == GfPartyChangeType_RemoveDriver)
		{
			if (PartyChangeInfo.bReserve)
			{
				bPartyChange |= GfDataDriver::SetActivateReserve(PartyChangeInfo.DriverId, NO_INDEX);
			}
			else
			{
				bPartyChange |= GfDataDriver::SetActivateUnuse(PartyChangeInfo.DriverId);
			}
		}
		else if (PartyChangeInfo.Type == GfPartyChangeType_AddDriver)
		{
			bPartyChange |= GfDataDriver::SetActivateParty(PartyChangeInfo.DriverId, NO_INDEX);

			if (PartyChangeInfo.DriverId == GfDriverId_Tora)
			{
				bNoToraBladeFollow = not PartyChangeInfo.bToraBladeFollow;
			}
		}
	}

	for (const GfPartyChangeInfo& PartyChangeInfo : PartyChangeInfos)
	{
		if (PartyChangeInfo.Type == GfPartyChangeType_RemoveBlade)
		{
			if (PartyChangeInfo.bReserve)
			{
				GfGameUtil::ExecBladeActivateReserve(PartyChangeInfo.BladeId);
			}
			else
			{
				GfGameUtil::ExecBladeActivateUnuse(PartyChangeInfo.BladeId, PartyChangeInfo.bRelease);
			}

			bBladeRemove = true;
			bPartyChange = true;
		}
		else if (PartyChangeInfo.Type == GfPartyChangeType_AddBlade)
		{
			if (PartyChangeInfo.BladeId == GfBladeId_Kubira_Powered and not GfDataBlade::IsAttachedParty(GfBladeId_Kubira_Powered))
			{
				GfDataBlade::SetCreatorDriverId(GfBladeId_Kubira_Powered, GfDataBlade::GetCreatorDriverId(GfBladeId_Kubira));
			}

			uint32 BladeSlotCount = GfMenuObjUtil::GetBladeSlotCount();

			if (BladeSlotCount == GF_DRIVER_BLADE_SLOT_MAX)
			{
				BladeSlotCount = 0;
			}

			if (GfDataBlade::SetActivateDriver(PartyChangeInfo.BladeId, PartyChangeInfo.BladeSlot, PartyChangeInfo.DriverId, BladeSlotCount))
			{
				if (PartyChangeInfo.DriverId == GfDriverId_Rex
					and GfGameManager::IsRexAwakening()
					and GfDataBlade::GetCreatorDriverId(PartyChangeInfo.BladeId) != GfDriverId_Rex
					and GfDataBlade::IsEnableEngageRex(PartyChangeInfo.BladeId))
				{
					GfDataBlade::SetEnableEngageRex(PartyChangeInfo.BladeId, true);
				}

				bPartyChange = true;
			}

			if (PartyChangeInfo.bSetCurrent)
			{
				uint32 DriverId = GfDataBlade::GetDriverId(PartyChangeInfo.BladeId);
				uint32 BladeSlot = PartyChangeInfo.BladeSlot;

				if (BladeSlot == NO_INDEX)
				{
					BladeSlot = GfDataDriver::GetBladeSlot(DriverId, PartyChangeInfo.BladeId);
				}

				GfDataObjAcc DriverDataAcc(GfObjType_Driver, DriverId);

				DriverDataAcc.SetActiveBladeSlot(BladeSlot);
			}
		}
	}

	for (const GfPartyChangeInfo& PartyChangeInfo : PartyChangeInfos)
	{
		if (PartyChangeInfo.Type == GfPartyChangeType_SetCurrentBlade)
		{
			uint32 DriverId = GfDataBlade::GetDriverId(PartyChangeInfo.BladeId);
			GfDataObjAcc DriverDataAcc(GfObjType_Driver, DriverId);

			if (DriverDataAcc.IsValid())
			{
				uint32 BladeSlot = GfDataDriver::GetBladeSlot(DriverId, PartyChangeInfo.BladeId);

				if (BladeSlot != NO_INDEX)
				{
					DriverDataAcc.SetActiveBladeSlot(BladeSlot);
				}
			}
		}
	}

	bool bRecreateParty = false;

	if (bPartyChange)
	{
		GfGameUtil::ExecPartyBladeFollow(false, bNoToraBladeFollow);

		bRecreateParty = true;
	}
	else
	{
		bool bScenarioMaskMismatch = GfGameParty::IsExistMismatchScenarioMask();
		bool bPartyBladeFollowChange = GfGameUtil::ExecPartyBladeFollow(false, bNoToraBladeFollow);

		if (not bScenarioMaskMismatch and not bPartyBladeFollowChange)
		{
			if (bBladeRemove)
			{
				GfEventManager::CallPartyChange();
			}
		}
		else
		{
			bRecreateParty = true;
		}
	}

	if (bRecreateParty)
	{
		GfPartySetupParams PartySetupParams;

		PartySetupParams.PartyInfo = GfGameParty::GetCurrentPartyInfo();

		GfReqCommand::ReqChangeParty(PartySetupParams);
	}

	PartyChangeInfos.Clear();

	return true;
}
