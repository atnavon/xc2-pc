#include "SeqCmdStartFadeOut.h"

#include "BgmManager.h"
#include "FadeManager.h"
#include "SeqManager.h"
#include "VolumeManager.h"

event::CmdResult event::SeqCmdStartFadeOut::ICmd_Update(const event::CmdUpdateParams& InUpdateParams)
{
	event::SeqManager* SeqManager = InUpdateParams.Params.Args[0].GetPtr<event::SeqManager>();

	if (InUpdateParams.IterIndex == 0)
	{
		if (not event::FadeManager::Get().IsFadeDisable())
		{
			event::FadeManager::Get().Request(event::FadePlannerType_StartFadeOut);
		}

		event::VolumeManager::Get().StartSeamlessVolume(SeqManager->GetSeqInfo().GetStartFadeOutDuration());

		bool bBgm = InUpdateParams.Params.Args[1].GetBool();

		if (not bBgm)
		{
			int32 Duration = InUpdateParams.Params.Args[2].GetInt();

			event::BgmManager::Get().PlayDefault(Duration);
		}

		SeqManager->SetPhaseName("start fadeout");
	}

	if (event::FadeManager::Get().IsFading())
	{
		return event::CmdResult_Stop;
	}

	return event::CmdResult_Done;
}
