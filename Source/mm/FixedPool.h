#pragma once

#include "mm.h"

#include "PackedBufferBuilder.h"

MM_NAMESPACE(mm)

MM_FORWARD_TEMPLATE template <typename TItemType>
class FixedPool
{
public:
	FixedPool()
	{
	}

	~FixedPool()
	{
		Finalize();
	}

	void Initialize(mm::MemHandle InMemHandle, uint32 InCapacity, uint32 InReservedCapacity = 0)
	{
		MM_ASSERT(InCapacity > 0);
		MM_ASSERT(InReservedCapacity < InCapacity);
		MM_ASSERT((InReservedCapacity % 32) == 0);

		Finalize();

		MemHandle = InMemHandle;
		Capacity = InCapacity;
		ReservedCapacity = InReservedCapacity;

		uint32 WordCount = mm::Bit::GetWordCount<uint32>(InCapacity);
		mm::PackedBufferBuilder Builder;

		Builder.Reserve<TItemType>(InCapacity);
		Builder.Reserve<uint32>(WordCount);

		Buffer = Builder.Allocate(MM_TAG_ALLOC(InMemHandle));

		Items = Builder.AddManyUninitialized<TItemType>(InCapacity);
		Bitmap = Builder.AddManyUninitialized<uint32>(WordCount);

		mm::Mem::ZeroN(Bitmap, WordCount);
	}

	void Finalize()
	{
		for (uint32 i = 0; i < Capacity; ++i)
		{
			if (mm::Bit::Test(Bitmap, i))
			{
				mm::Destruct(Items + i);
			}
		}

		mm::SafeFree(MemHandle, Buffer);

		Items = nullptr;
		Bitmap = nullptr;
		Capacity = 0;
		ReservedCapacity = 0;
		Size = 0;
		MemHandle = nullptr;
	}

	template <typename... TArgs>
	TItemType* Allocate(TArgs&&... InArgs)
	{
		uint32 ObjectIndex;

		if (not mm::Bit::FindNextFree(Bitmap, Capacity, ObjectIndex, mm::Math::DivRoundUp(ReservedCapacity, 32)))
		{
			return nullptr;
		}

		mm::Bit::Set(Bitmap, ObjectIndex);

		Size++;

		return mm::Construct(Items + ObjectIndex, mm::Forward<TArgs>(InArgs)...);
	}

	template <typename... TArgs>
	TItemType* AllocateIndex(uint32 InObjectIndex, TArgs&&... InArgs)
	{
		MM_ASSERT(not mm::Bit::Test(Bitmap, InObjectIndex));

		mm::Bit::Set(Bitmap, InObjectIndex);

		Size++;

		return mm::Construct(Items + InObjectIndex, mm::Forward<TArgs>(InArgs)...);
	}

	void Free(TItemType* InItem)
	{
		MM_ASSERT(InItem >= Items and InItem < Items + Capacity);

		mm::Destruct(InItem);

		uint32 ObjectIndex = InItem - Items;

		MM_ASSERT(mm::Bit::Test(Bitmap, ObjectIndex));

		mm::Bit::Clear(Bitmap, ObjectIndex);

		--Size;
	}

	MM_FORCEINLINE uint32 GetIndex(TItemType* InItem) const
	{
		return InItem - Items;
	}

	MM_FORCEINLINE TItemType* GetItem(uint32 InIndex)
	{
		if (not IsValidIndex(InIndex))
		{
			return nullptr;
		}

		return &Items[InIndex];
	}

	MM_FORCEINLINE const TItemType* GetItem(uint32 InIndex) const
	{
		if (not IsValidIndex(InIndex))
		{
			return nullptr;
		}

		return &Items[InIndex];
	}

	MM_FORCEINLINE bool IsValidIndex(uint32 InIndex) const
	{
		MM_ASSERT(InIndex < Capacity);

		return mm::Bit::Test(Bitmap, InIndex);
	}

	MM_FORCEINLINE uint32 GetSize() const
	{
		return Size;
	}

	MM_FORCEINLINE uint32 GetCapacity() const
	{
		return Capacity;
	}

	MM_FORCEINLINE uint32 GetReservedCapacity() const
	{
		return ReservedCapacity;
	}

	MM_FORCEINLINE bool IsFull() const
	{
		return Size >= Capacity;
	}

private:
	void* Buffer = nullptr;
	TItemType* Items = nullptr;
	uint32* Bitmap = nullptr;
	uint32 Capacity = 0;
	uint32 ReservedCapacity = 0;
	uint32 Size = 0;
	mm::MemHandle MemHandle;
};

MM_NAMESPACE_END()
