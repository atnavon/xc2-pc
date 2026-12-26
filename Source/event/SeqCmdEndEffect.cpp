#include "SeqCmdEndEffect.h"

#include "ObjectManager.h"
#include "SeqManager.h"

event::CmdResult event::SeqCmdEndEffect::ICmd_Update(const event::CmdUpdateParams& InUpdateParams)
{
	event::SeqManager* SeqManager = InUpdateParams.Params.Args[0].GetPtr<event::SeqManager>();

	if (InUpdateParams.IterIndex == 0)
	{
		SeqManager->SetPhaseName("end eff");
	}

	bool bPlayEffect = event::ObjectManager::Get().IsPlayEffect();

	event::ObjectManager::Get().StopEffect();

	return bPlayEffect ? event::CmdResult_Stop : event::CmdResult_Done;
}
