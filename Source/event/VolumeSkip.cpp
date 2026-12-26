#include "VolumeSkip.h"

#include "VolumePlayer.h"

event::VolumeSkip::VolumeSkip()
{
	for (uint32 i = 0; i < event::VolumeSkipCategory_COUNT; ++i)
	{
		ResetVolume[i] = 1.0f;
	}
}

event::VolumeSkip::~VolumeSkip()
{
}

void event::VolumeSkip::Clear()
{
	Flags.Clear();
	Volume = 0.0f;

	for (uint32 i = 0; i < event::VolumeSkipCategory_COUNT; ++i)
	{
		ResetVolume[i] = 1.0f;
	}
}

void event::VolumeSkip::Start()
{
	if (Flags.Test(event::VolumeSkipFlag_Enable) and not Flags.Test(event::VolumeSkipFlag_Active))
	{
		event::VolumePlayer::Get().Change(fw::SoundCategory_Bgm, Volume, FadeInDuration);
		event::VolumePlayer::Get().Change(fw::SoundCategory_Voice, Volume, FadeInDuration);
		event::VolumePlayer::Get().Change(fw::SoundCategory_Battle, Volume, FadeInDuration);
		event::VolumePlayer::Get().Change(fw::SoundCategory_Field, Volume, FadeInDuration);
		event::VolumePlayer::Get().Change(fw::SoundCategory_Gimmick, Volume, FadeInDuration);
		event::VolumePlayer::Get().Change(fw::SoundCategory_Env, Volume, FadeInDuration);
		event::VolumePlayer::Get().Change(fw::SoundCategory_Weather, Volume, FadeInDuration);
		event::VolumePlayer::Get().Change(fw::SoundCategory_EventCutscene, Volume, FadeInDuration);
		event::VolumePlayer::Get().Change(fw::SoundCategory_EventVoice, Volume, FadeInDuration);
		event::VolumePlayer::Get().Change(fw::SoundCategory_EventSe, Volume, FadeInDuration);
		event::VolumePlayer::Get().Change(fw::SoundCategory_Character, Volume, FadeInDuration);
		event::VolumePlayer::Get().Change(fw::SoundCategory_CharacterNoSlow, Volume, FadeInDuration);
		event::VolumePlayer::Get().Change(fw::SoundCategory_EnemyVoice, Volume, FadeInDuration);
		event::VolumePlayer::Get().Change(fw::SoundCategory_NarratorVoice, Volume, FadeInDuration);

		Flags.Set(event::VolumeSkipFlag_Active);
	}
}

void event::VolumeSkip::End()
{
	if (Flags.Test(event::VolumeSkipFlag_Active))
	{
		event::VolumePlayer::Get().Change(fw::SoundCategory_Bgm, ResetVolume[event::VolumeSkipCategory_Bgm], FadeOutDuration);
		event::VolumePlayer::Get().Change(fw::SoundCategory_Voice, ResetVolume[event::VolumeSkipCategory_Voice], FadeOutDuration);
		event::VolumePlayer::Get().Change(fw::SoundCategory_Battle, ResetVolume[event::VolumeSkipCategory_Battle], FadeOutDuration);
		event::VolumePlayer::Get().Change(fw::SoundCategory_Field, ResetVolume[event::VolumeSkipCategory_Field], FadeOutDuration);
		event::VolumePlayer::Get().Change(fw::SoundCategory_Gimmick, ResetVolume[event::VolumeSkipCategory_Gimmick], FadeOutDuration);
		event::VolumePlayer::Get().Change(fw::SoundCategory_Env, ResetVolume[event::VolumeSkipCategory_Env], FadeOutDuration);
		event::VolumePlayer::Get().Change(fw::SoundCategory_Weather, ResetVolume[event::VolumeSkipCategory_Weather], FadeOutDuration);
		event::VolumePlayer::Get().Change(fw::SoundCategory_EventCutscene, ResetVolume[event::VolumeSkipCategory_EventCutscene], FadeOutDuration);
		event::VolumePlayer::Get().Change(fw::SoundCategory_EventVoice, ResetVolume[event::VolumeSkipCategory_EventVoice], FadeOutDuration);
		event::VolumePlayer::Get().Change(fw::SoundCategory_EventSe, ResetVolume[event::VolumeSkipCategory_EventSe], FadeOutDuration);
		event::VolumePlayer::Get().Change(fw::SoundCategory_Character, ResetVolume[event::VolumeSkipCategory_Character], FadeOutDuration);
		event::VolumePlayer::Get().Change(fw::SoundCategory_CharacterNoSlow, ResetVolume[event::VolumeSkipCategory_CharacterNoSlow], FadeOutDuration);
		event::VolumePlayer::Get().Change(fw::SoundCategory_EnemyVoice, ResetVolume[event::VolumeSkipCategory_EnemyVoice], FadeOutDuration);
		event::VolumePlayer::Get().Change(fw::SoundCategory_NarratorVoice, ResetVolume[event::VolumeSkipCategory_NarratorVoice], FadeOutDuration);

		Flags.Clear(event::VolumeSkipFlag_Active);
	}
}

void event::VolumeSkip::Set(bool bInEnable, float InVolume, float InFadeInDuration, float InFadeOutDuration, const mm::InlineArray<float, event::VolumeSkipCategory_COUNT>* InResetVolume)
{
	if (bInEnable)
	{
		Flags.Set(event::VolumeSkipFlag_Enable);
	}
	else
	{
		Flags.Clear(event::VolumeSkipFlag_Enable);
	}

	Volume = InVolume;
	FadeInDuration = InFadeInDuration;
	FadeOutDuration = InFadeOutDuration;

	if (InResetVolume)
	{
		ResetVolume = *InResetVolume;
	}
	else
	{
		for (uint32 i = 0; i < event::VolumeSkipCategory_COUNT; ++i)
		{
			ResetVolume[i] = 1.0f;
		}
	}
}

void event::VolumeSkip::SetResetVolume(event::VolumeSkipCategory InCategory, float InResetVolume)
{
	ResetVolume[InCategory] = InResetVolume;
}

bool event::VolumeSkip::IsActive() const
{
	return Flags.Test(event::VolumeSkipFlag_Active);
}
