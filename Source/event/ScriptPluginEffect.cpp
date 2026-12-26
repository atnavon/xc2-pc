#include "ScriptPluginEffect.h"

#include "AttachUtil.h"
#include "Chara.h"
#include "Effect.h"
#include "ObjectCharacter.h"
#include "ObjectEffect.h"
#include "ObjectManager.h"

#include "vm/Script.h"

static void Play(vm::Thread* InThread)
{
	const char* Name = vm::ArgStringGet(InThread, 1);
	float Duration = vm::ArgIntGet(InThread, 2);
	int32 Skip = vm::ArgIntOptGet(InThread, 3, 0);
	float Speed = vm::ArgIntOptGet(InThread, 4, 100) / 100.0f;
	int32 CastCharacterIndex = vm::ArgIntOptGet(InThread, 5, NO_INDEX);
	int32 MountCharacterIndex = vm::ArgIntOptGet(InThread, 6, NO_INDEX);
	event::AttachType AttachType = (event::AttachType)vm::ArgIntOptGet(InThread, 7, 0);
	const char* MountName = vm::ArgStringOptGet(InThread, 8, "");
	float MountOffsetX = vm::ArgIntOptGet(InThread, 9, 0) / 1000.0f;
	float MountOffsetY = vm::ArgIntOptGet(InThread, 10, 0) / 1000.0f;
	float MountOffsetZ = vm::ArgIntOptGet(InThread, 11, 0) / 1000.0f;
	int32 Priority = vm::ArgIntOptGet(InThread, 12, 0);
	int32 ViewIndex = vm::ArgIntOptGet(InThread, 13, 0);

	if (event::ObjectEffect* EffectObject = event::ObjectManager::Get().GetActiveEffect())
	{
		EffectObject->Play(Name, Duration, Speed, Skip, Priority, ViewIndex);

		if (CastCharacterIndex != NO_INDEX)
		{
			if (event::Chara* CastCharacter = event::ObjectManager::Get().GetCharacter(CastCharacterIndex)->GetCharacter())
			{
				EffectObject->SetCaster(CastCharacter->GetAttachActor());
			}
		}
		else if (MountCharacterIndex != NO_INDEX)
		{
			if (event::Chara* MountCharacter = event::ObjectManager::Get().GetCharacter(MountCharacterIndex)->GetCharacter())
			{
				mm::Vec3 MountOffset(MountOffsetX, MountOffsetY, MountOffsetZ);

				EffectObject->SetMount(MountCharacter->GetAttachActor(), MountName, MountOffset, AttachType);
			}
		}
	}
}

static void Kill(vm::Thread* InThread)
{
	if (event::ObjectEffect* EffectObject = event::ObjectManager::Get().GetActiveEffect())
	{
		EffectObject->GetEffect()->Kill();
	}
}

static void PlayAnim(vm::Thread* InThread)
{
	const char* Path = vm::ArgStringGet(InThread, 1);
	float Duration = vm::ArgIntGet(InThread, 2);

	if (event::ObjectEffect* EffectObject = event::ObjectManager::Get().GetActiveEffect())
	{
		EffectObject->GetEffect()->PlayAnim(Path, Duration);
	}
}

static void MoveTo(vm::Thread* InThread)
{
	event::PosAxisType AxisType = (event::PosAxisType)vm::ArgIntGet(InThread, 1);
	float X = vm::ArgIntGet(InThread, 2) / 1000.0f;
	float Y = vm::ArgIntGet(InThread, 3) / 1000.0f;
	float Z = vm::ArgIntGet(InThread, 4) / 1000.0f;
	float Duration = vm::ArgIntOptGet(InThread, 5, 0);
	event::Curve Curve = (event::Curve)vm::ArgIntOptGet(InThread, 6, event::Curve_Linear);

	if (event::ObjectEffect* EffectObject = event::ObjectManager::Get().GetActiveEffect())
	{
		event::PosAxis PosAxis(AxisType, X, Y, Z);

		EffectObject->LinearPosition(PosAxis, Duration, Curve);
	}
}

static void TurnTo(vm::Thread* InThread)
{
	event::RotAxisType AxisType = (event::RotAxisType)vm::ArgIntGet(InThread, 1);
	float X = vm::ArgIntGet(InThread, 2) / 1000.0f;
	float Y = vm::ArgIntGet(InThread, 3) / 1000.0f;
	float Z = vm::ArgIntGet(InThread, 4) / 1000.0f;
	float Duration = vm::ArgIntOptGet(InThread, 5, 0);
	event::Curve Curve = (event::Curve)vm::ArgIntOptGet(InThread, 6, event::Curve_Linear);

	if (event::ObjectEffect* EffectObject = event::ObjectManager::Get().GetActiveEffect())
	{
		event::RotAxis RotAxis(AxisType, mm::Math::DegToRad(X), mm::Math::DegToRad(Y), mm::Math::DegToRad(Z));

		EffectObject->LinearRotation(RotAxis, Duration, Curve);
	}
}

static void Scale(vm::Thread* InThread)
{
	float Scale = vm::ArgIntGet(InThread, 1) / 100.0f;

	if (event::ObjectEffect* EffectObject = event::ObjectManager::Get().GetActiveEffect())
	{
		EffectObject->SetScale(mm::Vec3(Scale));
	}
}

static void ColorTo(vm::Thread* InThread)
{
	float Red = vm::ArgIntGet(InThread, 1) / 100.0f;
	float Green = vm::ArgIntGet(InThread, 2) / 100.0f;
	float Blue = vm::ArgIntGet(InThread, 3) / 100.0f;
	float Alpha = vm::ArgIntGet(InThread, 4) / 100.0f;
	float Duration = vm::ArgIntOptGet(InThread, 5, 0);
	event::Curve Curve = (event::Curve)vm::ArgIntOptGet(InThread, 6, event::Curve_Linear);

	if (event::ObjectEffect* EffectObject = event::ObjectManager::Get().GetActiveEffect())
	{
		mm::Col4 Color(Red, Green, Blue, Alpha);

		EffectObject->LinearColor(Color, Duration, Curve);
	}
}

static vm::PluginFunction Functions[] =
{
	{ "play", Play },
	{ "kill", Kill },
	{ "playAnm", PlayAnim },
	{ "moveTo", MoveTo },
	{ "turnTo", TurnTo },
	{ "scale", Scale },
	{ "colorTo", ColorTo },
	{ nullptr, nullptr },
};

void event::RegisterPluginEffect()
{
	vm::PluginRegister("evt_eff", Functions);
}
