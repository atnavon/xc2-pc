#include "ScriptPluginBgm.h"

#include "BgmManager.h"

#include "vm/Script.h"

static void Play(vm::Thread* InThread)
{
	const char* Path = vm::ArgStringGet(InThread, 1);
	float Duration = vm::ArgIntGet(InThread, 2);
	float Volume = vm::ArgIntOptGet(InThread, 3, 100) / 100.0f;
	float FadeIn = vm::ArgIntOptGet(InThread, 4, 0);
	float FadeOut = vm::ArgIntOptGet(InThread, 5, 0);
	float Delay = vm::ArgIntOptGet(InThread, 6, 0);
	float DelayStop = vm::ArgIntOptGet(InThread, 7, 0);
	float StartTime = vm::ArgIntOptGet(InThread, 8, 0);
	bool bTakeOver = vm::ArgBoolOptGet(InThread, 9, false);
	float Overtime = vm::ArgIntOptGet(InThread, 10, 0);

	event::BgmManager::Get().Play(Path, Duration, Volume, FadeIn, FadeOut, Delay, DelayStop, StartTime, bTakeOver, Overtime);
}

static void ChangeVolume(vm::Thread* InThread)
{
	float Volume = vm::ArgIntGet(InThread, 1) / 100.0f;
	float Duration = vm::ArgIntGet(InThread, 2);

	event::BgmManager::Get().ChangeVolume(Volume, Duration);
}

static vm::PluginFunction Functions[] =
{
	{ "play", Play },
	{ "changeVolume", ChangeVolume },
	{ nullptr, nullptr },
};

void event::RegisterPluginBgm()
{
	vm::PluginRegister("evt_bgm", Functions);
}
