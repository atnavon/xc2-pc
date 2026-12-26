#include "SeqCmdEndAreaJump.h"

#include "SeqManager.h"

#include "gf/GfReqCommand.h"
#include "gf/GfReqManager.h"

event::CmdResult event::SeqCmdEndAreaJump::ICmd_Update(const event::CmdUpdateParams& InUpdateParams)
{
	event::SeqManager* SeqManager = InUpdateParams.Params.Args[0].GetPtr<event::SeqManager>();

	if (InUpdateParams.IterIndex == 0)
	{
		GfMapJumpParams MapJumpParams;

		MapJumpParams.MapJumpId = InUpdateParams.Params.Args[1].GetInt();
		MapJumpParams.bNoIntroFade = true;
		MapJumpParams.bNoOutroFade = true;

		ReqHandle = GfReqCommand::ReqMapJump(MapJumpParams);

		SeqManager->SetPhaseName("end areajump");
	}

	return GfReqManager::IsValid(ReqHandle) ? event::CmdResult_Stop : event::CmdResult_Done;
}
