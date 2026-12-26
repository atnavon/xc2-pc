#include "SeqCmdStartLoading.h"

#include "EffectManager.h"
#include "LipsyncManager.h"
#include "MstxtManager.h"
#include "ObjectManager.h"
#include "ResourceManager.h"
#include "SeManager.h"
#include "SeqManager.h"
#include "UIManager.h"

event::CmdResult event::SeqCmdStartLoading::ICmd_Update(const event::CmdUpdateParams& InUpdateParams)
{
	event::SeqManager* SeqManager = InUpdateParams.Params.Args[0].GetPtr<event::SeqManager>();

	if (InUpdateParams.IterIndex == 0)
	{
		event::UIManager::Get().SetLoading(not SeqManager->GetSeqInfo().IsTalk());

		SeqManager->SetPhaseName("start loading");
	}

	if (not bEnd)
	{
		return event::CmdResult_Stop;
	}

	if (event::ResourceManager::Get().IsLoading())
	{
		return event::CmdResult_Stop;
	}

	if (event::EffectManager::Get().IsLoading())
	{
		return event::CmdResult_Stop;
	}

	if (event::SeManager::Get().IsLoading())
	{
		return event::CmdResult_Stop;
	}

	if (event::LipsyncManager::Get().IsLoading())
	{
		return event::CmdResult_Stop;
	}

	if (event::MstxtManager::Get().IsLoading())
	{
		return event::CmdResult_Stop;
	}

	if (event::ObjectManager::Get().IsLoading())
	{
		return event::CmdResult_Stop;
	}

	return event::CmdResult_Done;
}

void event::SeqCmdStartLoading::Start()
{
	bEnd = false;
}

void event::SeqCmdStartLoading::End()
{
	bEnd = true;
}
