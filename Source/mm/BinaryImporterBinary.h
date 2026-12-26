#pragma once

#include "mm.h"

MM_NAMESPACE(mm)
MM_NAMESPACE(bin)

inline constexpr uint16 BC_MAGIC = 'CB';

enum BinaryResourceFlags : uint16
{
	BinaryResourceFlag_None = 0x0,
	BinaryResourceFlag_Resolved = 0x1,
};

struct BinaryResourceHeader
{
	uint16 Magic;
	BinaryResourceFlags Flags;
	uint32 Version;
	uint32 DataSize;
	uint32 ItemCount;
	uint64 DataOffset;
	uint64 ItemsOffset;
};

struct BinaryResource
{
	uint32 Version;
	uint32 Magic;
	void* Data;
};

MM_NAMESPACE_END()
MM_NAMESPACE_END()
