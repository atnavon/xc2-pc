#include "SeqCmdStartStreaming.h"

#include "CutsceneSoundManager.h"
#include "EnvManager.h"
#include "Manager.h"
#include "ModelStreamManager.h"
#include "MotionStreamManager.h"
#include "MovieManager.h"
#include "SeamlessManager.h"
#include "SeqManager.h"
#include "SkipManager.h"

#include "ml/Scene.h"
#include "ml/SceneAccSystem.h"

event::CmdResult event::SeqCmdStartStreaming::ICmd_Update(const event::CmdUpdateParams& InUpdateParams)
{
	event::SeqManager* SeqManager = InUpdateParams.Params.Args[0].GetPtr<event::SeqManager>();
	bool bWaitStreaming = InUpdateParams.Params.Args[1].GetBool();
	bool bWaitGimmickPop = InUpdateParams.Params.Args[2].GetBool();
	const char* MovieName = InUpdateParams.Params.Args[3].GetString();

	if (InUpdateParams.IterIndex == 0)
	{
		event::ModelStreamManager::Get().Start();
		event::MotionStreamManager::Get().Start();

		if (not mm::String::IsEmpty(MovieName))
		{
			event::MovieManager::Get().PreloadAuto(MovieName, false);
		}

		if (bWaitGimmickPop)
		{
			if (not event::SkipManager::Get().IsSkipFast())
			{
				event::EnvManager::Get().StartGimmickPopWait();
			}
		}

		SeqManager->SetPhaseName("start stream0");
	}

	if (not SeqManager->GetSeqInfo().IsTalk())
	{
		event::SeamlessManager::Get().ReadFirstPoint(event::Manager::Get().GetSceneName());
	}

	if (not event::SkipManager::Get().IsSkipFast())
	{
		ml::SceneAccSystem SystemAcc(event::Manager::Get().GetScene()->GetRenderer(), 0);

		if (event::MovieManager::Get().IsLoading())
		{
			return event::CmdResult_Stop;
		}

		if (event::ModelStreamManager::Get().IsLoadingInitial())
		{
			return event::CmdResult_Stop;
		}

		if (event::MotionStreamManager::Get().IsLoadingCut(0.0f))
		{
			return event::CmdResult_Stop;
		}

		if (event::CutsceneSoundManager::Get().IsLoading())
		{
			return event::CmdResult_Stop;
		}

		if (bWaitStreaming)
		{
			if (InUpdateParams.IterIndex < 2)
			{
				return event::CmdResult_Stop;
			}

			if (InUpdateParams.Elapsed < 900.0f and SystemAcc.IsSeamRead())
			{
				return event::CmdResult_Stop;
			}

			if (InUpdateParams.Elapsed < 900.0f and SystemAcc.IsStreamingRead())
			{
				return event::CmdResult_Stop;
			}
		}

		if (bWaitGimmickPop)
		{
			if (InUpdateParams.Elapsed < 900.0f and event::EnvManager::Get().IsGimmickPopWaiting())
			{
				return event::CmdResult_Stop;
			}
		}
	}

	event::EnvManager::Get().EndGimmickPopWait();
	event::MovieManager::Get().SetPersistScreen(false);

	return event::CmdResult_Done;
}
