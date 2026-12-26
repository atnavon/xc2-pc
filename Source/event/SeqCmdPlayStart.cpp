#include "SeqCmdPlayStart.h"

#include "SeqManager.h"

#include "gf/GfScriptManager.h"
#include "gf/GfSmallComScript.h"

event::CmdResult event::SeqCmdPlayStart::ICmd_Update(const event::CmdUpdateParams& InUpdateParams)
{
	event::SeqManager* SeqManager = InUpdateParams.Params.Args[0].GetPtr<event::SeqManager>();

	if (InUpdateParams.IterIndex == 0)
	{
		const char* ScriptName = InUpdateParams.Params.Args[1].GetString();

		GfSmallComScript::Create(GfScriptSlot_Event, ScriptName, false);

		SeqManager->SetSeamlessNext(false);
		SeqManager->SetPhaseName("play start");
	}

	if (GfScriptManager::IsScriptLoadError(GfScriptSlot_Event))
	{
		GfScriptManager::DestroyScript(GfScriptSlot_Event);

		SeqManager->SetError();
	}

	return event::CmdResult_Stop;
}
