#include "SeqCmdEndFadeOut.h"

#include "FadeManager.h"
#include "SeqManager.h"
#include "SkipManager.h"
#include "VolumeManager.h"

event::CmdResult event::SeqCmdEndFadeOut::ICmd_Update(const event::CmdUpdateParams& InUpdateParams)
{
	event::SeqManager* SeqManager = InUpdateParams.Params.Args[0].GetPtr<event::SeqManager>();
	bool bSkipClear = InUpdateParams.Params.Args[1].GetBool();

	if (InUpdateParams.IterIndex == 0)
	{
		event::FadeManager::Get().Request(event::FadePlannerType_EndFadeOut);
		event::VolumeManager::Get().StartSeamlessVolume(SeqManager->GetSeqInfo().GetEndFadeOutDuration());

		SeqManager->SetPhaseName("end fadeout");
	}

	if (event::FadeManager::Get().IsFading())
	{
		return event::CmdResult_Stop;
	}

	if (bSkipClear)
	{
		event::FadeManager::Get().PlayEventSkip(false, 30);
		event::SkipManager::Get().SetSkip(false);
	}

	return event::CmdResult_Done;
}
