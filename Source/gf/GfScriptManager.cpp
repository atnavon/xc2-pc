#include "GfScriptManager.h"

#include "GfScriptObjectBuiltin.h"
#include "GfScriptPluginDebug.h"
#include "GfScriptPluginField.h"
#include "GfScriptPluginGmk.h"
#include "GfScriptPluginMenu.h"
#include "GfScriptPluginParty.h"
#include "GfScriptPluginSys.h"
#include "GfScriptPluginWait.h"

#include "fw/ScriptManager.h"

void GfScriptManager::LoadScript(GfScriptSlot InSlot, const char* InName)
{
	fw::ScriptManager::Get().DestroyScript(InSlot, false);
	fw::ScriptManager::Get().LoadScript(InSlot, InName);
}

void GfScriptManager::StartScript(GfScriptSlot InSlot)
{
	fw::Script& Script = fw::ScriptManager::Get().GetScript(InSlot);

	Script.Start();
}

void GfScriptManager::DestroyScript(GfScriptSlot InSlot)
{
	fw::ScriptManager::Get().DestroyScript(InSlot, false);
}

bool GfScriptManager::IsScriptActive(GfScriptSlot InSlot)
{
	fw::Script& Script = fw::ScriptManager::Get().GetScript(InSlot);

	return Script.IsActive();
}

bool GfScriptManager::IsScriptLoaded(GfScriptSlot InSlot)
{
	fw::Script& Script = fw::ScriptManager::Get().GetScript(InSlot);

	return Script.IsLoaded();
}

bool GfScriptManager::IsScriptFinish(GfScriptSlot InSlot)
{
	fw::Script& Script = fw::ScriptManager::Get().GetScript(InSlot);

	return Script.IsFinish();
}

bool GfScriptManager::IsScriptLoadError(GfScriptSlot InSlot)
{
	fw::Script& Script = fw::ScriptManager::Get().GetScript(InSlot);

	return Script.IsLoadError();
}

GfScriptManager::GfScriptManager()
{
	GfRegisterObjectBuiltin();
	GfRegisterPluginDebug();
	GfRegisterPluginField();
	GfRegisterPluginGmk();
	GfRegisterPluginMenu();
	GfRegisterPluginParty();
	GfRegisterPluginSys();
	GfRegisterPluginWait();

	fw::ScriptManager& ScriptManager = fw::ScriptManager::Get();

	ScriptManager.SetScriptMemHandle(GfMem_Script);

	ScriptManager.CreateScript(GfScriptSlot_Field, 0x2000);
	ScriptManager.CreateScript(GfScriptSlot_Zone, 0x2000);
	ScriptManager.CreateScript(GfScriptSlot_Event, 0x100000);
	ScriptManager.CreateScript(GfScriptSlot_EventAfter, 0x2000);

	for (uint32 i = GfScriptSlot_Menu_First; i <= GfScriptSlot_Menu_Last; ++i)
	{
		ScriptManager.CreateScript(i, 0x2000);
	}

	for (uint32 i = GfScriptSlot_Ai_First; i <= GfScriptSlot_Ai_Last; ++i)
	{
		ScriptManager.CreateScript(i, 0x4000);
	}

	ScriptManager.CreateScript(GfScriptSlot_GimmickTutorial, 0x2000);
	ScriptManager.CreateScript(GfScriptSlot_Theater, 0x2000);
	ScriptManager.CreateScript(GfScriptSlot_Boot, 0x2000);
}

GfScriptManager::~GfScriptManager()
{
	fw::ScriptManager& ScriptManager = fw::ScriptManager::Get();

	ScriptManager.DestroyScript(GfScriptSlot_GimmickTutorial, true);

	for (uint32 i = GfScriptSlot_Ai_First; i <= GfScriptSlot_Ai_Last; ++i)
	{
		ScriptManager.DestroyScript(i, true);
	}

	for (uint32 i = GfScriptSlot_Menu_First; i <= GfScriptSlot_Menu_Last; ++i)
	{
		ScriptManager.DestroyScript(i, true);
	}

	ScriptManager.DestroyScript(GfScriptSlot_EventAfter, true);
	ScriptManager.DestroyScript(GfScriptSlot_Event, true);
	ScriptManager.DestroyScript(GfScriptSlot_Zone, true);
	ScriptManager.DestroyScript(GfScriptSlot_Field, true);
	ScriptManager.DestroyScript(GfScriptSlot_Theater, true);
	ScriptManager.DestroyScript(GfScriptSlot_Boot, true);
}
