#pragma once

#include "anm.h"

MM_NAMESPACE(anm)

class AsmVariable
{
public:
	AsmVariable();
	void Setup(const anm::ResAsmVariable* InResVariable);
	bool SetValueInt(int32 InValue);
	bool SetValueFloat(float InValue);
	bool GetValueInt(int32& OutValue) const;
	bool GetValueFloat(float& OutValue) const;
	const anm::ResAsmVariable* GetResVariable() const;

private:
	const anm::ResAsmVariable* ResVariable = nullptr;
	union
	{
		int32 Int;
		float Float;
	} Value;
};

MM_NAMESPACE_END()
