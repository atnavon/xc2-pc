#pragma once

#include "fw.h"

#include "mm/InlineString.h"
#include "mm/Map.h"

MM_NAMESPACE(fw)

class SoundVariableTable : public mm::NoCopy
{
public:
	SoundVariableTable();
	~SoundVariableTable();
	void SetValue(const char* InName, int32 InValue);
	bool GetValue(const char* InName, int32& OutValue) const;

private:
	mm::Map<mm::Str64, int32> Variables;
};

MM_NAMESPACE_END()
