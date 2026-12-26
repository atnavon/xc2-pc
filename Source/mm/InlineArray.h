#pragma once

#include "mm.h"

MM_NAMESPACE(mm)

MM_FORWARD_TEMPLATE template <typename TItemType, uint32 TSize>
class InlineArray
{
	template <bool TConst>
	class Iterator
	{
	public:
		using ArrayType = T_Cond<TConst, const InlineArray, InlineArray>;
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

		friend class InlineArray;
	};

public:
	InlineArray()
	{
	}

	InlineArray(const InlineArray& InOther)
	{
		for (uint32 i = 0; i < TSize; ++i)
		{
			Items[i] = InOther.Items[i];
		}
	}

	InlineArray(const InlineArray&& InOther)
	{
		for (uint32 i = 0; i < TSize; ++i)
		{
			Items[i] = mm::Transfer(InOther.Items[i]);
		}
	}

	~InlineArray()
	{
	}

	MM_COLLECTION_ITER_BOILERPLATE(0, TSize > 0 ? TSize - 1 : TSize, TSize)
	MM_COLLECTION_FIND_BOILERPLATE()
	MM_COLLECTION_INDEXOF_BOILERPLATE()
	MM_COLLECTION_BINARYSEARCH_BOILERPLATE(&Items[0], &Items[TSize])
	MM_COLLECTION_RAND_BOILERPLATE(GetData(), TSize)

	void Clear()
	{
		mm::DestructN(Items, TSize);
		mm::ConstructN(Items, TSize);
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
		return TSize;
	}

	InlineArray& operator =(const InlineArray& InOther)
	{
		if (this == &InOther)
		{
			return *this;
		}

		for (uint32 i = 0; i < TSize; ++i)
		{
			Items[i] = InOther[i];
		}

		return *this;
	}

	InlineArray& operator =(const InlineArray&& InOther)
	{
		if (this == &InOther)
		{
			return *this;
		}

		for (uint32 i = 0; i < TSize; ++i)
		{
			Items[i] = mm::Transfer(InOther[i]);
		}

		return *this;
	}

	TItemType& operator [](uint32 InIndex)
	{
		MM_ASSERT(InIndex < TSize);

		return Items[InIndex];
	}

	const TItemType& operator [](uint32 InIndex) const
	{
		MM_ASSERT(InIndex < TSize);

		return Items[InIndex];
	}

private:
	TItemType Items[TSize] = {};
};

MM_NAMESPACE_END()
