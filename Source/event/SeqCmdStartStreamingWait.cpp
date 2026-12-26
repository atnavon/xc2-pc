#include "SeqCmdStartStreamingWait.h"

#include "SeqManager.h"

event::CmdResult event::SeqCmdStartStreamingWait::ICmd_Update(const event::CmdUpdateParams& InUpdateParams)
{
	event::SeqManager* SeqManager = InUpdateParams.Params.Args[0].GetPtr<event::SeqManager>();

	if (InUpdateParams.IterIndex == 0)
	{
		SeqManager->SetPhaseName("start stream1");
	}

	return event::CmdResult_Done;
}
