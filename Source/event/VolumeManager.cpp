#include "VolumeManager.h"

#include "SkipManager.h"
#include "VolumePlayer.h"

#include "fw/SoundManager.h"

event::VolumeManager::VolumeManager()
{
}

event::VolumeManager::~VolumeManager()
{
}

void event::VolumeManager::IManager_OnMessage(event::MessageType InType)
{
	switch (InType)
	{
		case event::MessageType_Login:
		{
			Init();

			break;
		}
		case event::MessageType_Logout:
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

void event::VolumeManager::Init()
{
	SetResetVolume();

	VolumeSeamless.Clear();
	VolumeSkip.Clear();

	event::VolumePlayer::Get().Clear();
}

void event::VolumeManager::Update()
{
	VolumeSeamless.Update();

	event::VolumePlayer::Get().Update();
}

void event::VolumeManager::Clear()
{
	SetResetVolume();

	for (uint32 i = 0; i < event::VolumeCategory_COUNT; ++i)
	{
		ResetCategoryVolume(event::VolumeCategory(i), 30.0f);
	}

	VolumeSeamless.Clear();
	VolumeSkip.Clear();

	event::VolumePlayer::Get().Clear();
}

void event::VolumeManager::ChangeCategoryVolume(event::VolumeCategory InCategory, float InVolume, float InFadeDuration)
{
	if (not fw::SoundManager::GetPtr())
	{
		return;
	}

	if (event::SkipManager::Get().IsSkip())
	{
		InFadeDuration = 0.0f;
	}

	switch (InCategory)
	{
		case event::VolumeCategory_Bgm:
		{
			if (not VolumeSkip.IsActive())
			{
				event::VolumePlayer::Get().Change(fw::SoundCategory_Bgm, InVolume, InFadeDuration);
			}

			VolumeSeamless.Mask(event::VolumeSeamlessCategory_Bgm, true);
			VolumeSkip.SetResetVolume(event::VolumeSkipCategory_Bgm, InVolume);

			break;
		}
		case event::VolumeCategory_Field:
		{
			if (not VolumeSkip.IsActive())
			{
				event::VolumePlayer::Get().Change(fw::SoundCategory_Field, InVolume, InFadeDuration);
			}

			VolumeSeamless.Mask(event::VolumeSeamlessCategory_Field, true);
			VolumeSkip.SetResetVolume(event::VolumeSkipCategory_Field, InVolume);

			break;
		}
		case event::VolumeCategory_Gimmick:
		{
			if (not VolumeSkip.IsActive())
			{
				event::VolumePlayer::Get().Change(fw::SoundCategory_Gimmick, InVolume, InFadeDuration);
			}

			VolumeSeamless.Mask(event::VolumeSeamlessCategory_Gimmick, true);
			VolumeSkip.SetResetVolume(event::VolumeSkipCategory_Gimmick, InVolume);

			break;
		}
		case event::VolumeCategory_Env:
		{
			if (not VolumeSkip.IsActive())
			{
				event::VolumePlayer::Get().Change(fw::SoundCategory_Env, InVolume, InFadeDuration);
			}

			VolumeSeamless.Mask(event::VolumeSeamlessCategory_Env, true);
			VolumeSkip.SetResetVolume(event::VolumeSkipCategory_Env, InVolume);

			break;
		}
		case event::VolumeCategory_Weather:
		{
			if (not VolumeSkip.IsActive())
			{
				event::VolumePlayer::Get().Change(fw::SoundCategory_Weather, InVolume, InFadeDuration);
			}

			VolumeSeamless.Mask(event::VolumeSeamlessCategory_Weather, true);
			VolumeSkip.SetResetVolume(event::VolumeSkipCategory_Weather, InVolume);

			break;
		}
		case event::VolumeCategory_EventCutscene:
		{
			if (not VolumeSkip.IsActive())
			{
				event::VolumePlayer::Get().Change(fw::SoundCategory_EventCutscene, InVolume, InFadeDuration);
			}

			VolumeSkip.SetResetVolume(event::VolumeSkipCategory_EventCutscene, InVolume);

			break;
		}
		case event::VolumeCategory_EventVoice:
		{
			if (not VolumeSkip.IsActive())
			{
				event::VolumePlayer::Get().Change(fw::SoundCategory_EventVoice, InVolume, InFadeDuration);
			}

			VolumeSeamless.Mask(event::VolumeSeamlessCategory_EventVoice, true);
			VolumeSkip.SetResetVolume(event::VolumeSkipCategory_EventVoice, InVolume);

			break;
		}
		case event::VolumeCategory_EventSe:
		{
			if (not VolumeSkip.IsActive())
			{
				event::VolumePlayer::Get().Change(fw::SoundCategory_EventSe, InVolume, InFadeDuration);
			}

			VolumeSeamless.Mask(event::VolumeSeamlessCategory_EventSe, true);
			VolumeSkip.SetResetVolume(event::VolumeSkipCategory_EventSe, InVolume);

			break;
		}
	}
}

void event::VolumeManager::ResetCategoryVolume(event::VolumeCategory InCategory, float InFadeDuration)
{
	if (not fw::SoundManager::GetPtr())
	{
		return;
	}

	if (event::SkipManager::Get().IsSkip())
	{
		InFadeDuration = 0.0f;
	}

	switch (InCategory)
	{
		case event::VolumeCategory_Bgm:
		{
			if (not VolumeSkip.IsActive())
			{
				event::VolumePlayer::Get().Change(fw::SoundCategory_Bgm, ResetVolume[event::VolumeCategory_Bgm], InFadeDuration);
			}

			VolumeSeamless.Mask(event::VolumeSeamlessCategory_Bgm, false);
			VolumeSkip.SetResetVolume(event::VolumeSkipCategory_Bgm, ResetVolume[event::VolumeCategory_Bgm]);

			break;
		}
		case event::VolumeCategory_Voice:
		{
			if (not VolumeSkip.IsActive())
			{
				event::VolumePlayer::Get().Change(fw::SoundCategory_Voice, ResetVolume[event::VolumeCategory_Voice], InFadeDuration);
			}

			VolumeSeamless.Mask(event::VolumeSeamlessCategory_Voice, false);
			VolumeSkip.SetResetVolume(event::VolumeSkipCategory_Voice, ResetVolume[event::VolumeCategory_Voice]);

			break;
		}
		case event::VolumeCategory_Battle:
		{
			if (not VolumeSkip.IsActive())
			{
				event::VolumePlayer::Get().Change(fw::SoundCategory_Battle, ResetVolume[event::VolumeCategory_Battle], InFadeDuration);
			}

			VolumeSeamless.Mask(event::VolumeSeamlessCategory_Battle, false);
			VolumeSkip.SetResetVolume(event::VolumeSkipCategory_Battle, ResetVolume[event::VolumeCategory_Battle]);

			break;
		}
		case event::VolumeCategory_Field:
		{
			if (not VolumeSkip.IsActive())
			{
				event::VolumePlayer::Get().Change(fw::SoundCategory_Field, ResetVolume[event::VolumeCategory_Field], InFadeDuration);
			}

			VolumeSeamless.Mask(event::VolumeSeamlessCategory_Field, false);
			VolumeSkip.SetResetVolume(event::VolumeSkipCategory_Field, ResetVolume[event::VolumeCategory_Field]);

			break;
		}
		case event::VolumeCategory_Gimmick:
		{
			if (not VolumeSkip.IsActive())
			{
				event::VolumePlayer::Get().Change(fw::SoundCategory_Gimmick, ResetVolume[event::VolumeCategory_Gimmick], InFadeDuration);
			}

			VolumeSeamless.Mask(event::VolumeSeamlessCategory_Gimmick, false);
			VolumeSkip.SetResetVolume(event::VolumeSkipCategory_Gimmick, ResetVolume[event::VolumeCategory_Gimmick]);

			break;
		}
		case event::VolumeCategory_Env:
		{
			if (not VolumeSkip.IsActive())
			{
				event::VolumePlayer::Get().Change(fw::SoundCategory_Env, ResetVolume[event::VolumeCategory_Env], InFadeDuration);
			}

			VolumeSeamless.Mask(event::VolumeSeamlessCategory_Env, false);
			VolumeSkip.SetResetVolume(event::VolumeSkipCategory_Env, ResetVolume[event::VolumeCategory_Env]);

			break;
		}
		case event::VolumeCategory_Weather:
		{
			if (not VolumeSkip.IsActive())
			{
				event::VolumePlayer::Get().Change(fw::SoundCategory_Weather, ResetVolume[event::VolumeCategory_Weather], InFadeDuration);
			}

			VolumeSeamless.Mask(event::VolumeSeamlessCategory_Weather, false);
			VolumeSkip.SetResetVolume(event::VolumeSkipCategory_Weather, ResetVolume[event::VolumeCategory_Weather]);

			break;
		}
		case event::VolumeCategory_EventCutscene:
		{
			if (not VolumeSkip.IsActive())
			{
				event::VolumePlayer::Get().Change(fw::SoundCategory_EventCutscene, ResetVolume[event::VolumeCategory_EventCutscene], InFadeDuration);
			}

			VolumeSkip.SetResetVolume(event::VolumeSkipCategory_EventCutscene, ResetVolume[event::VolumeCategory_EventCutscene]);

			break;
		}
		case event::VolumeCategory_EventVoice:
		{
			if (not VolumeSkip.IsActive())
			{
				event::VolumePlayer::Get().Change(fw::SoundCategory_EventVoice, ResetVolume[event::VolumeCategory_EventVoice], InFadeDuration);
			}

			VolumeSeamless.Mask(event::VolumeSeamlessCategory_EventVoice, false);
			VolumeSkip.SetResetVolume(event::VolumeSkipCategory_EventVoice, ResetVolume[event::VolumeCategory_EventVoice]);

			break;
		}
		case event::VolumeCategory_EventSe:
		{
			if (not VolumeSkip.IsActive())
			{
				event::VolumePlayer::Get().Change(fw::SoundCategory_EventSe, ResetVolume[event::VolumeCategory_EventSe], InFadeDuration);
			}

			VolumeSeamless.Mask(event::VolumeSeamlessCategory_EventSe, false);
			VolumeSkip.SetResetVolume(event::VolumeSkipCategory_EventSe, ResetVolume[event::VolumeCategory_EventSe]);

			break;
		}
		case event::VolumeCategory_Character:
		{
			if (not VolumeSkip.IsActive())
			{
				event::VolumePlayer::Get().Change(fw::SoundCategory_Character, ResetVolume[event::VolumeCategory_Character], InFadeDuration);
			}

			VolumeSeamless.Mask(event::VolumeSeamlessCategory_Character, false);
			VolumeSkip.SetResetVolume(event::VolumeSkipCategory_Character, ResetVolume[event::VolumeCategory_Character]);

			break;
		}
		case event::VolumeCategory_CharacterNoSlow:
		{
			if (not VolumeSkip.IsActive())
			{
				event::VolumePlayer::Get().Change(fw::SoundCategory_CharacterNoSlow, ResetVolume[event::VolumeCategory_CharacterNoSlow], InFadeDuration);
			}

			VolumeSeamless.Mask(event::VolumeSeamlessCategory_CharacterNoSlow, false);
			VolumeSkip.SetResetVolume(event::VolumeSkipCategory_CharacterNoSlow, ResetVolume[event::VolumeCategory_CharacterNoSlow]);

			break;
		}
		case event::VolumeCategory_EnemyVoice:
		{
			if (not VolumeSkip.IsActive())
			{
				event::VolumePlayer::Get().Change(fw::SoundCategory_EnemyVoice, ResetVolume[event::VolumeCategory_EnemyVoice], InFadeDuration);
			}

			VolumeSeamless.Mask(event::VolumeSeamlessCategory_EnemyVoice, false);
			VolumeSkip.SetResetVolume(event::VolumeSkipCategory_EnemyVoice, ResetVolume[event::VolumeCategory_EnemyVoice]);

			break;
		}
		case event::VolumeCategory_NarratorVoice:
		{
			if (not VolumeSkip.IsActive())
			{
				event::VolumePlayer::Get().Change(fw::SoundCategory_NarratorVoice, ResetVolume[event::VolumeCategory_NarratorVoice], InFadeDuration);
			}

			VolumeSeamless.Mask(event::VolumeSeamlessCategory_NarratorVoice, false);
			VolumeSkip.SetResetVolume(event::VolumeSkipCategory_NarratorVoice, ResetVolume[event::VolumeCategory_NarratorVoice]);

			break;
		}
	}
}

void event::VolumeManager::SetResetVolume(const mm::InlineArray<float, event::VolumeCategory_COUNT>* InResetVolume)
{
	if (InResetVolume)
	{
		ResetVolume = *InResetVolume;
	}
	else
	{
		for (uint32 i = 0; i < event::VolumeCategory_COUNT; ++i)
		{
			ResetVolume[i] = 1.0f;
		}
	}
}

void event::VolumeManager::SetSeamlessVolume(bool bInEnable, float InVolume, event::VolumeSeamlessCategoryBitmap InTargetBitmap, const mm::InlineArray<float, event::VolumeSeamlessCategory_COUNT>* InResetVolume)
{
	VolumeSeamless.Set(bInEnable, InVolume, InTargetBitmap, InResetVolume);
}

void event::VolumeManager::SetSkipVolume(bool bInEnable, float InVolume, float InFadeInDuration, float InFadeOutDuration, const mm::InlineArray<float, event::VolumeSkipCategory_COUNT>* InResetVolume)
{
	VolumeSkip.Set(bInEnable, InVolume, InFadeInDuration, InFadeOutDuration, InResetVolume);
}

void event::VolumeManager::StartSeamlessVolume(float InDuration)
{
	if (not VolumeSkip.IsActive())
	{
		VolumeSeamless.Start(InDuration);
	}
}

void event::VolumeManager::EndSeamlessVolume(float InDuration)
{
	if (not VolumeSkip.IsActive())
	{
		VolumeSeamless.End(InDuration);
	}
}

void event::VolumeManager::StartSkipVolume()
{
	VolumeSkip.Start();
}

void event::VolumeManager::EndSkipVolume()
{
	VolumeSkip.End();
}
