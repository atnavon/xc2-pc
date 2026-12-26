#include "ScriptPluginText.h"

#include "Manager.h"
#include "ObjectCharacter.h"
#include "ObjectManager.h"
#include "TextManager.h"
#include "VoiceManager.h"

#include "vm/Script.h"

static void Preload(vm::Thread* InThread)
{
	int32 Frame = vm::ArgIntGet(InThread, 1);
	const char* AutoPath = vm::ArgStringGet(InThread, 2);
	const char* Path = vm::ArgStringOptGet(InThread, 3, "");

	if (event::Manager::Get().CheckLanguageMode())
	{
		if (not mm::String::IsEmpty(Path))
		{
			event::VoiceManager::Get().Preload(Frame, Path);
		}
		else if (not mm::String::IsEmpty(AutoPath))
		{
			event::VoiceManager::Get().PreloadAuto(Frame, AutoPath);
		}
	}
}

static void Play(vm::Thread* InThread)
{
	const char* Label = vm::ArgStringGet(InThread, 1);
	int32 CharacterIndex = vm::ArgIntOptGet(InThread, 2, NO_INDEX);
	float Duration = vm::ArgIntOptGet(InThread, 3, 30);
	float Delay = vm::ArgIntOptGet(InThread, 4, 0);
	float DelayBack = vm::ArgIntOptGet(InThread, 5, 0);
	int32 CaptionType = vm::ArgIntOptGet(InThread, 6, 0);

	event::ObjectCharacter* CharacterObject = nullptr;
	event::Chara* TalkerChara = nullptr;

	if (CharacterIndex == NO_INDEX)
	{
		CharacterObject = event::ObjectManager::Get().GetActiveCharacter();
	}
	else
	{
		CharacterObject = event::ObjectManager::Get().GetCharacter(CharacterIndex);
	}

	if (CharacterObject)
	{
		TalkerChara = CharacterObject->GetCharacter();
	}

	event::TextManager::Get().Play(Label, TalkerChara, Duration, Delay, DelayBack, CaptionType);
}

static vm::PluginFunction Functions[] =
{
	{ "seamVoice", Preload },
	{ "play", Play },
	{ nullptr, nullptr },
};

void event::RegisterPluginText()
{
	vm::PluginRegister("evt_text", Functions);
}
