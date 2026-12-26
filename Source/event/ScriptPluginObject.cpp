#include "ScriptPluginObject.h"

#include "Manager.h"
#include "ObjectManager.h"

#include "vm/Script.h"

static void Select(vm::Thread* InThread)
{
	const char* ObjectPath = vm::ArgStringGet(InThread, 1);

	if (event::Manager::Get().CheckLanguageMode())
	{
		event::ObjectManager::Get().SetActiveObjectPath(ObjectPath);
	}
}

static vm::PluginFunction Functions[] =
{
	{ "select", Select },
	{ nullptr, nullptr },
};

void event::RegisterPluginObject()
{
	vm::PluginRegister("evt_obj", Functions);
}
