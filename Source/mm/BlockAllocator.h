#pragma once

#include "mm.h"

#include "IMemAllocator.h"
#include "InlineList.h"

MM_NAMESPACE(mm)

struct BlockAllocatorChunk
{
	uint32 FirstBlockIndex = 0;
	uint32 BlockCount = 0;
#if MM_MEM_DEBUG
	uint32 Tag = 0;
	mm::CallInfo CallInfo;
	mm::TypeInfo TypeInfo;
#endif
};

class BlockAllocator : public mm::NoCopy, public IMemAllocator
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
	void Merge(uint32 InFirstBlockIndex, uint32 InBlockCount);
	void AddFree(uint32 InFirstBlockIndex, uint32 InBlockCount);

private:
	static constexpr uint32 BLOCK_SIZE = 16;

	void* Buffer = nullptr;
	uint64 TotalSize = 0;
	uint32 TotalBlockCount = 0;
	uint32 UsedBlockCount = 0;
	mm::InlineList<mm::BlockAllocatorChunk, 1024> FreeChunks;
	mm::InlineList<mm::BlockAllocatorChunk, 1024> UsedChunks;
};

MM_NAMESPACE_END()
