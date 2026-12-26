#include "ScriptPluginRand.h"

#include "RandManager.h"

#include "vm/Script.h"

static void Play(vm::Thread* InThread)
{
	int32 RandTypeId = vm::ArgIntGet(InThread, 1);

	if (not event::RandManager::Get().Play(RandTypeId))
	{
		vm::WaitModeSet(InThread);
	}
}

static vm::PluginFunction Functions[] =
{
	{ "play", Play },
	{ nullptr, nullptr },
};

void event::RegisterPluginRand()
{
	vm::PluginRegister("evt_rand", Functions);
}
