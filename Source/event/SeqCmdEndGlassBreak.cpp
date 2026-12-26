#include "SeqCmdEndGlassBreak.h"

#include "DebugManager.h"
#include "FadeManager.h"
#include "Manager.h"
#include "SeqManager.h"
#include "SkipManager.h"

#include "ml/Scene.h"
#include "ml/SceneAccSystem.h"

event::CmdResult event::SeqCmdEndGlassBreak::ICmd_Update(const event::CmdUpdateParams& InUpdateParams)
{
	event::SeqManager* SeqManager = InUpdateParams.Params.Args[0].GetPtr<event::SeqManager>();
	ml::SceneAccSystem SystemAcc(event::Manager::Get().GetScene()->GetRenderer(), 0);

	if (InUpdateParams.IterIndex == 0)
	{
		bool bWait = InUpdateParams.Params.Args[1].GetBool();

		if (event::SkipManager::Get().IsSkipVolume() or event::DebugManager::Get().IsPlayCancel())
		{
			event::FadeManager::Get().Play(true, 0, 0, nullptr);

			return event::CmdResult_Done;
		}

		SystemAcc.SetGlassBreak(true, bWait);

		EndFrameCounter = 0;

		SeqManager->SetPhaseName("end glass break");
	}

	if (InUpdateParams.Elapsed < InUpdateParams.Params.Args[2].GetInt())
	{
		return event::CmdResult_Stop;
	}

	if (EndFrameCounter == 0)
	{
		event::FadeManager::Get().Play(true, 0, 0, nullptr);
	}

	if (EndFrameCounter++ < 2)
	{
		return event::CmdResult_Stop;
	}

	SystemAcc.SetGlassBreak(false, false);

	return event::CmdResult_Done;
}
