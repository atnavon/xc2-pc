#include "CutsceneSoundManager.h"

#include "Extend.h"
#include "FrameManager.h"
#include "StatusManager.h"

#include "fw/Language.h"
#include "fw/SoundCommon.h"
#include "fw/SoundManager.h"

event::CutsceneSoundManager::CutsceneSoundManager()
{
}

event::CutsceneSoundManager::~CutsceneSoundManager()
{
}

void event::CutsceneSoundManager::IManager_OnMessage(event::MessageType InType)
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

void event::CutsceneSoundManager::Clear()
{
	Stop();

	Flags.Clear();
}

void event::CutsceneSoundManager::Update()
{
	if (not IsPlay())
	{
		return;
	}

	fw::SoundManager& SoundManager = fw::SoundManager::Get();

	if (not SoundManager.IsPlaying(SoundHandle))
	{
		SoundHandle = fw::SoundHandle();
		Flags.Clear(event::CutsceneSoundManagerFlag_Play);
	}
}

void event::CutsceneSoundManager::Preload(const char* InPath)
{
	fw::SoundManager& SoundManager = fw::SoundManager::Get();

	if (Flags.Test(event::CutsceneSoundManagerFlag_Preload))
	{
		SoundManager.Stop(PreloadSoundHandle, 0.0f);

		PreloadSoundHandle = fw::SoundHandle();
	}

	PreloadPath = InPath;
	PreloadSoundHandle = SoundManager.PlayBgm(event::Extend::Wav(InPath), 1.0f, true, fw::SoundCategory_EventCutscene);

	if (PreloadSoundHandle)
	{
		Flags.Set(event::CutsceneSoundManagerFlag_Preload);
	}
	else
	{
		Flags.Clear(event::CutsceneSoundManagerFlag_Preload);
	}
}

void event::CutsceneSoundManager::PreloadAuto(const char* InName)
{
	mm::Str256 Path;

	MakePath(Path, InName);
	Preload(Path);
}

void event::CutsceneSoundManager::Play(const char* InPath)
{
	fw::SoundManager& SoundManager = fw::SoundManager::Get();

	SyncFrameOffset = 0.0f;
	StartedTotalFrame = event::FrameManager::Get().GetTotalFrame();

	if (Flags.Test(event::CutsceneSoundManagerFlag_Preload) and PreloadPath.Equals(InPath))
	{
		SoundHandle = PreloadSoundHandle;

		SoundManager.Start(SoundHandle);

		PreloadSoundHandle = fw::SoundHandle();
		PreloadPath.Clear();
		Flags.Clear(event::CutsceneSoundManagerFlag_Preload);
	}
	else
	{
		if (Flags.Test(event::CutsceneSoundManagerFlag_Play))
		{
			SoundManager.Stop(SoundHandle, 1.0f);

			SoundHandle = fw::SoundHandle();
			PlayPath.Clear();
			Flags.Clear(event::CutsceneSoundManagerFlag_Play);
			Flags.Clear(event::CutsceneSoundManagerFlag_Pause);
		}

		SoundHandle = SoundManager.PlayBgm(event::Extend::Wav(InPath), 1.0f, false, fw::SoundCategory_EventCutscene);

		SoundManager.Pause(SoundHandle, false, 0.0f);

		if (not SoundHandle)
		{
			return;
		}
	}

	PlayPath = InPath;
	Flags.Set(event::CutsceneSoundManagerFlag_Play);
}

void event::CutsceneSoundManager::PlayAuto(const char* InName)
{
	mm::Str256 Path;

	MakePath(Path, InName);
	Play(Path);
}

void event::CutsceneSoundManager::Stop()
{
	fw::SoundManager& SoundManager = fw::SoundManager::Get();

	if (Flags.Test(event::CutsceneSoundManagerFlag_Preload))
	{
		SoundManager.Stop(PreloadSoundHandle, 1.0f);

		PreloadSoundHandle = fw::SoundHandle();
		PreloadPath.Clear();
		Flags.Clear(event::CutsceneSoundManagerFlag_Preload);
	}

	if (Flags.Test(event::CutsceneSoundManagerFlag_Play))
	{
		SoundManager.Stop(SoundHandle, 1.0f);

		SoundHandle = fw::SoundHandle();
		PlayPath.Clear();
		Flags.Clear(event::CutsceneSoundManagerFlag_Play);
		Flags.Clear(event::CutsceneSoundManagerFlag_Pause);
	}
}

void event::CutsceneSoundManager::Pause(bool bInPause)
{
	if (not IsPlay())
	{
		return;
	}

	if (IsPause() == bInPause)
	{
		return;
	}

	fw::SoundManager& SoundManager = fw::SoundManager::Get();

	float PlayTime;
	bool bPlayTime = SoundManager.GetPlayTime(SoundHandle, PlayTime);

	float TotalTime;
	bool bTotalTime = SoundManager.GetTotalTime(SoundHandle, TotalTime);

	if (bPlayTime and bTotalTime and PlayTime > 0.0f and TotalTime > 0.0f and PlayTime >= (TotalTime - 0.5f))
	{
		SoundManager.Pause(SoundHandle, false, 0.0f);
		SoundManager.Stop(SoundHandle, 0.0f);
	}
	else
	{
		SoundManager.Pause(SoundHandle, bInPause, 0.0f);
	}

	if (bInPause)
	{
		Flags.Set(event::CutsceneSoundManagerFlag_Pause);
	}
	else
	{
		Flags.Clear(event::CutsceneSoundManagerFlag_Pause);
	}
}

void event::CutsceneSoundManager::SetSyncFrame(float InFrame)
{
	if (not IsPlay())
	{
		return;
	}

	fw::SoundManager::Get().SetPlayTime(SoundHandle, ml::FrameToTime(SyncFrameOffset + InFrame));
}

void event::CutsceneSoundManager::SetSyncFrameOffset(float InFrameOffset)
{
	SyncFrameOffset = InFrameOffset;
}

void event::CutsceneSoundManager::MakePath(mm::Str256& OutPath, const char* InName) const
{
	OutPath = mm::Str256::Format("/stream/cs/%s/%s", fw::Language::GetVoiceFolder(), InName);

	if (mm::String::Equals(InName, "bf09170100")
		or mm::String::Equals(InName, "bf09370100")
		or mm::String::Equals(InName, "bf10430100")
		or mm::String::Equals(InName, "bf10440100")
		or mm::String::Equals(InName, "bf10460100"))
	{
		if (event::StatusManager::Get().IsPneumaNameHikari())
		{
			OutPath.Append("_s");
		}
		else
		{
			OutPath.Append("_h");
		}
	}
}

float event::CutsceneSoundManager::GetPlayFrame() const
{
	if (not IsPlay())
	{
		return 0.0f;
	}

	float PlayTime;

	if (not fw::SoundManager::Get().GetPlayTime(SoundHandle, PlayTime))
	{
		return 0.0f;
	}

	return ml::TimeToFrame(PlayTime);
}

float event::CutsceneSoundManager::GetTotalFrame() const
{
	if (not IsPlay())
	{
		return 0.0f;
	}

	float TotalTime;

	if (not fw::SoundManager::Get().GetTotalTime(SoundHandle, TotalTime))
	{
		return 0.0f;
	}

	return ml::TimeToFrame(TotalTime);
}

float event::CutsceneSoundManager::GetSyncFrame() const
{
	if (not IsPlay())
	{
		return 0.0f;
	}

	float PlayTime;

	if (not fw::SoundManager::Get().GetPlayTime(SoundHandle, PlayTime))
	{
		return 0.0f;
	}

	return mm::Math::Max(ml::TimeToFrame(PlayTime) - SyncFrameOffset, 0.0f);
}

float event::CutsceneSoundManager::GetStartedTotalFrame() const
{
	return StartedTotalFrame;
}

bool event::CutsceneSoundManager::IsLoading() const
{
	if (not Flags.Test(event::CutsceneSoundManagerFlag_Preload))
	{
		return false;
	}

	return fw::SoundManager::Get().IsPreparing(PreloadSoundHandle);
}

bool event::CutsceneSoundManager::IsPlay() const
{
	return Flags.Test(event::CutsceneSoundManagerFlag_Play);
}

bool event::CutsceneSoundManager::IsPause() const
{
	return Flags.Test(event::CutsceneSoundManagerFlag_Pause);
}
