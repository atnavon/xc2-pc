#include "GfScriptPluginGmk.h"

#include "GfEventManager.h"
#include "GfFieldGimmickTutorial.h"

#include "gmk/ObjBattleChallengePortal.h"

#include "vm/Script.h"

static void GetStartId(vm::Thread* InThread)
{
	vm::RetValPushInt(InThread, GfFieldGimmickTutorial::GetId());
}

static void OpenPortal(vm::Thread* InThread)
{
	GfEventManager::CallOpenPortal();

	if (not gmk::ObjBattleChallengePortal::OpenPortal())
	{
		vm::WaitModeSet(InThread);
	}
}

static vm::PluginFunction Functions[] =
{
	{ "getStartId", GetStartId },
	{ "openPortal", OpenPortal },
	{ nullptr, nullptr },
};

void gf::GfRegisterPluginGmk()
{
	vm::PluginRegister("gmk", Functions);
}
