#include "SeqCmdEndFadeWait.h"

#include "FadeManager.h"
#include "SeqManager.h"

event::CmdResult event::SeqCmdEndFadeWait::ICmd_Update(const event::CmdUpdateParams& InUpdateParams)
{
	event::SeqManager* SeqManager = InUpdateParams.Params.Args[0].GetPtr<event::SeqManager>();

	if (InUpdateParams.IterIndex == 0)
	{
		SeqManager->SetPhaseName("end fadewait");
	}

	if (event::FadeManager::Get().IsFading())
	{
		return event::CmdResult_Stop;
	}

	return event::CmdResult_Done;
}
