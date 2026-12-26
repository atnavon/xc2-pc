#include "RandManager.h"

#include "DebugManager.h"
#include "FrameManager.h"
#include "RandUtil.h"

event::RandManager::RandManager()
{
}

event::RandManager::~RandManager()
{
}

void event::RandManager::IManager_OnMessage(event::MessageType InType)
{
	switch (InType)
	{
		case event::MessageType_InitLast:
		case event::MessageType_ClearFirst:
		{
			Clear();

			break;
		}
		case event::MessageType_Update:
		{
			Update();

			break;
		}
	}
}

void event::RandManager::Clear()
{
	Player.Clear();

	Flags.Clear();
}

void event::RandManager::Update()
{
	if (Flags.Test(event::RandManagerFlag_Play))
	{
		Player.Update();
	}
}

void event::RandManager::SetTalkMode(bool bInEnable)
{
	Flags.Set(event::RandManagerFlag_TalkMode, bInEnable);
}

bool event::RandManager::Play(uint32 InTypeId)
{
	if (event::DebugManager::Get().IsFailureSkip())
	{
		return true;
	}

	if (not Flags.Test(event::RandManagerFlag_Play))
	{
		uint32 RandId = event::RandUtil::FindRandId(InTypeId);

		if (not RandId)
		{
			return true;
		}

		Player.Play(RandId, Flags.Test(event::RandManagerFlag_TalkMode));

		Flags.Set(event::RandManagerFlag_Play);
	}

	if (Player.IsPlaying())
	{
		event::FrameManager::Get().Pause(event::FramePauseType_RandPlay, true);

		return false;
	}
	else
	{
		event::FrameManager::Get().Pause(event::FramePauseType_RandPlay, false);

		Clear();

		return true;
	}
}
