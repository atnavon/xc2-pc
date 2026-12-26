#include "SeqCmdEndChange.h"

#include "DebugManager.h"
#include "FadeManager.h"
#include "SeqManager.h"
#include "SkipManager.h"
#include "StatusManager.h"

event::CmdResult event::SeqCmdEndChange::ICmd_Update(const event::CmdUpdateParams& InUpdateParams)
{
	event::SeqManager* SeqManager = InUpdateParams.Params.Args[0].GetPtr<event::SeqManager>();

	if (InUpdateParams.IterIndex == 0)
	{
		bFading = false;

		SeqManager->SetPhaseName("end change");
	}

	if (not event::SkipManager::Get().IsSkip() and not bFading)
	{
		event::FadeManager::Get().PlayEventSkip(false, 30);

		bFading = true;
	}

	int32 ChangeId = InUpdateParams.Params.Args[1].GetInt();

	if (not ChangeId)
	{
		return event::CmdResult_Done;
	}

	if (event::DebugManager::Get().IsPlayCancel())
	{
		return event::CmdResult_Done;
	}

	if (event::StatusManager::Get().Change(ChangeId))
	{
		return event::CmdResult_Done;
	}

	return event::CmdResult_Stop;
}
