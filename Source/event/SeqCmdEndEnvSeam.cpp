#include "SeqCmdEndEnvSeam.h"

#include "EnvManager.h"
#include "SeqManager.h"

event::CmdResult event::SeqCmdEndEnvSeam::ICmd_Update(const event::CmdUpdateParams& InUpdateParams)
{
	event::SeqManager* SeqManager = InUpdateParams.Params.Args[0].GetPtr<event::SeqManager>();

	if (InUpdateParams.IterIndex == 0)
	{
		event::EnvManager::Get().LoadTransferEnvironment(1);

		SeqManager->SetPhaseName("end envseam");
	}

	return event::CmdResult_Done;
}
