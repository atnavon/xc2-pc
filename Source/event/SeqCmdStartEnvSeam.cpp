#include "SeqCmdStartEnvSeam.h"

#include "EnvManager.h"
#include "SeqManager.h"

event::CmdResult event::SeqCmdStartEnvSeam::ICmd_Update(const event::CmdUpdateParams& InUpdateParams)
{
	event::SeqManager* SeqManager = InUpdateParams.Params.Args[0].GetPtr<event::SeqManager>();

	if (InUpdateParams.IterIndex == 0)
	{
		event::EnvManager::Get().LoadTransferEnvironment(InUpdateParams.Params.Args[1].GetInt());

		SeqManager->SetPhaseName("start envseam");
	}

	return event::CmdResult_Done;
}
