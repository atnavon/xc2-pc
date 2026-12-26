#include "DebugManager.h"

event::DebugManager::DebugManager()
{
}

event::DebugManager::~DebugManager()
{
}

void event::DebugManager::IManager_OnMessage(event::MessageType InType)
{
	switch (InType)
	{
		case event::MessageType_InitLast:
		{
			Flags.Clear(event::DebugManagerFlag_FailureSkip);
			Flags.Clear(event::DebugManagerFlag_FastSkipEnableOnce);
			Flags.Clear(event::DebugManagerFlag_PlayCancel);

			break;
		}
	}
}

void event::DebugManager::PlayCancel()
{
	Flags.Set(event::DebugManagerFlag_PlayCancel);
}

bool event::DebugManager::IsPlayCancel() const
{
	return Flags.Test(event::DebugManagerFlag_PlayCancel);
}

bool event::DebugManager::IsFastSkipDisable() const
{
	return Flags.Test(event::DebugManagerFlag_FastSkipDisable);
}

bool event::DebugManager::IsFastSkipEnableOnce() const
{
	return Flags.Test(event::DebugManagerFlag_FastSkipEnableOnce);
}

void event::DebugManager::FailureSkip()
{
	Flags.Set(event::DebugManagerFlag_FailureSkip);
}

bool event::DebugManager::IsFailureSkip() const
{
	return Flags.Test(event::DebugManagerFlag_FailureSkip);
}

bool event::DebugManager::IsNewGameWaitDisable() const
{
	return Flags.Test(event::DebugManagerFlag_NewGameWaitDisable);
}

bool event::DebugManager::IsReuseDisable() const
{
	return Flags.Test(event::DebugManagerFlag_ReuseDisable);
}
