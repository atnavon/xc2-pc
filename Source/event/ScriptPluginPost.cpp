#include "ScriptPluginPost.h"

#include "DepthOfFieldManager.h"
#include "FadeManager.h"
#include "ShakeManager.h"

#include "vm/Script.h"

static void PlayDOF(vm::Thread* InThread)
{
	event::DepthOfFieldAxisType AxisType = (event::DepthOfFieldAxisType)vm::ArgIntGet(InThread, 1);
	uint32 PresetId = vm::ArgIntGet(InThread, 2);
	bool bCustom = vm::ArgBoolGet(InThread, 3);
	float AxisDistance = vm::ArgIntGet(InThread, 4) / 100.0f;
	float Range = vm::ArgIntGet(InThread, 5) / 100.0f;
	float PixelRatio = vm::ArgIntGet(InThread, 6) / 100.0f;
	float Aperture = vm::ArgIntGet(InThread, 7) / 100.0f;
	float Strength = vm::ArgIntGet(InThread, 8) / 100.0f;
	float Blend = vm::ArgIntGet(InThread, 9) / 100.0f;
	uint32 ScaleLevel = vm::ArgIntGet(InThread, 10);
	bool bHighQuality = vm::ArgBoolGet(InThread, 11);

	if (bCustom)
	{
		event::DepthOfFieldManager::Get().Play(AxisType, AxisDistance, Range, PixelRatio, Aperture, Strength, Blend, ScaleLevel, bHighQuality);
	}
	else
	{
		event::DepthOfFieldManager::Get().Play(AxisType, PresetId);
	}
}

static void PlayDOFSimple(vm::Thread* InThread)
{
	uint32 FocusIndex = vm::ArgIntGet(InThread, 1);
	uint32 PresetId = vm::ArgIntGet(InThread, 2);

	event::DepthOfFieldManager::Get().PlaySimple(FocusIndex, PresetId);
}

static void StopDOF(vm::Thread* InThread)
{
	event::DepthOfFieldManager::Get().Stop();
}

static void PlayShake(vm::Thread* InThread)
{
	const char* Name = vm::ArgStringGet(InThread, 1);
	float Duration = vm::ArgIntGet(InThread, 2);
	float BlendInDuration = vm::ArgIntGet(InThread, 3);
	float BlendOutDuration = vm::ArgIntGet(InThread, 4);

	if (mm::String::Equals(Name, "OFF"))
	{
		event::ShakeManager::Get().SetIdleShake(false);
	}
	else if (mm::String::Equals(Name, "ON"))
	{
		event::ShakeManager::Get().SetIdleShake(true);
	}
	else
	{
		event::ShakeManager::Get().Play(Name, Duration, BlendInDuration, BlendOutDuration);
	}
}

static void PlayFade(vm::Thread* InThread)
{
	int32 Duration = vm::ArgIntGet(InThread, 1);
	bool bFadeOut = vm::ArgBoolGet(InThread, 2);
	int32 Priority = vm::ArgIntOptGet(InThread, 3, -1);
	int32 Red = vm::ArgIntOptGet(InThread, 4, -1);
	int32 Green = vm::ArgIntOptGet(InThread, 5, -1);
	int32 Blue = vm::ArgIntOptGet(InThread, 6, -1);
	int32 Alpha = vm::ArgIntOptGet(InThread, 7, 100);

	if (Priority > 1 and bFadeOut)
	{
		Priority = 1;
	}

	if (Priority < 0)
	{
		Priority = 0;
	}

	mm::Col4 Color(Red / 100.0f, Green / 100.0f, Blue / 100.0f, Alpha / 100.0f);

	event::FadeManager::Get().Play(bFadeOut, Duration, Priority, Red >= 0 ? &Color : nullptr);
}

static vm::PluginFunction Functions[] =
{
	{ "playDof", PlayDOF },
	{ "playDofSimple", PlayDOFSimple },
	{ "stopDof", StopDOF },
	{ "playShake", PlayShake },
	{ "playFade", PlayFade },
	{ nullptr, nullptr },
};

void event::RegisterPluginPost()
{
	vm::PluginRegister("evt_post", Functions);
}
