#include "SeqCmdEndStream.h"

#include "MotionStreamManager.h"

event::CmdResult event::SeqCmdEndStream::ICmd_Update(const event::CmdUpdateParams& InUpdateParams)
{
	if (InUpdateParams.IterIndex == 0)
	{
		event::MotionStreamManager::Get().Stop();
	}

	if (event::MotionStreamManager::Get().IsBusy())
	{
		return event::CmdResult_Stop;
	}

	return event::CmdResult_Done;
}
