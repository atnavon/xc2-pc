#include "ScriptPluginSe.h"

#include "SeManager.h"

#include "vm/Script.h"

static void Play(vm::Thread* InThread)
{
	int32 Index = vm::ArgIntGet(InThread, 1);
	const char* SoundName = vm::ArgStringGet(InThread, 2);
	float Duration = vm::ArgIntOptGet(InThread, 3, 0);
	float FadeIn = vm::ArgIntOptGet(InThread, 4, 0);
	float FadeOut = vm::ArgIntOptGet(InThread, 5, 0);
	float Volume = vm::ArgIntOptGet(InThread, 6, 100) / 100.0f;

	event::SeManager::Get().Play(Index, SoundName, Duration, FadeIn, FadeOut, Volume);
}

static void ChangeVolume(vm::Thread* InThread)
{
	int32 Index = vm::ArgIntGet(InThread, 1);
	float Volume = vm::ArgIntGet(InThread, 2) / 100.0f;
	float Duration = vm::ArgIntGet(InThread, 3);

	event::SeManager::Get().ChangeVolume(Index, Volume, Duration);
}

static void Pan(vm::Thread* InThread)
{
	int32 Index = vm::ArgIntGet(InThread, 1);
	float Pan = vm::ArgIntGet(InThread, 2);
	float Duration = vm::ArgIntOptGet(InThread, 3, 0);
	event::Curve Curve = (event::Curve)vm::ArgIntOptGet(InThread, 4, event::Curve_Linear);

	event::SeManager::Get().ChangePan(Index, Pan, Duration, Curve);
}

static vm::PluginFunction Functions[] =
{
	{ "play", Play },
	{ "changeVolume", ChangeVolume },
	{ "pan", Pan },
	{ nullptr, nullptr },
};

void event::RegisterPluginSe()
{
	vm::PluginRegister("evt_se", Functions);
}
