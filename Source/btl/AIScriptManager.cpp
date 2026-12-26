#include "AIScriptManager.h"

#include "ScriptObjectAI.h"
#include "ScriptPluginAI.h"

#include "gf/GfScriptManager.h"

btl::AIScriptManager::AIScriptManager()
{
	btl::RegisterScriptPluginAI();
	btl::RegisterScriptObjectAI();
}

btl::AIScriptManager::~AIScriptManager()
{
	for (uint32 i = 0; i < SCRIPT_MAX; ++i)
	{
		UpdateEnd(i);
	}
}

void btl::AIScriptManager::Update(const fw::UpdateInfo& InUpdateInfo)
{
	for (uint32 i = 0; i < SCRIPT_MAX; ++i)
	{
		switch (Scripts[i].State)
		{
			case btl::AIScriptState_Start:
				UpdateStart(i);
				break;
			case btl::AIScriptState_Load:
				UpdateLoad(i);
				break;
			case btl::AIScriptState_End:
				UpdateEnd(i);
				break;
			case btl::AIScriptState_Reload:
				UpdateReload(i);
				break;
		}
	}
}

bool btl::AIScriptManager::Start(const char* InName)
{
	if (btl::AIScript* Script = Search(InName))
	{
		Script->RefCount++;

		if (Script->State == btl::AIScriptState_End)
		{
			Script->State = btl::AIScriptState_Load;
		}

		return true;
	}

	if (btl::AIScript* Script = SearchEmpty())
	{
		Script->Name = InName;
		Script->RefCount = 1;
		Script->State = btl::AIScriptState_Start;

		return true;
	}

	return false;
}

bool btl::AIScriptManager::End(const char* InName)
{
	if (btl::AIScript* Script = Search(InName))
	{
		Script->RefCount--;

		if (Script->RefCount == 0)
		{
			if (Script->State == btl::AIScriptState_Start)
			{
				Script->State = btl::AIScriptState_None;
				Script->Name = nullptr;
			}
			else
			{
				Script->State = btl::AIScriptState_End;
			}
		}

		return true;
	}

	return false;
}

bool btl::AIScriptManager::Reload(const char* InName)
{
	if (btl::AIScript* Script = Search(InName))
	{
		Script->State = btl::AIScriptState_Reload;

		return true;
	}

	return false;
}

void btl::AIScriptManager::UpdateStart(uint32 InIndex)
{
	btl::AIScript& Script = Scripts[InIndex];
	GfScriptSlot ScriptSlot = GfScriptSlot_Ai_First + InIndex;

	Script.State = btl::AIScriptState_Load;

	GfScriptManager::LoadScript(ScriptSlot, Script.Name);
}

void btl::AIScriptManager::UpdateLoad(uint32 InIndex)
{
	btl::AIScript& Script = Scripts[InIndex];
	GfScriptSlot ScriptSlot = GfScriptSlot_Ai_First + InIndex;

	if (GfScriptManager::IsScriptLoaded(ScriptSlot))
	{
		if (not GfScriptManager::IsScriptActive(ScriptSlot))
		{
			GfScriptManager::StartScript(ScriptSlot);
		}

		Script.State = btl::AIScriptState_Run;
	}
}

void btl::AIScriptManager::UpdateEnd(uint32 InIndex)
{
	btl::AIScript& Script = Scripts[InIndex];
	GfScriptSlot ScriptSlot = GfScriptSlot_Ai_First + InIndex;

	Script.State = btl::AIScriptState_None;
	Script.RefCount = 0;
	Script.Name = nullptr;

	GfScriptManager::DestroyScript(ScriptSlot);
}

void btl::AIScriptManager::UpdateReload(uint32 InIndex)
{
	btl::AIScript& Script = Scripts[InIndex];
	GfScriptSlot ScriptSlot = GfScriptSlot_Ai_First + InIndex;

	if (GfScriptManager::IsScriptLoaded(ScriptSlot))
	{
		GfScriptManager::DestroyScript(ScriptSlot);

		Script.State = btl::AIScriptState_Start;
	}
}

btl::AIScript* btl::AIScriptManager::Search(const char* InName)
{
	for (btl::AIScript& Script : Scripts)
	{
		if (Script.State != btl::AIScriptState_None and mm::String::Equals(Script.Name, InName))
		{
			return &Script;
		}
	}

	return nullptr;
}

btl::AIScript* btl::AIScriptManager::SearchEmpty()
{
	for (btl::AIScript& Script : Scripts)
	{
		if (Script.State == btl::AIScriptState_None)
		{
			return &Script;
		}
	}

	return nullptr;
}
