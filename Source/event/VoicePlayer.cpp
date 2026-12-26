#include "VoicePlayer.h"

#include "FrameManager.h"
#include "SkipManager.h"

#include "fw/SoundCommon.h"
#include "fw/SoundManager.h"

#include "gf/GfInfo.h"

event::VoicePlayer::VoicePlayer()
{
}

event::VoicePlayer::~VoicePlayer()
{
}

void event::VoicePlayer::Clear()
{
	Stop(10.0f);
	ClearPreload();
}

void event::VoicePlayer::ClearPreload()
{
	StopWaiting();

	PreloadVoices.Clear();
}

void event::VoicePlayer::Update()
{
	fw::SoundManager& SoundManager = fw::SoundManager::Get();

	if (not Flags.Test(event::VoicePlayerFlag_Pause) and Flags.Test(event::VoicePlayerFlag_Delay))
	{
		PlayDelayRemaining -= ml::TimeToFrame(GfInfo::GetFrameTime());

		if (PlayDelayRemaining < 0.0f)
		{
			if (PlaySoundHandle)
			{
				SoundManager.Start(PlaySoundHandle);
			}
			else
			{
				PlaySoundHandle = SoundManager.PlayVoice(PlayPath, 1.0f, false, fw::SoundCategory_EventVoice);

				if (PlaySoundHandle)
				{
					event::VoicePlayerVoice& Voice = Voices.Add();

					Voice.SoundHandle = PlaySoundHandle;
					Voice.Path = PlayPath;
				}
			}

			SoundManager.Pause(PlaySoundHandle, false, 0.0f);

			Flags.Clear(event::VoicePlayerFlag_Delay);
		}
	}

	if (PlaySoundHandle)
	{
		if (not SoundManager.IsPlaying(PlaySoundHandle) and not SoundManager.IsPreparing(PlaySoundHandle))
		{
			SoundManager.Pause(PlaySoundHandle, false, 0.0f);
			SoundManager.Stop(PlaySoundHandle, 0.0f);

			PlaySoundHandle = fw::SoundHandle();
			PlayPath.Clear();
		}

		if (event::SkipManager::Get().IsSkip())
		{
			Stop(10.0f);
		}
	}

	if (WaitSoundHandle)
	{
		if (not SoundManager.IsPlaying(WaitSoundHandle))
		{
			StopWaiting();
		}
	}

	for (uint32 i = 0; i < Voices.GetSize(); ++i)
	{
		if (not SoundManager.IsPlaying(Voices[i].SoundHandle))
		{
			SoundManager.Pause(Voices[i].SoundHandle, false, 0.0f);
			SoundManager.Stop(Voices[i].SoundHandle, 0.0f);

			Voices.RemoveAt(i);

			--i;
		}
	}

	if (not PreloadVoices.IsEmpty())
	{
		float Frame = event::FrameManager::Get().GetFrame();

		PreloadVoices.RemoveAllWhere([&](const event::VoicePlayerPreloadVoice& IterPreloadVoice)
		{
			return Frame >= IterPreloadVoice.Frame;
		});
	}

	if (WaitSoundHandle)
	{
		if (event::SkipManager::Get().IsSkip())
		{
			StopWaiting();
		}
	}
	else
	{
		if (not PreloadVoices.IsEmpty())
		{
			StartWaiting((*PreloadVoices.Front()).Path);
		}
	}
}

void event::VoicePlayer::SetMultipleMode(bool bInEnable)
{
	if (bInEnable)
	{
		Flags.Set(event::VoicePlayerFlag_MultipleMode);
	}
	else
	{
		Flags.Clear(event::VoicePlayerFlag_MultipleMode);
	}
}

void event::VoicePlayer::Preload(float InFrame, const char* InPath)
{
	if (PreloadVoices.IsFull())
	{
		PreloadVoices.Remove(PreloadVoices.Front());
	}

	event::VoicePlayerPreloadVoice& PreloadVoice = PreloadVoices.Add();

	PreloadVoice.Frame = InFrame;
	PreloadVoice.Path = InPath;
}

bool event::VoicePlayer::Play(const char* InPath, float InDelayFrames)
{
	if (event::SkipManager::Get().IsSkip())
	{
		return false;
	}

	fw::SoundManager& SoundManager = fw::SoundManager::Get();

	if (Flags.Test(event::VoicePlayerFlag_MultipleMode))
	{
		PlayPath.Clear();
		PlayDelayRemaining = 0.0f;
		Flags.Clear(event::VoicePlayerFlag_Delay);
	}
	else
	{
		Stop(10.0f);
	}

	if (WaitSoundHandle and WaitPath.Equals(InPath))
	{
		PlaySoundHandle = WaitSoundHandle;
		PlayPath = WaitPath;

		if (InDelayFrames > 0.0f)
		{
			PlayDelayRemaining = InDelayFrames;
			Flags.Set(event::VoicePlayerFlag_Delay);
		}
		else
		{
			SoundManager.Start(PlaySoundHandle);

			Flags.Clear(event::VoicePlayerFlag_Delay);
		}

		PreloadVoices.RemoveWhere([&](const event::VoicePlayerPreloadVoice& IterPreloadVoice)
		{
			return IterPreloadVoice.Path.Equals(WaitPath);
		});

		WaitPath.Clear();
		WaitSoundHandle = fw::SoundHandle();
	}
	else
	{
		if (InDelayFrames > 0.0f)
		{
			PlaySoundHandle = fw::SoundHandle();
			PlayPath = InPath;
			PlayDelayRemaining = InDelayFrames;
			Flags.Set(event::VoicePlayerFlag_Delay);
		}
		else
		{
			PlaySoundHandle = SoundManager.PlayVoice(InPath, 1.0f, false, fw::SoundCategory_EventVoice);

			SoundManager.Pause(PlaySoundHandle, false, 0.0f);

			PlayPath = InPath;
			Flags.Clear(event::VoicePlayerFlag_Delay);
		}

		StopWaiting();
	}

	if (Voices.IsFull())
	{
		SoundManager.Stop(Voices[0].SoundHandle, ml::FrameToTime(10.0f));

		Voices.RemoveAt(0);
	}

	if (PlaySoundHandle)
	{
		event::VoicePlayerVoice& Voice = Voices.Add();

		Voice.SoundHandle = PlaySoundHandle;
		Voice.Path = InPath;
	}

	if (Flags.Test(event::VoicePlayerFlag_Pause))
	{
		SoundManager.Pause(PlaySoundHandle, true, 0.0f);
	}

	return PlaySoundHandle != fw::SoundHandle();
}

void event::VoicePlayer::Pause(bool bInEnable)
{
	if (IsPause() == bInEnable)
	{
		return;
	}

	fw::SoundManager& SoundManager = fw::SoundManager::Get();

	for (uint32 i = 0; i < Voices.GetSize(); ++i)
	{
		float PlayTime;
		bool bPlayTime = SoundManager.GetPlayTime(Voices[i].SoundHandle, PlayTime);

		float TotalTime;
		bool bTotalTime = SoundManager.GetTotalTime(Voices[i].SoundHandle, TotalTime);

		if (bPlayTime and bTotalTime and PlayTime > 0.0f and TotalTime > 0.0f and PlayTime >= (TotalTime - 0.5f))
		{
			SoundManager.Pause(Voices[i].SoundHandle, false, 0.0f);
			SoundManager.Stop(Voices[i].SoundHandle, 0.0f);
		}
		else
		{
			SoundManager.Pause(Voices[i].SoundHandle, bInEnable, 0.0f);
		}
	}

	if (bInEnable)
	{
		Flags.Set(event::VoicePlayerFlag_Pause);
	}
	else
	{
		Flags.Clear(event::VoicePlayerFlag_Pause);
	}
}

void event::VoicePlayer::Stop(float InFadeFrames)
{
	fw::SoundManager& SoundManager = fw::SoundManager::Get();

	PlaySoundHandle = fw::SoundHandle();

	for (uint32 i = 0; i < Voices.GetSize(); ++i)
	{
		SoundManager.Pause(Voices[i].SoundHandle, false, 0.0f);
		SoundManager.Stop(Voices[i].SoundHandle, ml::FrameToTime(InFadeFrames));
	}

	Voices.Clear();
	PlayPath.Clear();
	PlayDelayRemaining = 0.0f;
	Flags.Clear(event::VoicePlayerFlag_Delay);
}

void event::VoicePlayer::StartWaiting(const char* InPath)
{
	if (event::SkipManager::Get().IsSkip())
	{
		return;
	}

	if (WaitPath.Equals(InPath))
	{
		return;
	}

	StopWaiting();

	WaitPath = InPath;
	WaitSoundHandle = fw::SoundManager::Get().PlayVoice(InPath, 1.0f, true, fw::SoundCategory_EventVoice);
}

void event::VoicePlayer::StopWaiting()
{
	if (WaitSoundHandle)
	{
		fw::SoundManager::Get().Stop(WaitSoundHandle, 0.0f);

		WaitSoundHandle = fw::SoundHandle();
	}

	WaitPath.Clear();
}

bool event::VoicePlayer::IsPlay() const
{
	return PlaySoundHandle != fw::SoundHandle();
}

bool event::VoicePlayer::IsPause() const
{
	return Flags.Test(event::VoicePlayerFlag_Pause);
}

float event::VoicePlayer::GetPlayFrame() const
{
	if (not IsPlay())
	{
		return 0.0f;
	}

	float PlayTime;

	if (not fw::SoundManager::Get().GetPlayTime(PlaySoundHandle, PlayTime))
	{
		return 0.0f;
	}

	return ml::TimeToFrame(PlayTime);
}

float event::VoicePlayer::GetTotalFrame() const
{
	if (not IsPlay())
	{
		return 0.0f;
	}

	float TotalTime;

	if (not fw::SoundManager::Get().GetTotalTime(PlaySoundHandle, TotalTime))
	{
		return 0.0f;
	}

	return ml::TimeToFrame(TotalTime);
}
