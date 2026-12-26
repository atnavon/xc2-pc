#include "GfSlotAllocator.h"

GfSlotAllocator::GfSlotAllocator()
{
}

GfSlotAllocator::~GfSlotAllocator()
{
	Cleanup();
}

void* GfSlotAllocator::IAllocator_Allocate(uint64 InSize, uint32 InAlignment, const mm::CallInfo& InCallInfo, const mm::TypeInfo& InTypeInfo)
{
	if (not InSize)
	{
		return nullptr;
	}

	uint32 BlockCount = InSize / BlockSize;

	if (InSize % BlockSize)
	{
		BlockCount++;
	}

	for (auto Iter = FreeBlockIndices.Iter(); Iter; ++Iter)
	{
		uint32 FreeBlockIndex = *Iter;
		uint32 FreeBlockCount = BlockCounts[FreeBlockIndex];

		if (BlockCount <= FreeBlockCount)
		{
			void* Address = mm::Mem::Offset(Buffer, BlockSize * FreeBlockIndex);

			FreeBlockCount -= BlockCount;

			BlockCounts[FreeBlockIndex] = BlockCount;

			if (FreeBlockCount)
			{
				*Iter = FreeBlockIndex + BlockCount;

				BlockCounts[FreeBlockIndex + BlockCount] = FreeBlockCount;
			}
			else
			{
				Iter.RemoveCurrent();
			}

			AllocCount++;

			return Address;
		}
	}

	if (bDebug)
	{
		return mm::Allocate(GfMem_Debug, InSize, InAlignment, InCallInfo, InTypeInfo);
	}

	return nullptr;
}

void GfSlotAllocator::IAllocator_Deallocate(void* InAddress)
{
	if (not InAddress)
	{
		return;
	}

	if (InAddress >= Buffer and InAddress < mm::Mem::Offset(Buffer, BufferSize))
	{
		uint32 BlockIndex = mm::Mem::OffsetOf(Buffer, InAddress) / BlockSize;
		uint32 BlockCount = BlockCounts[BlockIndex];
		uint32 FirstBlockIndex = BlockIndex;

		for (auto Iter = FreeBlockIndices.Iter(); Iter; ++Iter)
		{
			uint32& FreeBlockIndex = *Iter;
			uint32 FreeBlockCount = BlockCounts[FreeBlockIndex];

			if (FirstBlockIndex == FreeBlockIndex + FreeBlockCount)
			{
				BlockCounts[FreeBlockIndex] += BlockCount;
				BlockCounts[BlockIndex] = 0;

				++Iter;

				if (Iter)
				{
					uint32 NextFreeBlockIndex = *Iter;

					if (NextFreeBlockIndex == FreeBlockIndex + BlockCounts[FreeBlockIndex])
					{
						BlockCounts[FreeBlockIndex] += BlockCounts[NextFreeBlockIndex];
						BlockCounts[NextFreeBlockIndex] = 0;

						Iter.RemoveCurrent();
					}
				}

				--AllocCount;

				return;
			}

			if (FirstBlockIndex < FreeBlockIndex + FreeBlockCount)
			{
				break;
			}
		}

		uint32 LastBlockIndex = BlockIndex + BlockCount;

		for (auto Iter = FreeBlockIndices.Iter(); Iter; ++Iter)
		{
			uint32 FreeBlockIndex = *Iter;

			if (LastBlockIndex == FreeBlockIndex)
			{
				BlockCounts[BlockIndex] = BlockCounts[LastBlockIndex] + BlockCount;
				BlockCounts[LastBlockIndex] = 0;

				*Iter = BlockIndex;

				--AllocCount;

				return;
			}

			if (LastBlockIndex < FreeBlockIndex)
			{
				break;
			}
		}

		for (auto Iter = FreeBlockIndices.Iter(); Iter; ++Iter)
		{
			uint32 FreeBlockIndex = *Iter;

			if (BlockIndex < FreeBlockIndex)
			{
				FreeBlockIndices.Insert(Iter, BlockIndex);

				BlockCounts[BlockIndex] = BlockCount;

				--AllocCount;

				return;
			}
		}

		FreeBlockIndices.Add(BlockIndex);

		BlockCounts[BlockIndex] = BlockCount;

		--AllocCount;

		return;
	}

	if (bDebug)
	{
		mm::Deallocate(GfMem_Debug, InAddress);
	}
}

void GfSlotAllocator::Setup(const char* InName, mm::MemHandle InMemHandle, uint32 InSize, uint32 InAlignment, bool bInDebug)
{
	Name = InName;
	MemHandle = InMemHandle;
	bDebug = bInDebug;
	Buffer = mm::Malloc(MM_TAG_ALLOC(MemHandle), InSize);
	BlockSize = 0x2000;
	AllocCount = 0;
	FreeBlockIndices.Add(0);

	Resize(InSize);
}

void GfSlotAllocator::Cleanup()
{
	MM_ASSERT(not AllocCount);

	mm::SafeFree(GfMem_Program, BlockCounts);

	AllocCount = 0;
	BlockMax = 0;
	BufferSize = 0;

	mm::SafeFree(MemHandle, Buffer);
}

void GfSlotAllocator::Resize(uint32 InSize)
{
	mm::SafeFree(GfMem_Program, BlockCounts);

	BufferSize = InSize;
	BlockMax = InSize / BlockSize;

	mm::Mem::Set(Buffer, 0xFD, InSize);

	BlockCounts = mm::CallocN<uint32>(MM_TAG_ALLOC(GfMem_Program), BlockMax);
	BlockCounts[0] = BlockMax;
}

uint32 GfSlotAllocator::GetBlockSize() const
{
	return BlockSize;
}

uint32 GfSlotAllocator::GetAllocCount() const
{
	return AllocCount;
}

void* GfSlotAllocator::GetBuffer() const
{
	return Buffer;
}
