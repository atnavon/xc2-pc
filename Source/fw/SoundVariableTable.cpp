#include "SoundVariableTable.h"

fw::SoundVariableTable::SoundVariableTable()
{
	Variables.Initialize(fw::Mem_Proc);
}

fw::SoundVariableTable::~SoundVariableTable()
{
}

void fw::SoundVariableTable::SetValue(const char* InName, int32 InValue)
{
	Variables[InName] = InValue;
}

bool fw::SoundVariableTable::GetValue(const char* InName, int32& OutValue) const
{
	if (const int32* ValuePtr = Variables.Find(InName))
	{
		OutValue = *ValuePtr;

		return true;
	}

	return false;
}
