#include "VolumeSeamless.h"

#include "VolumePlayer.h"

event::VolumeSeamless::VolumeSeamless()
{
	for (uint32 i = 0; i < event::VolumeSeamlessCategory_COUNT; ++i)
	{
		ResetVolume[i] = 1.0f;
	}
}

event::VolumeSeamless::~VolumeSeamless()
{
}

void event::VolumeSeamless::Clear()
{
	Flags.Clear();
	Life = 0.0f;
	Volume = 0.0f;
	MaskBitmap.Clear();

	for (uint32 i = 0; i < event::VolumeSeamlessCategory_COUNT; ++i)
	{
		ResetVolume[i] = 1.0f;
	}
}

void event::VolumeSeamless::Update()
{
	if (Flags.Test(event::VolumeSeamlessFlag_Start) or Flags.Test(event::VolumeSeamlessFlag_End))
	{
		if (Life >= 0.0f)
		{
			Life -= 1.0f;
		}

		if (Flags.Test(event::VolumeSeamlessFlag_End) and Life < 0.0f)
		{
			Flags.Clear(event::VolumeSeamlessFlag_End);
		}
	}
}

void event::VolumeSeamless::Start(float InDuration)
{
	if (Flags.Test(event::VolumeSeamlessFlag_Enable))
	{
		if (TargetBitmap.Test(event::VolumeSeamlessCategory_Voice) and not MaskBitmap.Test(event::VolumeSeamlessCategory_Voice))
		{
			event::VolumePlayer::Get().Change(fw::SoundCategory_Voice, Volume, InDuration);
		}

		if (TargetBitmap.Test(event::VolumeSeamlessCategory_Battle) and not MaskBitmap.Test(event::VolumeSeamlessCategory_Battle))
		{
			event::VolumePlayer::Get().Change(fw::SoundCategory_Battle, Volume, InDuration);
		}

		if (TargetBitmap.Test(event::VolumeSeamlessCategory_Field) and not MaskBitmap.Test(event::VolumeSeamlessCategory_Field))
		{
			event::VolumePlayer::Get().Change(fw::SoundCategory_Field, Volume, InDuration);
		}

		if (TargetBitmap.Test(event::VolumeSeamlessCategory_Gimmick) and not MaskBitmap.Test(event::VolumeSeamlessCategory_Gimmick))
		{
			event::VolumePlayer::Get().Change(fw::SoundCategory_Gimmick, Volume, InDuration);
		}

		if (TargetBitmap.Test(event::VolumeSeamlessCategory_Env) and not MaskBitmap.Test(event::VolumeSeamlessCategory_Env))
		{
			event::VolumePlayer::Get().Change(fw::SoundCategory_Env, Volume, InDuration);
		}

		if (TargetBitmap.Test(event::VolumeSeamlessCategory_Weather) and not MaskBitmap.Test(event::VolumeSeamlessCategory_Weather))
		{
			event::VolumePlayer::Get().Change(fw::SoundCategory_Weather, Volume, InDuration);
		}

		if (TargetBitmap.Test(event::VolumeSeamlessCategory_Character) and not MaskBitmap.Test(event::VolumeSeamlessCategory_Character))
		{
			event::VolumePlayer::Get().Change(fw::SoundCategory_Character, Volume, InDuration);
		}

		if (TargetBitmap.Test(event::VolumeSeamlessCategory_CharacterNoSlow) and not MaskBitmap.Test(event::VolumeSeamlessCategory_CharacterNoSlow))
		{
			event::VolumePlayer::Get().Change(fw::SoundCategory_CharacterNoSlow, Volume, InDuration);
		}

		if (TargetBitmap.Test(event::VolumeSeamlessCategory_EnemyVoice) and not MaskBitmap.Test(event::VolumeSeamlessCategory_EnemyVoice))
		{
			event::VolumePlayer::Get().Change(fw::SoundCategory_EnemyVoice, Volume, InDuration);
		}

		if (TargetBitmap.Test(event::VolumeSeamlessCategory_NarratorVoice) and not MaskBitmap.Test(event::VolumeSeamlessCategory_NarratorVoice))
		{
			event::VolumePlayer::Get().Change(fw::SoundCategory_NarratorVoice, Volume, InDuration);
		}

		Life = InDuration;
		Flags.Clear(event::VolumeSeamlessFlag_End);
		Flags.Set(event::VolumeSeamlessFlag_Start);
	}
}

void event::VolumeSeamless::End(float InDuration)
{
	if (Flags.Test(event::VolumeSeamlessFlag_Enable))
	{
		if (TargetBitmap.Test(event::VolumeSeamlessCategory_Bgm) and not MaskBitmap.Test(event::VolumeSeamlessCategory_Bgm))
		{
			event::VolumePlayer::Get().Change(fw::SoundCategory_Bgm, ResetVolume[event::VolumeSeamlessCategory_Bgm], InDuration);
		}

		if (TargetBitmap.Test(event::VolumeSeamlessCategory_Voice) and not MaskBitmap.Test(event::VolumeSeamlessCategory_Voice))
		{
			event::VolumePlayer::Get().Change(fw::SoundCategory_Voice, ResetVolume[event::VolumeSeamlessCategory_Voice], InDuration);
		}

		if (TargetBitmap.Test(event::VolumeSeamlessCategory_Battle) and not MaskBitmap.Test(event::VolumeSeamlessCategory_Battle))
		{
			event::VolumePlayer::Get().Change(fw::SoundCategory_Battle, ResetVolume[event::VolumeSeamlessCategory_Battle], InDuration);
		}

		if (TargetBitmap.Test(event::VolumeSeamlessCategory_Field) and not MaskBitmap.Test(event::VolumeSeamlessCategory_Field))
		{
			event::VolumePlayer::Get().Change(fw::SoundCategory_Field, ResetVolume[event::VolumeSeamlessCategory_Field], InDuration);
		}

		if (TargetBitmap.Test(event::VolumeSeamlessCategory_Gimmick) and not MaskBitmap.Test(event::VolumeSeamlessCategory_Gimmick))
		{
			event::VolumePlayer::Get().Change(fw::SoundCategory_Gimmick, ResetVolume[event::VolumeSeamlessCategory_Gimmick], InDuration);
		}

		if (TargetBitmap.Test(event::VolumeSeamlessCategory_Env) and not MaskBitmap.Test(event::VolumeSeamlessCategory_Env))
		{
			event::VolumePlayer::Get().Change(fw::SoundCategory_Env, ResetVolume[event::VolumeSeamlessCategory_Env], InDuration);
		}

		if (TargetBitmap.Test(event::VolumeSeamlessCategory_Weather) and not MaskBitmap.Test(event::VolumeSeamlessCategory_Weather))
		{
			event::VolumePlayer::Get().Change(fw::SoundCategory_Weather, ResetVolume[event::VolumeSeamlessCategory_Weather], InDuration);
		}

		if (TargetBitmap.Test(event::VolumeSeamlessCategory_EventVoice) and not MaskBitmap.Test(event::VolumeSeamlessCategory_EventVoice))
		{
			event::VolumePlayer::Get().Change(fw::SoundCategory_EventVoice, ResetVolume[event::VolumeSeamlessCategory_EventVoice], InDuration);
		}

		if (TargetBitmap.Test(event::VolumeSeamlessCategory_EventSe) and not MaskBitmap.Test(event::VolumeSeamlessCategory_EventSe))
		{
			event::VolumePlayer::Get().Change(fw::SoundCategory_EventSe, ResetVolume[event::VolumeSeamlessCategory_EventSe], InDuration);
		}

		if (TargetBitmap.Test(event::VolumeSeamlessCategory_Character) and not MaskBitmap.Test(event::VolumeSeamlessCategory_Character))
		{
			event::VolumePlayer::Get().Change(fw::SoundCategory_Character, ResetVolume[event::VolumeSeamlessCategory_Character], InDuration);
		}

		if (TargetBitmap.Test(event::VolumeSeamlessCategory_CharacterNoSlow) and not MaskBitmap.Test(event::VolumeSeamlessCategory_CharacterNoSlow))
		{
			event::VolumePlayer::Get().Change(fw::SoundCategory_CharacterNoSlow, ResetVolume[event::VolumeSeamlessCategory_CharacterNoSlow], InDuration);
		}

		if (TargetBitmap.Test(event::VolumeSeamlessCategory_EnemyVoice) and not MaskBitmap.Test(event::VolumeSeamlessCategory_EnemyVoice))
		{
			event::VolumePlayer::Get().Change(fw::SoundCategory_EnemyVoice, ResetVolume[event::VolumeSeamlessCategory_EnemyVoice], InDuration);
		}

		if (TargetBitmap.Test(event::VolumeSeamlessCategory_NarratorVoice) and not MaskBitmap.Test(event::VolumeSeamlessCategory_NarratorVoice))
		{
			event::VolumePlayer::Get().Change(fw::SoundCategory_NarratorVoice, ResetVolume[event::VolumeSeamlessCategory_NarratorVoice], InDuration);
		}

		Life = InDuration;
		Flags.Clear(event::VolumeSeamlessFlag_Start);
		Flags.Set(event::VolumeSeamlessFlag_End);
	}
}

void event::VolumeSeamless::Set(bool bInEnable, float InVolume, event::VolumeSeamlessCategoryBitmap InTargetBitmap, const mm::InlineArray<float, event::VolumeSeamlessCategory_COUNT>* InResetVolume)
{
	Flags.Set(event::VolumeSeamlessFlag_Enable, bInEnable);
	TargetBitmap = InTargetBitmap;
	Volume = InVolume;

	if (InResetVolume)
	{
		ResetVolume = *InResetVolume;
	}
	else
	{
		for (uint32 i = 0; i < event::VolumeSeamlessCategory_COUNT; ++i)
		{
			ResetVolume[i] = 1.0f;
		}
	}
}

void event::VolumeSeamless::Mask(event::VolumeSeamlessCategory InCategory, bool bInEnable)
{
	MaskBitmap.Set(InCategory, bInEnable);
}
