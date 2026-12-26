#include "NullAllocator.h"

#include "MemCommon.h"

void mm::NullAllocator::IMemAllocator_Create(void* InBuffer, uint64 InSize)
{
}

void mm::NullAllocator::IMemAllocator_Destroy()
{
}

void* mm::NullAllocator::IMemAllocator_Allocate(uint64 InSize, uint64 InAlignment, const mm::CallInfo& InCallInfo, const mm::TypeInfo& InTypeInfo)
{
	AllocCount++;

#if MM_MEM_DEBUG_CALLSTACK
	if (InCallInfo.CallStack)
	{
		mm::CallStackFree(InCallInfo.CallStack);
	}
#endif

	return nullptr;
}

void mm::NullAllocator::IMemAllocator_Free(void* InAddress)
{
	--AllocCount;
}

void mm::NullAllocator::IMemAllocator_MemInfo(mm::MemInfo& OutInfo)
{
	OutInfo.TotalSize = 0;
	OutInfo.UsedSize = 0;
	OutInfo.MaxContiguous = 0;
	OutInfo.AllocCount = AllocCount;
}

bool mm::NullAllocator::IMemAllocator_Contains(void* InAddress)
{
	return false;
}

#if MM_MEM_DEBUG
bool mm::NullAllocator::IMemAllocator_AllocInfo(void* InAddress, mm::MemAllocInfo& OutInfo)
{
	return false;
}

void mm::NullAllocator::IMemAllocator_Tag(void* InAddress, uint32 InTag)
{
}

void mm::NullAllocator::IMemAllocator_Inspect(mm::MemInspectCallback InCallback, void* InUserData, uint32 InTag)
{
}
#endif
