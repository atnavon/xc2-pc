#include "GfScriptPluginParty.h"

#include "GfBdat_CHR_Dr.h"
#include "GfDataBlade.h"
#include "GfDataDriver.h"
#include "GfDataHana.h"
#include "GfDataMercenaries.h"
#include "GfGameManager.h"
#include "GfGameMercenaries.h"
#include "GfGameParty.h"
#include "GfGameUtil.h"
#include "GfPlayFactory.h"
#include "GfSmallComCurrentBlade.h"
#include "GfSmallComPartyChange.h"
#include "GfSmallComSoloRex.h"

#include "vm/Script.h"

static void SetBladeEnable(vm::Thread* InThread)
{
	uint32 BladeId = vm::ArgIntGet(InThread, 1);
	uint32 DriverId = vm::ArgIntOptGet(InThread, 2, 0);

	if (DriverId == GfDriverId_Rex_Helmet)
	{
		DriverId = GfDriverId_Rex;
	}

	uint32 BladeSlot = NO_INDEX;

	if (GfDataBlade::IsRegularBlade(BladeId))
	{
		if (BladeId == GfBladeId_Pneuma)
		{
			BladeSlot = GF_DRIVER_BLADE_SLOT_PNEUMA;
		}
		else if (not GfDataBlade::IsRegularBlade(GfDataDriver::GetBladeId(DriverId, 0)))
		{
			BladeSlot = 0;
		}
	}

	uint32 CreatorDriverId = GfDataBlade::GetCreatorDriverId(BladeId);
	bool bRemove = false;

	if (GfDataBlade::IsRareBlade(BladeId)
		and CreatorDriverId
		and not GfDataBlade::IsDummyBlade(BladeId)
		and GfDataDriver::IsActivateUnuse(CreatorDriverId)
		and not GfDataBlade::IsEnableEngageRex(BladeId))
	{
		bRemove = true;
	}
	else if (GfDataHana::IsValid(BladeId)
		and (GfDataBlade::IsActivateMercenaryTeam(GfBladeId_HanaJS) or GfDataBlade::IsActivateMercenaryTeam(GfBladeId_HanaJK) or GfDataBlade::IsActivateMercenaryTeam(GfBladeId_HanaJD)))
	{
		bRemove = true;
	}

	if (bRemove)
	{
		GfSmallComPartyChange::RemoveBlade(BladeId, true);
	}
	else
	{
		GfSmallComPartyChange::AddBlade(BladeId, DriverId, BladeSlot);
	}
}

static void SetBladeDisable(vm::Thread* InThread)
{
	uint32 BladeId = vm::ArgIntGet(InThread, 1);
	bool bReserve = vm::ArgBoolOptGet(InThread, 2, true);

	GfSmallComPartyChange::RemoveBlade(BladeId, bReserve);
}

static void SetDriverEnable(vm::Thread* InThread)
{
	uint32 DriverId = vm::ArgIntGet(InThread, 1);
	bool bDefaultBlade = vm::ArgBoolOptGet(InThread, 2, true);

	if (DriverId == GfDriverId_Nia)
	{
		if (GfDataBlade::IsActivateMercenaryTeam(GfBladeId_Nia))
		{
			GfGameUtil::ExecEquipMercenariesBlade(0, GfBladeId_Nia, false);
		}

		if (GfDataBlade::GetDriverId(GfBladeId_Nia) == GfDriverId_Rex)
		{
			GfDataDriver::UnsetBlade(GfBladeId_Nia);
		}

		if (GfDataDriver::IsActivateUnuse(GfDriverId_Nia))
		{
			GfDataDriver::SetActivateReserve(GfDriverId_Nia, NO_INDEX);
		}

		if (not GfDataBlade::IsActivateUnuse(GfBladeId_Nia))
		{
			GfGameUtil::EquipDriverBladeForce(GfDriverId_Nia);
			GfDataBlade::SetActivateUnuse(GfBladeId_Nia);
		}
	}

	if (bDefaultBlade)
	{
		GfBladeIdList BladeIds;

		if (not GfDataBlade::GetListDriver(BladeIds, DriverId))
		{
			if (uint32 BladeId = CHR_Dr_DefBlade1(DriverId))
			{
				GfSmallComPartyChange::AddBlade(BladeId, DriverId, NO_INDEX);
			}
		}
	}
	else
	{
		uint32 BladeSlotCount = GfDataDriver::GetBladeSlotCount(DriverId);

		for (uint32 i = 0; i < BladeSlotCount; ++i)
		{
			if (uint32 BladeId = GfDataDriver::GetBladeId(DriverId, i))
			{
				GfSmallComPartyChange::RemoveBlade(BladeId, false);
			}
		}
	}

	GfSmallComPartyChange::AddDriver(DriverId);
	GfSmallComPartyChange::SetToraBladeFollow();
}

static void SetDriverDisable(vm::Thread* InThread)
{
	uint32 DriverId = vm::ArgIntGet(InThread, 1);
	bool bReserve = vm::ArgBoolOptGet(InThread, 2, true);

	GfSmallComPartyChange::RemoveDriver(DriverId, bReserve);
}

static void SetDriverAway(vm::Thread* InThread)
{
	uint32 DriverId = vm::ArgIntGet(InThread, 1);
	bool bEnable = vm::ArgBoolGet(InThread, 2);

	GfDataDriver::SetScenarioMask(DriverId, bEnable);
}

static void StartBattle(vm::Thread* InThread)
{
	bool bIdle = vm::ArgBoolOptGet(InThread, 1, true);

	GfPlayFactory::CreateBattleStart(bIdle);
}

static void SetBladeCreator(vm::Thread* InThread)
{
	uint32 BladeId = vm::ArgIntGet(InThread, 1);
	uint32 DriverId = vm::ArgIntGet(InThread, 2);

	GfDataBlade::SetCreatorDriverId(BladeId, DriverId);
}

static void SetCurrentBlade(vm::Thread* InThread)
{
	uint32 BladeId = vm::ArgIntGet(InThread, 1);

	GfSmallComCurrentBlade::Create(BladeId);
}

static void SetHomuraHikari(vm::Thread* InThread)
{
	bool bHomura = vm::ArgBoolGet(InThread, 1);

	GfGameUtil::ChangeHikariCurrent(not bHomura);
}

static void SetMaxGauge(vm::Thread* InThread)
{
	GfGameUtil::SetMaxPartyGauge();
}

static void SetSoloRex(vm::Thread* InThread)
{
	bool bEnable = vm::ArgBoolGet(InThread, 1);

	GfSmallComSoloRex::Create(bEnable);
}

static void SetPartyChange10010(vm::Thread* InThread)
{
	GfGameUtil::SetPartyChange10010();
}

static void SetPartyChange10020(vm::Thread* InThread)
{
	GfGameUtil::SetPartyChange10020();
}

static void ChangeKubira(vm::Thread* InThread)
{
	GfGameUtil::ChangeKubira();
}

static void SetBladeLeader(vm::Thread* InThread)
{
	uint32 BladeId = vm::ArgIntGet(InThread, 1);

	if (GfDataBlade::IsActivateUnuse(BladeId))
	{
		uint32 DriverId = GfGameParty::GetDriverId(0);

		GfDataBlade::SetCreatorDriverId(BladeId, DriverId);
		GfDataBlade::SetEnableEngageRex(BladeId, false);
		GfSmallComPartyChange::AddBlade(BladeId, DriverId, NO_INDEX);
	}
}

static vm::PluginFunction Functions[] =
{
	{ "setBladeEnable", SetBladeEnable },
	{ "setBladeDisable", SetBladeDisable },
	{ "setDriverEnable", SetDriverEnable },
	{ "setDriverDisable", SetDriverDisable },
	{ "setDriverAway", SetDriverAway },
	{ "startBattle", StartBattle },
	{ "setBladeCreator", SetBladeCreator },
	{ "setCurrentBlade", SetCurrentBlade },
	{ "setHomuraHikari", SetHomuraHikari },
	{ "setMaxGauge", SetMaxGauge },
	{ "setSoloRex", SetSoloRex },
	{ "setPartyChange10010", SetPartyChange10010 },
	{ "setPartyChange10020", SetPartyChange10020 },
	{ "changeKubira", ChangeKubira },
	{ "setBladeLeader", SetBladeLeader },
	{ nullptr, nullptr },
};

void gf::GfRegisterPluginParty()
{
	vm::PluginRegister("pt", Functions);
}
