#include "SeqCmdEndWait.h"

#include "MemoryManager.h"
#include "ModelStreamManager.h"
#include "ObjectManager.h"
#include "SeqManager.h"

#include "gf/GfEventManager.h"
#include "gf/GfScriptManager.h"
#include "gf/IGfEvent.h"

event::CmdResult event::SeqCmdEndWait::ICmd_Update(const event::CmdUpdateParams& InUpdateParams)
{
	event::SeqManager* SeqManager = InUpdateParams.Params.Args[0].GetPtr<event::SeqManager>();

	if (InUpdateParams.IterIndex == 0)
	{
		event::ObjectManager::Get().Clear();
		event::ModelStreamManager::Get().Clear();

		uint32 EventId = InUpdateParams.Params.Args[1].GetInt();

		GfScriptManager::DestroyScript(GfScriptSlot_Event);
		GfEventManager::CallPlayEvent(GfEventType_EventClear, EventId);

		SeqManager->SetPhaseName("end wait");

		MemClearCheckIterIndex = 0;
	}

	if (bClear and (GfScriptManager::IsScriptFinish(GfScriptSlot_Event) or not GfScriptManager::IsScriptActive(GfScriptSlot_Event)))
	{
		if (not event::MemoryManager::Get().IsActive())
		{
			if (InUpdateParams.IterIndex > MemClearCheckIterIndex + 1)
			{
				return event::CmdResult_Done;
			}
			else
			{
				return event::CmdResult_Stop;
			}
		}
	}

	MemClearCheckIterIndex = InUpdateParams.IterIndex + 1;

	return event::CmdResult_Stop;
}

void event::SeqCmdEndWait::SetClear(bool bInClear)
{
	bClear = bInClear;
}
