#include "SeqCmdStartChange.h"

#include "SeqManager.h"
#include "StatusManager.h"

event::CmdResult event::SeqCmdStartChange::ICmd_Update(const event::CmdUpdateParams& InUpdateParams)
{
	event::SeqManager* SeqManager = InUpdateParams.Params.Args[0].GetPtr<event::SeqManager>();

	if (InUpdateParams.IterIndex == 0)
	{
		SeqManager->SetPhaseName("start change");
	}

	int32 ChangeId = InUpdateParams.Params.Args[1].GetInt();

	if (not ChangeId)
	{
		return event::CmdResult_Done;
	}

	if (event::StatusManager::Get().Change(ChangeId))
	{
		return event::CmdResult_Done;
	}

	return event::CmdResult_Stop;
}
