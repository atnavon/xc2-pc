#pragma once

#include "mm.h"

#include "IMemAllocator.h"

MM_NAMESPACE(mm)

class NullAllocator : public mm::NoCopy, public IMemAllocator
{
public:
	virtual void IMemAllocator_Create(void* InBuffer, uint64 InSize) override;
	virtual void IMemAllocator_Destroy() override;
	virtual void* IMemAllocator_Allocate(uint64 InSize, uint64 InAlignment, const mm::CallInfo& InCallInfo, const mm::TypeInfo& InTypeInfo) override;
	virtual void IMemAllocator_Free(void* InAddress) override;
	virtual void IMemAllocator_MemInfo(mm::MemInfo& OutInfo) override;
	virtual bool IMemAllocator_Contains(void* InAddress) override;
#if MM_MEM_DEBUG
	virtual bool IMemAllocator_AllocInfo(void* InAddress, mm::MemAllocInfo& OutInfo) override;
	virtual void IMemAllocator_Tag(void* InAddress, uint32 InTag) override;
	virtual void IMemAllocator_Inspect(mm::MemInspectCallback InCallback, void* InUserData, uint32 InTag) override;
#endif

private:
	uint32 AllocCount = 0;
};

MM_NAMESPACE_END()
