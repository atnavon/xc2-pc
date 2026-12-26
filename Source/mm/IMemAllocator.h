#pragma once

#include "mm.h"

MM_NAMESPACE(mm)

#if MM_MEM_DEBUG
using MemInspectCallback = void(*)(const mm::MemAllocInfo&, void*);
#endif

class IMemAllocator
{
public:
	virtual ~IMemAllocator() = default;
	virtual void IMemAllocator_Create(void* InBuffer, uint64 InSize) = 0;
	virtual void IMemAllocator_Destroy() = 0;
	virtual void* IMemAllocator_Allocate(uint64 InSize, uint64 InAlignment, const mm::CallInfo& InCallInfo, const mm::TypeInfo& InTypeInfo) = 0;
	virtual void IMemAllocator_Free(void* InAddress) = 0;
	virtual void IMemAllocator_MemInfo(mm::MemInfo& OutInfo) = 0;
	virtual bool IMemAllocator_Contains(void* InAddress) = 0;
#if MM_MEM_DEBUG
	virtual bool IMemAllocator_AllocInfo(void* InAddress, mm::MemAllocInfo& OutInfo) = 0;
	virtual void IMemAllocator_Tag(void* InAddress, uint32 InTag) = 0;
	virtual void IMemAllocator_Inspect(mm::MemInspectCallback InCallback, void* InUserData, uint32 InTag) = 0;
#endif
};

MM_NAMESPACE_END()
