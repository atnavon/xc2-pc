#pragma once

#include "mm.h"

MM_NAMESPACE(mm)

MM_FORWARD_TEMPLATE template <typename TItemType, uint32 TCapacity, uint32 TReservedCapacity>
class InlinePool
{
public:
	static_assert(TReservedCapacity <= TCapacity);
	static_assert((TReservedCapacity % 32) == 0);

	InlinePool()
	{
	}

	~InlinePool()
	{
		TItemType* Items = mm::PtrCast<TItemType>(Buffer);

		for (uint32 i = 0; i < TCapacity; ++i)
		{
			if (mm::Bit::Test(Bitmap, i))
			{
				mm::Destruct(Items + i);
			}
		}
	}

	template <typename... TArgs>
	TItemType* Allocate(TArgs&&... InArgs)
	{
		uint32 ObjectIndex;

		if (not mm::Bit::FindNextFree(Bitmap, TCapacity, ObjectIndex, mm::Math::DivRoundUp(TReservedCapacity, 32)))
		{
			return nullptr;
		}

		mm::Bit::Set(Bitmap, ObjectIndex);

		Size++;

		TItemType* Items = mm::PtrCast<TItemType>(Buffer);

		return mm::Construct(Items + ObjectIndex, mm::Forward<TArgs>(InArgs)...);
	}

	template <typename... TArgs>
	TItemType* AllocateIndex(uint32 InObjectIndex, TArgs&&... InArgs)
	{
		MM_ASSERT(not mm::Bit::Test(Bitmap, InObjectIndex));

		mm::Bit::Set(Bitmap, InObjectIndex);

		Size++;

		TItemType* Items = mm::PtrCast<TItemType>(Buffer);

		return mm::Construct(Items + InObjectIndex, mm::Forward<TArgs>(InArgs)...);
	}

	void Free(TItemType* InItem)
	{
		TItemType* Items = mm::PtrCast<TItemType>(Buffer);

		MM_ASSERT(InItem >= Items and InItem < Items + TCapacity);

		mm::Destruct(InItem);

		uint32 ObjectIndex = InItem - Items;

		MM_ASSERT(mm::Bit::Test(Bitmap, ObjectIndex));

		mm::Bit::Clear(Bitmap, ObjectIndex);

		--Size;
	}

	MM_FORCEINLINE uint32 GetIndex(TItemType* InItem) const
	{
		const TItemType* Items = mm::PtrCast<TItemType>(Buffer);

		return InItem - Items;
	}

	MM_FORCEINLINE TItemType* GetItem(uint32 InIndex)
	{
		if (not IsValidIndex(InIndex))
		{
			return nullptr;
		}

		TItemType* Items = mm::PtrCast<TItemType>(Buffer);

		return &Items[InIndex];
	}

	MM_FORCEINLINE const TItemType* GetItem(uint32 InIndex) const
	{
		if (not IsValidIndex(InIndex))
		{
			return nullptr;
		}

		const TItemType* Items = mm::PtrCast<TItemType>(Buffer);

		return &Items[InIndex];
	}

	MM_FORCEINLINE bool IsValidIndex(uint32 InIndex) const
	{
		MM_ASSERT(InIndex < TCapacity);

		return mm::Bit::Test(Bitmap, InIndex);
	}

	MM_FORCEINLINE uint32 GetSize() const
	{
		return Size;
	}

	MM_FORCEINLINE uint32 GetCapacity() const
	{
		return TCapacity;
	}

	MM_FORCEINLINE uint32 GetReservedCapacity() const
	{
		return TReservedCapacity;
	}

	MM_FORCEINLINE bool IsFull() const
	{
		return Size >= TCapacity;
	}

private:
	alignas(alignof(TItemType)) uint8 Buffer[TCapacity * sizeof(TItemType)];
	uint32 Bitmap[mm::Bit::GetWordCount<uint32>(TCapacity)] = {};
	uint32 Size = 0;
};

MM_NAMESPACE_END()
