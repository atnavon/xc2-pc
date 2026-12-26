#include "SkipManager.h"

#include "CutsceneSoundManager.h"
#include "DebugManager.h"
#include "FrameManager.h"
#include "MovieManager.h"
#include "VolumeManager.h"

event::SkipManager::SkipManager()
{
}

event::SkipManager::~SkipManager()
{
}

void event::SkipManager::IManager_OnMessage(event::MessageType InType)
{
	switch (InType)
	{
		case event::MessageType_Login:
		{
			Clear();

			break;
		}
		case event::MessageType_Logout:
		{
			SetSkip(false);
			SetSkipVolume(false);
			Clear();

			break;
		}
		case event::MessageType_ClearFirst:
		{
			SetSkipFast(false);

			break;
		}
		case event::MessageType_Update:
		{
			Update();

			break;
		}
		case event::MessageType_Tail:
		{
			Tail();

			break;
		}
	}
}

void event::SkipManager::Update()
{
	if (not Flags.Test(event::SkipManagerFlag_Skip))
	{
		return;
	}

	if (EndFrame >= 0.0f and EndFrame <= event::FrameManager::Get().GetFrame())
	{
		SetSkip(false);
	}
}

void event::SkipManager::Tail()
{
	if (not Flags.Test(event::SkipManagerFlag_Skip))
	{
		return;
	}

	if (EndFrame >= 0.0f and EndFrame <= event::FrameManager::Get().GetFrame())
	{
		SetSkip(false);
	}
}

void event::SkipManager::Clear()
{
	Flags.Clear();
	EndFrame = -1.0f;
}

void event::SkipManager::SetSkip(bool bInEnable, float InEndFrame)
{
	if (bInEnable)
	{
		if (Flags.Test(event::SkipManagerFlag_Skip) and EndFrame == InEndFrame)
		{
			return;
		}

		event::MovieManager::Get().Stop();

		EndFrame = InEndFrame;
		Flags.Set(event::SkipManagerFlag_Skip);
	}
	else
	{
		if (not Flags.Test(event::SkipManagerFlag_Skip))
		{
			return;
		}

		Flags.Clear(event::SkipManagerFlag_Skip);
	}
}

void event::SkipManager::SetSkipVolume(bool bInEnable)
{
	if (bInEnable)
	{
		if (Flags.Test(event::SkipManagerFlag_SkipVolume))
		{
			return;
		}

		event::VolumeManager::Get().StartSkipVolume();

		Flags.Set(event::SkipManagerFlag_SkipVolume);
	}
	else
	{
		if (not Flags.Test(event::SkipManagerFlag_SkipVolume))
		{
			return;
		}

		event::VolumeManager::Get().EndSkipVolume();

		event::CutsceneSoundManager::Get().SetSyncFrame(event::FrameManager::Get().GetFrame());

		Flags.Clear(event::SkipManagerFlag_SkipVolume);
	}
}

void event::SkipManager::SetSkipFast(bool bInEnable)
{
	if (bInEnable)
	{
		Flags.Set(event::SkipManagerFlag_SkipFast);
	}
	else
	{
		Flags.Clear(event::SkipManagerFlag_SkipFast);
	}
}

bool event::SkipManager::IsSkip() const
{
	return Flags.Test(event::SkipManagerFlag_Skip);
}

bool event::SkipManager::IsSkipVolume() const
{
	return Flags.Test(event::SkipManagerFlag_SkipVolume);
}

bool event::SkipManager::IsSkipFast() const
{
	if (not Flags.Test(event::SkipManagerFlag_SkipFast))
	{
		return false;
	}

	if (event::DebugManager::Get().IsFastSkipDisable() and not event::DebugManager::Get().IsFastSkipEnableOnce())
	{
		return false;
	}

	return IsSkip();
}

float event::SkipManager::GetEndFrame() const
{
	if (not Flags.Test(event::SkipManagerFlag_Skip))
	{
		return 0.0f;
	}

	if (EndFrame < 0.0f)
	{
		return 99999.0f;
	}

	return EndFrame;
}
