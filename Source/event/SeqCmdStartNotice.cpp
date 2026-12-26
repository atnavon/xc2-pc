#include "SeqCmdStartNotice.h"

#include "SeqManager.h"

#include "gf/GfEventManager.h"
#include "gf/IGfEvent.h"

event::CmdResult event::SeqCmdStartNotice::ICmd_Update(const event::CmdUpdateParams& InUpdateParams)
{
	event::SeqManager* SeqManager = InUpdateParams.Params.Args[0].GetPtr<event::SeqManager>();

	if (InUpdateParams.IterIndex == 0)
	{
		SeqManager->SetPhaseName("start notice");
	}

	int32 EventId = InUpdateParams.Params.Args[1].GetInt();

	if (EventId)
	{
		GfEventManager::CallPlayEvent(GfEventType_EventPlayStart, EventId);
	}

	return event::CmdResult_Done;
}
