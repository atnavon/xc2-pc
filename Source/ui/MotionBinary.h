#pragma once

#include "ui.h"

MM_NAMESPACE(ui)
MM_NAMESPACE(bin)

inline constexpr uint32 UIM_MAGIC = ' MIU';

struct MotionData
{
	uint32 Magic;
	uint32 Version;
	uint32 MotionCount;
	uint32 MotionsOffset;
	uint32 StringCount;
	uint32 StringsOffset;
};

struct Motion
{
	uint32 NameIndex;
	uint32 FrameCount;
};

struct MotionFrame
{
	uint32 ParamCount;
};

enum MotionParamType : uint16
{
	MotionParamType_None,
	MotionParamType_Delta,
	MotionParamType_PosX,
	MotionParamType_PosY,
	MotionParamType_ScaleX,
	MotionParamType_ScaleY,
	MotionParamType_Rotation,
	MotionParamType_Alpha,
};

enum MotionParamFlags : uint16
{
	MotionParamFlag_None = 0x0,
	MotionParamFlag_String = 0x1,
	MotionParamFlag_Scalar = 0x2,
};

struct MotionParam
{
	MotionParamType Type;
	MotionParamFlags Flags;
	union
	{
		int32 Integer;
		float Scalar;
	} Value;
};

MM_NAMESPACE_END()
MM_NAMESPACE_END()
