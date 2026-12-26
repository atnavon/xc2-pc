#include "GfScriptPluginSys.h"

#include "GfGameEvent.h"
#include "GfManager.h"
#include "GfMenuFade.h"
#include "GfPlayComReturnTitle.h"
#include "GfPlayFactory.h"

#include "vm/Script.h"

static void GetStartId(vm::Thread* InThread)
{
	vm::RetValPushInt(InThread, GfGameEvent::GetAfterEventStartId());
}

static void PlayEvent(vm::Thread* InThread)
{
	uint32 EventId = vm::ArgIntGet(InThread, 1);

	if (GfManager::IsExecModeTheater())
	{
		return;
	}

	GfPlayFactory::CreateOneEvent(EventId);
}

static void ReserveEvent(vm::Thread* InThread)
{
	const char* EventName = vm::ArgStringGet(InThread, 1);

	if (GfManager::IsExecModeTheater())
	{
		return;
	}

	GfPlayFactory::CreateReserveEvent(EventName);
}

static void ReturnTitle(vm::Thread* InThread)
{
	GfReturnTitleParams Params;

	Params.bWaitVoiceEnd = false;

	GfPlayFactory::CreateReturnTitle(Params);
}

static void FadeClear(vm::Thread* InThread)
{
	uint32 Duration = vm::ArgIntGet(InThread, 1);

	GfMenuFade::SetFade(0, Duration, mm::Col4::Transparent);
	GfMenuFade::SetFade(1, Duration, mm::Col4::Transparent);
	GfMenuFade::SetFade(2, Duration, mm::Col4::Transparent);
}

static void GetGameType(vm::Thread* InThread)
{
	vm::RetValPushInt(InThread, 0);
}

static void GetBootType(vm::Thread* InThread)
{
	vm::RetValPushInt(InThread, 0);
}

static void FadeIn(vm::Thread* InThread)
{
	uint32 Duration = vm::ArgIntGet(InThread, 1);

	GfMenuFade::SetFade(1, Duration, mm::Col4::Black);
}

static void PlayTutorial(vm::Thread* InThread)
{
	const char* ScriptName = vm::ArgStringGet(InThread, 1);
	uint32 StartId = vm::ArgIntGet(InThread, 2);

	if (not GfManager::IsExecModeTheater())
	{
		GfPlayFactory::CreateTutorialScript(ScriptName, StartId);
	}
}

static vm::PluginFunction Functions[] =
{
	{ "getStartId", GetStartId },
	{ "playEvent", PlayEvent },
	{ "reserveEvent", ReserveEvent },
	{ "returnTitle", ReturnTitle },
	{ "fadeClear", FadeClear },
	{ "getGameType", GetGameType },
	{ "getBootType", GetBootType },
	{ "fadeIn", FadeIn },
	{ "playTutorial", PlayTutorial },
	{ nullptr, nullptr },
};

void gf::GfRegisterPluginSys()
{
	vm::PluginRegister("sys", Functions);
}
