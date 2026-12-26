#include "ScriptPluginEnv.h"

#include "EnvManager.h"

#include "vm/Script.h"

static void SetClock(vm::Thread* InThread)
{
	const char* Clock = vm::ArgStringGet(InThread, 1);

	event::EnvManager::Get().SetClock(Clock);
}

static void SetClockStop(vm::Thread* InThread)
{
	bool bStop = vm::ArgBoolGet(InThread, 1);

	event::EnvManager::Get().SetClockStop(bStop);
}

static void SetWeather(vm::Thread* InThread)
{
	GfWeatherPreset Preset = (GfWeatherPreset)vm::ArgIntGet(InThread, 1);
	float FadeDuration = vm::ArgIntOptGet(InThread, 2, 0);

	event::EnvManager::Get().SetWeatherPreset(Preset, FadeDuration);
}

static void SetWeatherType(vm::Thread* InThread)
{
	GfWeatherType Type = (GfWeatherType)vm::ArgIntGet(InThread, 1);

	event::EnvManager::Get().SetWeatherType(Type);
}

static void SetColorFilter(vm::Thread* InThread)
{
	bool bFadeIn = vm::ArgBoolGet(InThread, 1);
	int32 NearId = vm::ArgIntOptGet(InThread, 2, 0);
	int32 FarId = vm::ArgIntOptGet(InThread, 3, 0);
	int32 Duration = vm::ArgIntOptGet(InThread, 4, 0);

	event::EnvManager::Get().SetColorFilter(bFadeIn ? event::EnvColorFilterType_FadeIn : event::EnvColorFilterType_FadeOut, NearId, FarId, Duration);
}

static void SetMotionBlur(vm::Thread* InThread)
{
	bool bEnable = vm::ArgBoolGet(InThread, 1);

	event::EnvManager::Get().SetMotionBlurDisable(not bEnable);
}

static void SetTonemap(vm::Thread* InThread)
{
	bool bEnable = vm::ArgBoolGet(InThread, 1);
	float Strength = vm::ArgFixedOptGet(InThread, 2, 0.23f);

	event::EnvManager::Get().SetTonemap(bEnable, Strength);
}

static void ResetScene(vm::Thread* InThread)
{
	event::EnvManager::Get().ResetScene();
}

static vm::PluginFunction Functions[] =
{
	{ "setClock", SetClock },
	{ "setClockStop", SetClockStop },
	{ "setWeather", SetWeather },
	{ "setWeatherType", SetWeatherType },
	{ "setColorFilter", SetColorFilter },
	{ "setMotBlur", SetMotionBlur },
	{ "setToneMap", SetTonemap },
	{ "resetScene", ResetScene },
	{ nullptr, nullptr },
};

void event::RegisterPluginEnv()
{
	vm::PluginRegister("evt_env", Functions);
}
