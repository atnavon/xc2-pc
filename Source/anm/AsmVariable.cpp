#include "AsmVariable.h"

#include "ResAsmStateArray.h"

anm::AsmVariable::AsmVariable()
{
}

void anm::AsmVariable::Setup(const anm::ResAsmVariable* InResVariable)
{
	ResVariable = InResVariable;

	if (ResVariable->Type == anm::AsmVariableType_Int)
	{
		Value.Int = 1;
	}
	else
	{
		Value.Float = 0.0f;
	}
}

bool anm::AsmVariable::SetValueInt(int32 InValue)
{
	if (ResVariable->Type != anm::AsmVariableType_Int)
	{
		return false;
	}

	Value.Int = InValue;

	return true;
}

bool anm::AsmVariable::SetValueFloat(float InValue)
{
	if (ResVariable->Type != anm::AsmVariableType_Float)
	{
		return false;
	}

	Value.Float = InValue;

	return true;
}

bool anm::AsmVariable::GetValueInt(int32& OutValue) const
{
	if (ResVariable->Type != anm::AsmVariableType_Int)
	{
		return false;
	}

	OutValue = Value.Int;

	return true;
}

bool anm::AsmVariable::GetValueFloat(float& OutValue) const
{
	if (ResVariable->Type != anm::AsmVariableType_Float)
	{
		return false;
	}

	OutValue = Value.Float;

	return true;
}

const anm::ResAsmVariable* anm::AsmVariable::GetResVariable() const
{
	return ResVariable;
}
