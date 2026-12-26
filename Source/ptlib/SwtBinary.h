#pragma once

#include "ptlib.h"

MM_NAMESPACE(ptlib)
MM_NAMESPACE(bin)

struct SwtData
{
	uint32 StateCount;
};

struct SwtStateInfo
{
	const char Name[128];
};

struct SwtStateData
{
	uint32 LocusCount;
	uint32 IndexInGroup;
	uint32 GroupSize;
};

struct SwtLocusData
{
	const char Name[32];
	uint32 FrameCount;
};

struct SwtKeyFrame
{
	uint16 Time;
	int16 Position[3];
};

MM_NAMESPACE_END()
MM_NAMESPACE_END()
