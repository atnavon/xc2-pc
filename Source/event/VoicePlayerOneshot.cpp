#include "VoicePlayerOneshot.h"

#include "SkipManager.h"

#include "fw/SoundCommon.h"
#include "fw/SoundManager.h"

event::VoicePlayerOneshot::VoicePlayerOneshot()
{
}

event::VoicePlayerOneshot::~VoicePlayerOneshot()
{
}

void event::VoicePlayerOneshot::Clear()
{
	Stop(10.0f);
}

void event::VoicePlayerOneshot::Update()
{
	fw::SoundManager& SoundManager = fw::SoundManager::Get();

	for (uint32 i = 0; i < SoundHandles.GetSize(); ++i)
	{
		if (not SoundManager.IsPlaying(SoundHandles[i]))
		{
			SoundHandles.RemoveAt(i);

			--i;
		}
	}

	if (event::SkipManager::Get().IsSkip())
	{
		Clear();
	}
}

bool event::VoicePlayerOneshot::Play(const char* InPath, float InVolume)
{
	if (event::SkipManager::Get().IsSkip())
	{
		return true;
	}

	fw::SoundManager& SoundManager = fw::SoundManager::Get();
	fw::SoundHandle SoundHandle = SoundManager.PlayVoice(InPath, InVolume, false, fw::SoundCategory_EventVoice);

	if (not SoundHandle)
	{
		return false;
	}

	SoundManager.Pause(SoundHandle, Flags.Test(event::VoicePlayerOneshotFlag_Pause), 0.0f);

	if (SoundHandles.IsFull())
	{
		SoundManager.Stop(SoundHandles[0], ml::FrameToTime(10.0f));

		SoundHandles.RemoveAt(0);
	}

	SoundHandles.Add(SoundHandle);

	return true;
}

void event::VoicePlayerOneshot::Stop(float InFadeFrames)
{
	fw::SoundManager& SoundManager = fw::SoundManager::Get();

	for (uint32 i = 0; i < SoundHandles.GetSize(); ++i)
	{
		SoundManager.Pause(SoundHandles[i], false, 0.0f);
		SoundManager.Stop(SoundHandles[i], ml::FrameToTime(InFadeFrames));
	}

	SoundHandles.Clear();
	Flags.Clear();
}

void event::VoicePlayerOneshot::Pause(bool bInEnable)
{
	if (IsPause() == bInEnable)
	{
		return;
	}

	fw::SoundManager& SoundManager = fw::SoundManager::Get();

	for (uint32 i = 0; i < SoundHandles.GetSize(); ++i)
	{
		SoundManager.Pause(SoundHandles[i], bInEnable, 0.0f);
	}

	if (bInEnable)
	{
		Flags.Set(event::VoicePlayerOneshotFlag_Pause);
	}
	else
	{
		Flags.Clear(event::VoicePlayerOneshotFlag_Pause);
	}
}

bool event::VoicePlayerOneshot::IsPause() const
{
	return Flags.Test(event::VoicePlayerOneshotFlag_Pause);
}
