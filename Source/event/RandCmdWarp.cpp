#include "RandCmdWarp.h"

#include "gf/GfGameParty.h"

event::CmdResult event::RandCmdWarp::ICmd_Update(const event::CmdUpdateParams& InUpdateParams)
{
	if (InUpdateParams.IterIndex == 0)
	{
		GfGameParty::JudgeRandomTalkWarp();
	}

	return event::CmdResult_Done;
}
