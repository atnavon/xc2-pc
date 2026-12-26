#include "ScriptPluginMap.h"

#include "HideManager.h"

#include "vm/Script.h"

static void SetDisp(vm::Thread* InThread)
{
	bool bEnable = vm::ArgBoolGet(InThread, 1);

	event::HideManager::Get().HideGroup(false);

	uint32 GroupBitmap = event::HideManager::Get().GetGroupBitmap();

	mm::Bit::Set(GroupBitmap, event::HideGroup_Map, not bEnable);

	event::HideManager::Get().DefineGroup(GroupBitmap);
	event::HideManager::Get().HideGroup(true);
}

static vm::PluginFunction Functions[] =
{
	{ "setDisp", SetDisp },
	{ nullptr, nullptr },
};

void event::RegisterPluginMap()
{
	vm::PluginRegister("evt_map", Functions);
}
