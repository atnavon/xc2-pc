#include "ScriptPluginVoice.h"

#include "VoiceManager.h"

#include "vm/Script.h"

static void Play(vm::Thread* InThread)
{
	const char* Path = vm::ArgStringGet(InThread, 1);

	event::VoiceManager::Get().PlayOneshot(Path, 1.0f);
}

static vm::PluginFunction Functions[] =
{
	{ "play", Play },
	{ nullptr, nullptr },
};

void event::RegisterPluginVoice()
{
	vm::PluginRegister("evt_voice", Functions);
}
