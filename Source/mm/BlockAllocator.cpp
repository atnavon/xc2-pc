#include "BlockAllocator.h"

#include "MemCommon.h"

#ifdef __SANITIZE_ADDRESS__
#include <sanitizer/asan_interface.h>
#endif

void mm::BlockAllocator::IMemAllocator_Create(void* InBuffer, uint64 InSize)
{
	Buffer = InBuffer;
	TotalSize = InSize;
	TotalBlockCount = InSize / BLOCK_SIZE;
	FreeChunks.Clear();
	UsedChunks.Clear();

	mm::BlockAllocatorChunk& RootChunk = FreeChunks.Add();

	RootChunk.FirstBlockIndex = 0;
	RootChunk.BlockCount = TotalBlockCount;

#ifdef __SANITIZE_ADDRESS__
	__asan_poison_memory_region(InBuffer, InSize);
#endif
}

void mm::BlockAllocator::IMemAllocator_Destroy()
{
	MM_ASSERT(UsedBlockCount == 0);
	MM_ASSERT(UsedChunks.IsEmpty());
	MM_ASSERT(FreeChunks.GetSize() == 1);
	MM_ASSERT(FreeChunks.GetHead().FirstBlockIndex == 0);
	MM_ASSERT(FreeChunks.GetHead().BlockCount == TotalBlockCount);

#ifdef __SANITIZE_ADDRESS__
	__asan_unpoison_memory_region(Buffer, TotalSize);
#endif

	TotalSize = 0;
	TotalBlockCount = 0;
	Buffer = nullptr;
	FreeChunks.Clear();
	UsedChunks.Clear();
}

MM_FORCEINLINE static void* BlockToAddr(void* InBase, uint32 InBlockIndex, uint32 InBlockSize)
{
	return mm::Mem::Stride(InBase, InBlockSize, InBlockIndex);
}

MM_FORCEINLINE static uint32 AddrToBlock(void* InBase, void* InAddress, uint32 InBlockSize)
{
	return mm::Mem::OffsetOf(InBase, InAddress) / InBlockSize;
}

void* mm::BlockAllocator::IMemAllocator_Allocate(uint64 InSize, uint64 InAlignment, const mm::CallInfo& InCallInfo, const mm::TypeInfo& InTypeInfo)
{
	uint32 BlockCount = mm::Math::DivRoundUp(InSize, BLOCK_SIZE);
	uint32 BlockCountWithAlignment = mm::Math::DivRoundUp(InSize + InAlignment, BLOCK_SIZE);

	mm::BlockAllocatorChunk* FreeChunk = nullptr;
	uint32 FreeChunkMisalign = 0;

	for (auto Iter = FreeChunks.Iter(); Iter; ++Iter)
	{
		mm::BlockAllocatorChunk& Chunk = *Iter;
		uint32 Misalign = mm::BitCast<uint64>(BlockToAddr(Buffer, Chunk.FirstBlockIndex, BLOCK_SIZE)) % InAlignment;
		uint32 RequiredBlockCount = Misalign ? BlockCountWithAlignment : BlockCount;

		if (Chunk.BlockCount < RequiredBlockCount)
		{
			continue;
		}

		if (not FreeChunk or Chunk.BlockCount < FreeChunk->BlockCount)
		{
			FreeChunk = &Chunk;
			FreeChunkMisalign = Misalign;
		}
	}

	if (not FreeChunk)
	{
		return nullptr;
	}

	mm::BlockAllocatorChunk& Chunk = UsedChunks.Add();

#if MM_MEM_DEBUG
	Chunk.Tag = 0;
	Chunk.CallInfo = InCallInfo;
	Chunk.TypeInfo = InTypeInfo;

	if (InCallInfo.Label)
	{
		uint32 Length = mm::String::Length(InCallInfo.Label);

		Chunk.CallInfo.Label = (char*)::malloc(Length + 1);

		mm::String::Copy((char*)Chunk.CallInfo.Label, Length + 1, InCallInfo.Label, Length);
	}
#endif

	if (not FreeChunkMisalign)
	{
		Chunk.FirstBlockIndex = FreeChunk->FirstBlockIndex;
		Chunk.BlockCount = BlockCount;

		FreeChunk->BlockCount -= BlockCount;
		FreeChunk->FirstBlockIndex += BlockCount;
	}
	else
	{
		uint32 HeadBlockCount = (InAlignment - FreeChunkMisalign) / BLOCK_SIZE;
		uint32 TailBlockCount = FreeChunk->BlockCount - HeadBlockCount - BlockCount;

		Chunk.FirstBlockIndex = FreeChunk->FirstBlockIndex + HeadBlockCount;
		Chunk.BlockCount = BlockCount;

		FreeChunk->BlockCount = HeadBlockCount;

		if (TailBlockCount > 0)
		{
			AddFree(Chunk.FirstBlockIndex + Chunk.BlockCount, TailBlockCount);
		}
	}

	if (not FreeChunk->BlockCount)
	{
		FreeChunks.RemoveRef(*FreeChunk);
	}

	UsedBlockCount += BlockCount;

	void* Address = BlockToAddr(Buffer, Chunk.FirstBlockIndex, BLOCK_SIZE);

#ifdef __SANITIZE_ADDRESS__
	__asan_unpoison_memory_region(Address, InSize);
#endif

	return Address;
}

void mm::BlockAllocator::IMemAllocator_Free(void* InAddress)
{
	if (not InAddress)
	{
		return;
	}

	mm::BlockAllocatorChunk* Chunk = nullptr;
	uint32 FirstBlockIndex = AddrToBlock(Buffer, InAddress, BLOCK_SIZE);
	uint32 BlockCount = 0;

	for (auto Iter = UsedChunks.Iter(); Iter; ++Iter)
	{
		mm::BlockAllocatorChunk& IterChunk = *Iter;

		if (IterChunk.FirstBlockIndex == FirstBlockIndex)
		{
			Chunk = &IterChunk;
			BlockCount = IterChunk.BlockCount;

			break;
		}
	}

	if (not Chunk)
	{
		MM_UNREACHABLE();
	}

#if MM_MEM_DEBUG
	if (Chunk->CallInfo.Label)
	{
		::free((char*)Chunk->CallInfo.Label);
	}

#if MM_MEM_DEBUG_CALLSTACK
	if (Chunk->CallInfo.CallStack)
	{
		mm::CallStackFree(Chunk->CallInfo.CallStack);
	}
#endif

#ifndef __SANITIZE_ADDRESS__
	mm::Mem::Set(BlockToAddr(Buffer, FirstBlockIndex, BLOCK_SIZE), 0xCC, BlockCount * BLOCK_SIZE);
#endif
#endif

#ifdef __SANITIZE_ADDRESS__
	__asan_poison_memory_region(InAddress, BlockCount * BLOCK_SIZE);
#endif

	UsedChunks.RemoveRef(*Chunk);

	UsedBlockCount -= BlockCount;

	Merge(FirstBlockIndex, BlockCount);
}

void mm::BlockAllocator::IMemAllocator_MemInfo(mm::MemInfo& OutInfo)
{
	OutInfo.TotalSize = TotalBlockCount * BLOCK_SIZE;
	OutInfo.UsedSize = UsedBlockCount * BLOCK_SIZE;
	OutInfo.AllocCount = UsedChunks.GetSize();
	OutInfo.MaxContiguous = 0;

	for (const mm::BlockAllocatorChunk& FreeChunk : FreeChunks)
	{
		OutInfo.MaxContiguous = mm::Math::Max(OutInfo.MaxContiguous, FreeChunk.BlockCount * BLOCK_SIZE);
	}
}

bool mm::BlockAllocator::IMemAllocator_Contains(void* InAddress)
{
	return InAddress >= Buffer and InAddress < mm::Mem::Offset(Buffer, TotalBlockCount * BLOCK_SIZE);
}

#if MM_MEM_DEBUG
mm::BlockAllocatorChunk* GetChunk(void* InAddress, void* InBase, uint32 InBlockCount, uint32 InBlockSize, mm::InlineList<mm::BlockAllocatorChunk, 1024>& InChunks)
{
	uint32 FirstBlockIndex = AddrToBlock(InBase, InAddress, InBlockSize);

	if (FirstBlockIndex >= InBlockCount)
	{
		return nullptr;
	}

	for (mm::BlockAllocatorChunk& Chunk : InChunks)
	{
		if (Chunk.FirstBlockIndex == FirstBlockIndex)
		{
			return &Chunk;
		}
	}

	return nullptr;
}

bool mm::BlockAllocator::IMemAllocator_AllocInfo(void* InAddress, mm::MemAllocInfo& OutInfo)
{
	mm::BlockAllocatorChunk* Chunk = GetChunk(InAddress, Buffer, TotalBlockCount, BLOCK_SIZE, UsedChunks);

	if (not Chunk)
	{
		return false;
	}

	OutInfo.Address = BlockToAddr(Buffer, Chunk->FirstBlockIndex, BLOCK_SIZE);
	OutInfo.Size = Chunk->BlockCount * BLOCK_SIZE;
	OutInfo.Tag = Chunk->Tag;
	OutInfo.CallInfo = Chunk->CallInfo;
	OutInfo.TypeInfo = Chunk->TypeInfo;

	return true;
}

void mm::BlockAllocator::IMemAllocator_Tag(void* InAddress, uint32 InTag)
{
	mm::BlockAllocatorChunk* Chunk = GetChunk(InAddress, Buffer, TotalBlockCount, BLOCK_SIZE, UsedChunks);

	if (not Chunk)
	{
		return;
	}

	Chunk->Tag = InTag;
}

void mm::BlockAllocator::IMemAllocator_Inspect(mm::MemInspectCallback InCallback, void* InUserData, uint32 InTag)
{
	for (const mm::BlockAllocatorChunk& UsedChunk : UsedChunks)
	{
		if (not InTag or UsedChunk.Tag == InTag)
		{
			mm::MemAllocInfo AllocInfo;

			AllocInfo.Address = BlockToAddr(Buffer, UsedChunk.FirstBlockIndex, BLOCK_SIZE);
			AllocInfo.Size = UsedChunk.BlockCount * BLOCK_SIZE;
			AllocInfo.Tag = UsedChunk.Tag;
			AllocInfo.CallInfo = UsedChunk.CallInfo;
			AllocInfo.TypeInfo = UsedChunk.TypeInfo;

			InCallback(AllocInfo, InUserData);
		}
	}
}
#endif

void mm::BlockAllocator::Merge(uint32 InFirstBlockIndex, uint32 InBlockCount)
{
	mm::BlockAllocatorChunk* FrontChunk = nullptr;
	mm::BlockAllocatorChunk* BackChunk = nullptr;

	for (auto Iter = FreeChunks.Iter(); Iter; ++Iter)
	{
		mm::BlockAllocatorChunk& IterChunk = *Iter;

		if (IterChunk.FirstBlockIndex + IterChunk.BlockCount == InFirstBlockIndex)
		{
			FrontChunk = &IterChunk;
		}
		else if (IterChunk.FirstBlockIndex == InFirstBlockIndex + InBlockCount)
		{
			BackChunk = &IterChunk;
		}
		else if (IterChunk.FirstBlockIndex > InFirstBlockIndex + InBlockCount)
		{
			break;
		}
	}

	if (FrontChunk and BackChunk)
	{
		FrontChunk->BlockCount += InBlockCount + BackChunk->BlockCount;

		FreeChunks.RemoveRef(*BackChunk);
	}
	else if (FrontChunk)
	{
		FrontChunk->BlockCount += InBlockCount;
	}
	else if (BackChunk)
	{
		BackChunk->FirstBlockIndex -= InBlockCount;
		BackChunk->BlockCount += InBlockCount;
	}
	else
	{
		AddFree(InFirstBlockIndex, InBlockCount);
	}
}

void mm::BlockAllocator::AddFree(uint32 InFirstBlockIndex, uint32 InBlockCount)
{
	mm::BlockAllocatorChunk& FreeChunk = FreeChunks.InsertWhere([InFirstBlockIndex](const mm::BlockAllocatorChunk& IterChunk)
	{
		return InFirstBlockIndex < IterChunk.FirstBlockIndex;
	});

	FreeChunk.FirstBlockIndex = InFirstBlockIndex;
	FreeChunk.BlockCount = InBlockCount;
}
