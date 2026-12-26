#include "VoiceManager.h"

#include "Extend.h"
#include "LipsyncManager.h"
#include "SkipManager.h"

#include "fw/Language.h"

event::VoiceManager::VoiceManager()
{
}

event::VoiceManager::~VoiceManager()
{
}

void event::VoiceManager::IManager_OnMessage(event::MessageType InType)
{
	switch (InType)
	{
		case event::MessageType_InitLast:
		case event::MessageType_ClearFirst:
		{
			Clear();

			break;
		}
		case event::MessageType_StartScene:
		case event::MessageType_StartPage:
		{
			Player.ClearPreload();

			break;
		}
		case event::MessageType_Update:
		{
			Update();

			break;
		}
	}
}

void event::VoiceManager::Clear()
{
	Player.Clear();
	PlayerOneshot.Clear();

	Flags.Clear();
}

void event::VoiceManager::Update()
{
	Player.Update();
	PlayerOneshot.Update();
}

void event::VoiceManager::Preload(float InFrame, const char* InPath)
{
	Player.Preload(InFrame, event::Extend::Wav(InPath));
}

void event::VoiceManager::PreloadAuto(float InFrame, const char* InLabel)
{
	if (not Flags.Test(event::VoiceManagerFlag_Auto))
	{
		return;
	}

	Preload(InFrame, mm::Str256::Concat(AutoPath, InLabel));
}

bool event::VoiceManager::Play(const char* InPath, float InDelayFrames)
{
	if (event::LipsyncManager::Get().SetTarget(InPath))
	{
		Flags.Set(event::VoiceManagerFlag_Lipsync);
	}
	else
	{
		Flags.Clear(event::VoiceManagerFlag_Lipsync);
	}

	if (event::SkipManager::Get().IsSkip())
	{
		return false;
	}

	return Player.Play(event::Extend::Wav(InPath), InDelayFrames);
}

bool event::VoiceManager::PlayAuto(const char* InLabel, float InDelayFrames)
{
	if (not Flags.Test(event::VoiceManagerFlag_Auto))
	{
		return false;
	}

	return Play(mm::Str256::Concat(AutoPath, InLabel), InDelayFrames);
}

bool event::VoiceManager::PlayOneshot(const char* InPath, float InVolume)
{
	mm::Str64 Path = mm::Str64::Concat("/stream/", InPath);

	if (fw::Language::GetVoiceLanguage() != fw::LanguageType_JP)
	{
		Path.Replace("jp", fw::Language::GetVoiceFolder());
	}

	return PlayerOneshot.Play(event::Extend::Wav(Path), InVolume);
}

void event::VoiceManager::Pause(bool bInEnable)
{
	if (bInEnable)
	{
		Flags.Set(event::VoiceManagerFlag_Pause);
	}
	else
	{
		Flags.Clear(event::VoiceManagerFlag_Pause);
	}

	Player.Pause(bInEnable);
	PlayerOneshot.Pause(bInEnable);
}

void event::VoiceManager::Stop()
{
	Player.Stop(10.0f);
}

void event::VoiceManager::SetMultipleMode(bool bInEnable)
{
	Player.SetMultipleMode(bInEnable);
}

void event::VoiceManager::SetAutoVoiceMode(bool bInEnable, const char* InType, const char* InName)
{
	AutoPath.Clear();
	Flags.Clear(event::VoiceManagerFlag_Auto);

	static constexpr const char* CategoryPrefixes[] =
	{
		"bf",
		"qst",
		"fev",
		"deb",
		"kizuna",
	};

	if (bInEnable)
	{
		bool bValidPrefix = false;

		for (uint32 i = 0; i < mm::CountOf(CategoryPrefixes); ++i)
		{
			if (mm::String::StartsWith(InName, CategoryPrefixes[i]))
			{
				bValidPrefix = true;

				break;
			}
		}

		if (bValidPrefix)
		{
			AutoPath = mm::Str256::Format("/stream/%s/%s/%s/", InType, fw::Language::GetVoiceFolder(), InName);
			Flags.Set(event::VoiceManagerFlag_Auto);
		}
	}
}
