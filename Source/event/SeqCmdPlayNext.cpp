#include "SeqCmdPlayNext.h"

#include "SeqManager.h"
#include "UIManager.h"

#include "gf/GfScriptManager.h"
#include "gf/GfSmallComScript.h"

event::CmdResult event::SeqCmdPlayNext::ICmd_Update(const event::CmdUpdateParams& InUpdateParams)
{
	event::SeqManager* SeqManager = InUpdateParams.Params.Args[0].GetPtr<event::SeqManager>();

	if (InUpdateParams.IterIndex == 0)
	{
		const char* ScriptName = InUpdateParams.Params.Args[1].GetString();
		bool bSeamlessNext = InUpdateParams.Params.Args[2].GetBool();

		GfSmallComScript::Create(GfScriptSlot_Event, ScriptName, false);

		event::UIManager::Get().SetLoading(true);

		SeqManager->SetSeamlessNext(bSeamlessNext);
		SeqManager->SetPhaseName("play next");
	}

	if (GfScriptManager::IsScriptLoadError(GfScriptSlot_Event))
	{
		GfScriptManager::DestroyScript(GfScriptSlot_Event);

		SeqManager->SetError();
	}

	return event::CmdResult_Stop;
}
