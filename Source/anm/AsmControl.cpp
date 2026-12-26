#include "AsmControl.h"

#include "AsmData.h"
#include "AsmVariable.h"
#include "ResAsmStateArray.h"

anm::AsmControl::AsmControl(const anm::AsmData* InAsmData, mm::MemHandle InMemHandle)
	: mm::BinaryRefObj(InMemHandle)
{
	AsmData = InAsmData;

	Blender.Setup(InAsmData, InMemHandle);

	const mm::BinaryArray<anm::ResAsmVariable>& ResVariables = InAsmData->GetResStateArray()->GetVariables();

	Variables.Initialize(InMemHandle, ResVariables.GetSize());
	Variables.Resize(ResVariables.GetSize());

	for (uint32 i = 0; i < Variables.GetSize(); ++i)
	{
		Variables[i].Setup(&ResVariables[i]);
	}

	for (uint32 i = 0; i < LAYER_COUNT; ++i)
	{
		Layers[i].Setup(InAsmData, i, &Blender, &Variables, InMemHandle);
	}
}

anm::AsmControl::~AsmControl()
{
	for (uint32 i = 0; i < LAYER_COUNT; ++i)
	{
		Layers[i].Cleanup();
	}

	Blender.Cleanup();
}

void anm::AsmControl::Update(float InDeltaTime)
{
	for (uint32 i = 0; i < LAYER_COUNT; ++i)
	{
		Layers[i].UpdateFirst(InDeltaTime);
	}

	Blender.GetDeltaExtractMotion(InDeltaTime, LocomotionTransform);

	for (uint32 i = 0; i < LAYER_COUNT; ++i)
	{
		Layers[i].UpdateLast(InDeltaTime);
	}
}

void anm::AsmControl::SetListener(anm::IAsmListener* InListener)
{
	for (uint32 i = 0; i < LAYER_COUNT; ++i)
	{
		Layers[i].SetListener(InListener);
	}
}

bool anm::AsmControl::SetVariableFloat(const char* InVariable, float InValue)
{
	anm::AsmVariable* Variable = Variables.TryBinarySearch([InVariable](const anm::AsmVariable& IterVariable)
	{
		return mm::String::Compare(IterVariable.GetResVariable()->Name, InVariable);
	});

	if (not Variable)
	{
		return false;
	}

	return Variable->SetValueFloat(InValue);
}

bool anm::AsmControl::SetVariableInt(const char* InVariable, int32 InValue)
{
	anm::AsmVariable* Variable = Variables.TryBinarySearch([InVariable](const anm::AsmVariable& IterVariable)
	{
		return mm::String::Compare(IterVariable.GetResVariable()->Name, InVariable);
	});

	if (not Variable)
	{
		return false;
	}

	return Variable->SetValueInt(InValue);
}

bool anm::AsmControl::GetVariableFloat(const char* InVariable, float& OutValue)
{
	anm::AsmVariable* Variable = Variables.TryBinarySearch([InVariable](const anm::AsmVariable& IterVariable)
	{
		return mm::String::Compare(IterVariable.GetResVariable()->Name, InVariable);
	});

	if (not Variable)
	{
		return false;
	}

	return Variable->GetValueFloat(OutValue);
}

bool anm::AsmControl::GetVariableInt(const char* InVariable, int32& OutValue)
{
	anm::AsmVariable* Variable = Variables.TryBinarySearch([InVariable](const anm::AsmVariable& IterVariable)
	{
		return mm::String::Compare(IterVariable.GetResVariable()->Name, InVariable);
	});

	if (not Variable)
	{
		return false;
	}

	return Variable->GetValueInt(OutValue);
}

const anm::AsmData* anm::AsmControl::GetAsmData() const
{
	return AsmData;
}

anm::AsmBlender* anm::AsmControl::GetBlender()
{
	return &Blender;
}

anm::StateMachine& anm::AsmControl::GetLayer(uint32 InIndex)
{
	return Layers[InIndex];
}

const anm::Transform& anm::AsmControl::GetLocomotionTransform() const
{
	return LocomotionTransform;
}
