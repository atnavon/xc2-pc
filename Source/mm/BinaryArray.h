#pragma once

#include "mm.h"

MM_NAMESPACE(mm)

MM_FORWARD_TEMPLATE template <typename TItemType>
class BinaryArray
{
	template <bool TConst>
	class Iterator
	{
	public:
		using ArrayType = T_Cond<TConst, const BinaryArray, BinaryArray>;
		using ItemType = T_Cond<TConst, const TItemType, TItemType>;

		explicit Iterator(ArrayType& InArray, uint32 InIndex)
			: Owner(InArray)
			, Index(InIndex)
		{
		}

		MM_FORCEINLINE bool operator !=(const Iterator& InOther) const
		{
			return Index != InOther.Index;
		}

		MM_FORCEINLINE void operator ++()
		{
			Index++;
		}

		MM_FORCEINLINE ItemType& operator *()
		{
			return Owner[Index];
		}

		MM_FORCEINLINE explicit operator bool() const
		{
			return Index < Owner.GetSize();
		}

		MM_FORCEINLINE operator Iterator<true>() const requires (not TConst)
		{
			return Iterator<true>(Owner, Index);
		}

	private:
		ArrayType& Owner;
		uint32 Index;

		friend class BinaryArray;
	};

public:
	MM_FORCEINLINE BinaryArray()
	{
	}

	MM_FORCEINLINE explicit BinaryArray(TItemType* InItems, uint32 InCount)
	{
		Items = InItems;
		Size = InCount;
	}

	MM_COLLECTION_ITER_BOILERPLATE(0, Size > 0 ? Size - 1 : Size, Size)
	MM_COLLECTION_FIND_BOILERPLATE()
	MM_COLLECTION_INDEXOF_BOILERPLATE()
	MM_COLLECTION_BINARYSEARCH_BOILERPLATE(&Items[0], &Items[Size])

	MM_FORCEINLINE void Set(TItemType* InItems, uint32 InSize)
	{
		Size = InSize;
		Items = InItems;
	}

	MM_FORCEINLINE void Create(const mm::AllocHandle& InAllocHandle, uint32 InSize)
	{
		Size = InSize;
		Items = mm::NewN<TItemType>(InAllocHandle, InSize);
	}

	MM_FORCEINLINE void Destroy(mm::MemHandle InMemHandle)
	{
		mm::SafeDeleteN(InMemHandle, Items, Size);

		Size = 0;
	}

	MM_FORCEINLINE void Clear()
	{
		Items = nullptr;
		Size = 0;
	}

	MM_FORCEINLINE TItemType* GetData()
	{
		return Items;
	}

	MM_FORCEINLINE const TItemType* GetData() const
	{
		return Items;
	}

	MM_FORCEINLINE uint32 GetSize() const
	{
		return Size;
	}

	MM_FORCEINLINE bool IsEmpty() const
	{
		return not Size;
	}

	MM_FORCEINLINE TItemType& operator [](uint32 InIndex)
	{
		MM_ASSERT(InIndex < Size);

		return Items[InIndex];
	}

	MM_FORCEINLINE const TItemType& operator [](uint32 InIndex) const
	{
		MM_ASSERT(InIndex < Size);

		return Items[InIndex];
	}

private:
	TItemType* Items;
	uint32 Size;
};

MM_NAMESPACE_END()
