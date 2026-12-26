#include "ScriptPluginStatus.h"

#include "ObjectPartyList.h"
#include "StatusManager.h"

#include "gf/GfDataBlade.h"
#include "gf/GfQuestManager.h"

#include "vm/Script.h"

static void Judge(vm::Thread* InThread)
{
	event::StatusJudgeType Type = (event::StatusJudgeType)vm::ArgIntGet(InThread, 1);
	int32 Id = vm::ArgIntOptGet(InThread, 2, 0);
	int32 Value0 = vm::ArgIntOptGet(InThread, 3, 0);
	int32 Value1 = vm::ArgIntOptGet(InThread, 4, 0);
	int32 Value2 = vm::ArgIntOptGet(InThread, 5, 0);

	bool bResult;

	if (not event::StatusManager::Get().Judge(Type, Id, Value0, Value1, Value2, bResult))
	{
		return vm::WaitModeSet(InThread);
	}

	vm::RetValPushBool(InThread, bResult);
}

static void Change(vm::Thread* InThread)
{
	event::StatusChangeType Type = (event::StatusChangeType)vm::ArgIntGet(InThread, 1);
	int32 Id = vm::ArgIntOptGet(InThread, 2, 0);
	int32 Value0 = vm::ArgIntOptGet(InThread, 3, 0);
	int32 Value1 = vm::ArgIntOptGet(InThread, 4, 0);
	int32 Value2 = vm::ArgIntOptGet(InThread, 5, 0);
	const char* String0 = vm::ArgStringOptGet(InThread, 6, "");

	bool bDone = event::StatusManager::Get().Change(Type, Id, Value0, Value1, Value2, String0);

	GfQuestManager::RequestOrderQuestForce();

	if (not bDone)
	{
		return vm::WaitModeSet(InThread);
	}
}

static void GetLeader(vm::Thread* InThread)
{
	uint32 DriverId = event::ObjectPartyList::Get().GetLeaderDriverId();
	uint32 LeaderIndex = 1;

	switch (DriverId)
	{
		case GfDriverId_Rex:
			LeaderIndex = 1;
			break;
		case GfDriverId_Nia:
			LeaderIndex = 2;
			break;
		case GfDriverId_Sieg:
			LeaderIndex = 3;
			break;
		case GfDriverId_Tora:
			LeaderIndex = 4;
			break;
		case GfDriverId_Melef:
			LeaderIndex = 5;
			break;
	}

	vm::RetValPushInt(InThread, LeaderIndex);
}

static void GetPartner(vm::Thread* InThread)
{
	uint32 BladeId = vm::ArgIntOptGet(InThread, 1, 0);
	uint32 DriverId = GfDataBlade::GetCreatorDriverId(BladeId);
	uint32 LeaderIndex = 1;

	switch (DriverId)
	{
		case GfDriverId_Rex:
			LeaderIndex = 1;
			break;
		case GfDriverId_Nia:
			LeaderIndex = 2;
			break;
		case GfDriverId_Sieg:
			LeaderIndex = 3;
			break;
		case GfDriverId_Melef:
			LeaderIndex = 4;
			break;
	}

	vm::RetValPushInt(InThread, LeaderIndex);
}

static vm::PluginFunction Functions[] =
{
	{ "judge", Judge },
	{ "change", Change },
	{ "getLeader", GetLeader },
	{ "getPartner", GetPartner },
	{ nullptr, nullptr },
};

void event::RegisterPluginStatus()
{
	vm::PluginRegister("evt_status", Functions);
}
