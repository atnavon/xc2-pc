#pragma once

#include "fw.h"

MM_NAMESPACE(fw)
MM_NAMESPACE(bin)

struct ParamData
{
	uint32 Count;
	Param* Params;
};

struct Param
{
	const char* Name;
	void* Value;
};

MM_NAMESPACE_END()
MM_NAMESPACE_END()
