#pragma once

#include "mm.h"

MM_NAMESPACE(mm)

MM_FORWARD_TEMPLATE template <typename TItemType>
class FixedArray : public mm::NoCopy
{
	template <bool TConst>
	class Iterator
	{
	public:
		using ArrayType = T_Cond<TConst, const FixedArray, FixedArray>;
		using ItemType = T_Cond<TConst, const TItemType, TItemType>;

		explicit Iterator(ArrayType& InArray, uint32 InIndex)
			: Owner(InArray)
			, Index(InIndex)
#if MM_DEBUG
			, Version(InArray.Version)
#endif
		{
		}

		MM_FORCEINLINE bool operator !=(const Iterator& InOther) const
		{
#if MM_DEBUG
			MM_ASSERT(Version == Owner.Version);
			MM_ASSERT(Version == InOther.Version);
#endif

			return Index != InOther.Index;
		}

		MM_FORCEINLINE void operator ++()
		{
#if MM_DEBUG
			MM_ASSERT(Version == Owner.Version);
#endif

			Index++;
		}

		MM_FORCEINLINE ItemType& operator *()
		{
#if MM_DEBUG
			MM_ASSERT(Version == Owner.Version);
#endif

			return Owner[Index];
		}

		MM_FORCEINLINE explicit operator bool() const
		{
#if MM_DEBUG
			MM_ASSERT(Version == Owner.Version);
#endif

			return Index < Owner.GetSize();
		}

		MM_FORCEINLINE operator Iterator<true>() const requires (not TConst)
		{
			return Iterator<true>(Owner, Index);
		}

	private:
		ArrayType& Owner;
		uint32 Index;
#if MM_DEBUG
		uint32 Version;
#endif

		friend class FixedArray;
	};

public:
	FixedArray()
	{
	}

	~FixedArray()
	{
		Finalize();
	}

	MM_COLLECTION_ITER_BOILERPLATE(0, Size > 0 ? Size - 1 : Size, Size)
	MM_COLLECTION_FIND_BOILERPLATE()
	MM_COLLECTION_INDEXOF_BOILERPLATE()
	MM_COLLECTION_BINARYSEARCH_BOILERPLATE(&Items[0], &Items[Size])
	MM_COLLECTION_SORT_BOILERPLATE(&Items[0], &Items[Size])
	MM_COLLECTION_RAND_BOILERPLATE(Items, Size)

	void Initialize(mm::MemHandle InMemHandle, uint32 InSize)
	{
		Finalize();

		MemHandle = InMemHandle;
		Size = InSize;

		if (Size > 0)
		{
			Items = mm::MallocN<TItemType>(MM_TAG_ALLOC(MemHandle), InSize);

			mm::ConstructN(Items, Size);
		}

#if MM_DEBUG
		Version++;
#endif
	}

	void Finalize()
	{
		if (Size)
		{
			mm::DestructN(Items, Size);
		}

		mm::SafeFree(MemHandle, Items);

		Size = 0;
		MemHandle = nullptr;

#if MM_DEBUG
		Version++;
#endif
	}

	void Resize(uint32 InSize)
	{
		MM_ASSERT(MemHandle);

		if (InSize == Size)
		{
			return;
		}

		if (InSize > 0)
		{
			TItemType* NewItems = mm::MallocN<TItemType>(MM_TAG_ALLOC(MemHandle), InSize);

			MM_ASSERT(NewItems);

			for (uint32 i = 0; i < InSize; ++i)
			{
				if (i < Size)
				{
					mm::Construct(NewItems + i, mm::Transfer(Items[i]));
				}
				else
				{
					mm::Construct(NewItems + i);
				}
			}

			mm::DestructN(Items, Size);
			mm::Free(MemHandle, Items);

			Items = NewItems;
		}
		else
		{
			mm::DestructN(Items, Size);
			mm::SafeFree(MemHandle, Items);
		}

		Size = InSize;

#if MM_DEBUG
		Version++;
#endif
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
	TItemType* Items = nullptr;
	uint32 Size = 0;
	mm::MemHandle MemHandle;
#if MM_DEBUG
	uint32 Version = 0;
#endif
};

MM_NAMESPACE_END()
