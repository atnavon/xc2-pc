#pragma once

#include "mm.h"

MM_NAMESPACE(mm)

struct MemInfo
{
	uint64 TotalSize;
	uint64 UsedSize;
	uint64 MaxContiguous;
	uint32 AllocCount;
};

struct MemAllocInfo
{
	void* Address;
	uint64 Size;
#if MM_MEM_DEBUG
	uint32 Tag;
	mm::CallInfo CallInfo;
	mm::TypeInfo TypeInfo;
#endif
};

MM_NAMESPACE_END()
