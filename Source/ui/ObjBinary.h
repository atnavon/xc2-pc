#pragma once

#include "ui.h"

MM_NAMESPACE(ui)
MM_NAMESPACE(bin)

inline constexpr uint32 UIO_MAGIC = ' BIU';

struct ObjData
{
	uint32 Magic;
	uint32 Version;
	uint32 ObjectCount;
	uint32 ObjectsOffset;
	uint32 StringCount;
	uint32 StringsOffset;
};

struct Obj
{
	uint32 ParamCount;
};

enum ObjParamFlags : uint16
{
	ObjParamFlag_None = 0x0,
	ObjParamFlag_String = 0x1,
	ObjParamFlag_Scalar = 0x2,
};

struct ObjParam
{
	uint16 Index;
	ObjParamFlags Flags;
	union
	{
		int32 Integer;
		float Scalar;
	} Value;
};

MM_NAMESPACE_END()
MM_NAMESPACE_END()
