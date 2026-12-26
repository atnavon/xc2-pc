#pragma once

#include "mm.h"

MM_NAMESPACE(mm)

class IAllocator
{
public:
	virtual ~IAllocator() = default;
	virtual void* IAllocator_Allocate(uint64 InSize, uint32 InAlignment, const mm::CallInfo& InCallInfo, const mm::TypeInfo& InTypeInfo) = 0;
	virtual void IAllocator_Deallocate(void* InAddress) = 0;
};

MM_NAMESPACE_END()
