#include "ScriptPluginLight.h"

#include "Light.h"
#include "ObjectLight.h"
#include "ObjectManager.h"
#include "PosAxis.h"
#include "RotAxis.h"

#include "vm/Script.h"

static void PlayMotion(vm::Thread* InThread)
{
	const char* Path = vm::ArgStringGet(InThread, 1);
	float Duration = vm::ArgIntGet(InThread, 2);

	if (event::ObjectLight* LightObject = event::ObjectManager::Get().GetActiveLight())
	{
		LightObject->GetLight()->Play(Path, Duration);
	}
}

static void SetPosition(vm::Thread* InThread)
{
	event::PosAxisType AxisType = (event::PosAxisType)vm::ArgIntGet(InThread, 1);
	float X = vm::ArgIntGet(InThread, 2) / 1000.0f;
	float Y = vm::ArgIntGet(InThread, 3) / 1000.0f;
	float Z = vm::ArgIntGet(InThread, 4) / 1000.0f;

	if (event::ObjectLight* LightObject = event::ObjectManager::Get().GetActiveLight())
	{
		event::PosAxis PosAxis(AxisType, X, Y, Z);

		LightObject->SetPosition(PosAxis);
	}
}

static void SetRotation(vm::Thread* InThread)
{
	event::RotAxisType AxisType = (event::RotAxisType)vm::ArgIntGet(InThread, 1);
	float X = vm::ArgIntGet(InThread, 2) / 1000.0f;
	float Y = vm::ArgIntGet(InThread, 3) / 1000.0f;
	float Z = vm::ArgIntGet(InThread, 4) / 1000.0f;

	if (event::ObjectLight* LightObject = event::ObjectManager::Get().GetActiveLight())
	{
		event::RotAxis RotAxis(AxisType, mm::Math::DegToRad(X), mm::Math::DegToRad(Y), mm::Math::DegToRad(Z));

		LightObject->SetRotation(RotAxis);
	}
}

static vm::PluginFunction Functions[] =
{
	{ "playMotion", PlayMotion },
	{ "setPos", SetPosition },
	{ "setRot", SetRotation },
	{ nullptr, nullptr },
};

void event::RegisterPluginLight()
{
	vm::PluginRegister("evt_lgt", Functions);
}
