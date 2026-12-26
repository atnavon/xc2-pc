#include "GfScriptPluginField.h"

#include "GfDataFlags.h"
#include "GfDataUtil.h"
#include "GfFieldTime.h"
#include "GfFieldWeather.h"
#include "GfGameCondition.h"
#include "GfItemUtil.h"
#include "GfReqCommand.h"
#include "GfScriptCamera.h"
#include "GfScriptManager.h"
#include "GfShipRollCamPlugin.h"
#include "GfSmallComAddMoney.h"
#include "GfSmallComSetFlag.h"

#include "vm/Script.h"

static void GetScenario(vm::Thread* InThread)
{
	vm::RetValPushInt(InThread, GfDataUtil::GetScenario());
}

static void SetScenario(vm::Thread* InThread)
{
	uint32 Scenario = vm::ArgIntGet(InThread, 1);

	GfSmallComSetFlag::Create(16, GfFlag16_Scenario, Scenario);
}

static void GetTime(vm::Thread* InThread)
{
	uint32 Hour = GfFieldTime::GetHour();

	vm::RetValPushInt(InThread, Hour);
}

static void SetTime(vm::Thread* InThread)
{
	uint32 Hour = vm::ArgIntGet(InThread, 1);
	uint32 Minute = vm::ArgIntGet(InThread, 2);

	GfFieldTime::SetTime(Hour, Minute);
}

static void StopTime(vm::Thread* InThread)
{
	bool bStop = vm::ArgBoolOptGet(InThread, 1, false);

	GfFieldTime::SetFieldScriptTimeStop(bStop);
}

static void SetWeather(vm::Thread* InThread)
{
	GfWeatherType WeatherType = (GfWeatherType)vm::ArgIntOptGet(InThread, 1, GfWeatherType_None);
	bool bTimed = vm::ArgBoolOptGet(InThread, 2, false);

	GfFieldWeather::SetWeatherType(WeatherType, bTimed);
}

static void SetFlag1(vm::Thread* InThread)
{
	uint32 Index = vm::ArgIntGet(InThread, 1);
	uint32 Value = vm::ArgIntGet(InThread, 2);

	GfSmallComSetFlag::Create(1, Index, Value);
}

static void GetFlag1(vm::Thread* InThread)
{
	uint32 Index = vm::ArgIntGet(InThread, 1);

	vm::RetValPushInt(InThread, GfDataFlags::GetSize(1, Index));
}

static void SetFlag2(vm::Thread* InThread)
{
	uint32 Index = vm::ArgIntGet(InThread, 1);
	uint32 Value = vm::ArgIntGet(InThread, 2);

	GfSmallComSetFlag::Create(2, Index, Value);
}

static void GetFlag2(vm::Thread* InThread)
{
	uint32 Index = vm::ArgIntGet(InThread, 1);

	vm::RetValPushInt(InThread, GfDataFlags::GetSize(2, Index));
}

static void SetFlag4(vm::Thread* InThread)
{
	uint32 Index = vm::ArgIntGet(InThread, 1);
	uint32 Value = vm::ArgIntGet(InThread, 2);

	GfSmallComSetFlag::Create(4, Index, Value);
}

static void GetFlag4(vm::Thread* InThread)
{
	uint32 Index = vm::ArgIntGet(InThread, 1);

	vm::RetValPushInt(InThread, GfDataFlags::GetSize(4, Index));
}

static void SetFlag8(vm::Thread* InThread)
{
	uint32 Index = vm::ArgIntGet(InThread, 1);
	uint32 Value = vm::ArgIntGet(InThread, 2);

	GfSmallComSetFlag::Create(8, Index, Value);
}

static void GetFlag8(vm::Thread* InThread)
{
	uint32 Index = vm::ArgIntGet(InThread, 1);

	vm::RetValPushInt(InThread, GfDataFlags::GetSize(8, Index));
}

static void SetFlag16(vm::Thread* InThread)
{
	uint32 Index = vm::ArgIntGet(InThread, 1);
	uint32 Value = vm::ArgIntGet(InThread, 2);

	GfSmallComSetFlag::Create(16, Index, Value);
}

static void GetFlag16(vm::Thread* InThread)
{
	uint32 Index = vm::ArgIntGet(InThread, 1);

	vm::RetValPushInt(InThread, GfDataFlags::GetSize(16, Index));
}

static void StartScript(vm::Thread* InThread)
{
	const char* Name = vm::ArgStringGet(InThread, 1);

	GfReqCommand::ReqStartScript(GfScriptSlot_Field, Name, true);
}

static void AddMoney(vm::Thread* InThread)
{
	int32 Amount = vm::ArgIntGet(InThread, 1);

	GfSmallComAddMoney::Create(Amount);
}

static void AddItem(vm::Thread* InThread)
{
	uint32 ItemId = vm::ArgIntGet(InThread, 2);
	uint32 Count = vm::ArgIntGet(InThread, 3);

	GfItemUtil::AddItemBox(ItemId, Count);
}

static void IsGameCondition(vm::Thread* InThread)
{
	uint32 ConditionId = vm::ArgIntGet(InThread, 1);

	vm::RetValPushBool(InThread, GfGameCondition::IsCondition(ConditionId));
}

static void SetCamShip(vm::Thread* InThread)
{
	bool bRoll = vm::ArgBoolGet(InThread, 1);
	bool bPitch = vm::ArgBoolGet(InThread, 2);

	GfShipRollCamPlugin::SetEnable(bRoll, bPitch);
}

static void StartCam(vm::Thread* InThread)
{
	float PositionX = vm::ArgFixedGet(InThread, 1);
	float PositionY = vm::ArgFixedGet(InThread, 2);
	float PositionZ = vm::ArgFixedGet(InThread, 3);
	float RotationX = vm::ArgFixedGet(InThread, 4);
	float RotationY = vm::ArgFixedGet(InThread, 5);
	uint32 BlendDuration = vm::ArgIntGet(InThread, 6);

	GfScriptCamera::Start(mm::Vec3(PositionX, PositionY, PositionZ), mm::Vec3(RotationX, RotationY, 0.0f), BlendDuration);
}

static void EndCam(vm::Thread* InThread)
{
	uint32 BlendDuration = vm::ArgIntGet(InThread, 1);

	GfScriptCamera::End(BlendDuration);
}

static void MoveCam(vm::Thread* InThread)
{
	float PositionX = vm::ArgFixedGet(InThread, 1);
	float PositionY = vm::ArgFixedGet(InThread, 2);
	float PositionZ = vm::ArgFixedGet(InThread, 3);
	float RotationX = vm::ArgFixedGet(InThread, 4);
	float RotationY = vm::ArgFixedGet(InThread, 5);
	uint32 Duration = vm::ArgIntGet(InThread, 6);

	GfScriptCamera::Move(mm::Vec3(PositionX, PositionY, PositionZ), mm::Vec3(RotationX, RotationY, 0.0f), Duration);
}

static vm::PluginFunction Functions[] =
{
	{ "getScenario", GetScenario },
	{ "setScenario", SetScenario },
	{ "getTime", GetTime },
	{ "setTime", SetTime },
	{ "stopTime", StopTime },
	{ "setWeather", SetWeather },
	{ "setFlag1", SetFlag1 },
	{ "getFlag1", GetFlag1 },
	{ "setFlag2", SetFlag2 },
	{ "getFlag2", GetFlag2 },
	{ "setFlag4", SetFlag4 },
	{ "getFlag4", GetFlag4 },
	{ "setFlag8", SetFlag8 },
	{ "getFlag8", GetFlag8 },
	{ "setFlag16", SetFlag16 },
	{ "getFlag16", GetFlag16 },
	{ "startScript", StartScript },
	{ "addMoney", AddMoney },
	{ "addItem", AddItem },
	{ "isGameCond", IsGameCondition },
	{ "setCamShip", SetCamShip },
	{ "startCam", StartCam },
	{ "endCam", EndCam },
	{ "moveCam", MoveCam },
	{ nullptr, nullptr },
};

void gf::GfRegisterPluginField()
{
	vm::PluginRegister("fld", Functions);
}
