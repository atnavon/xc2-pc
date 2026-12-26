#pragma once

#include "mm.h"

MM_NAMESPACE(mm)

MM_FORWARD_TEMPLATE template <typename TItemType>
class FixedVector : public mm::NoCopy
{
	template <bool TConst>
	class Iterator
	{
	public:
		using VectorType = T_Cond<TConst, const FixedVector, FixedVector>;
		using ItemType = T_Cond<TConst, const TItemType, TItemType>;

		explicit Iterator(VectorType& InVector, uint32 InIndex)
			: Owner(InVector)
			, Index(InIndex)
#if MM_DEBUG
			, Version(InVector.Version)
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

		MM_FORCEINLINE void RemoveCurrent() requires (not TConst)
		{
#if MM_DEBUG
			MM_ASSERT(Version == Owner.Version);
#endif

			Owner.RemoveAt(Index);
			--Index;
#if MM_DEBUG
			Version = Owner.Version;
#endif
		}

	private:
		VectorType& Owner;
		uint32 Index;
#if MM_DEBUG
		uint32 Version;
#endif

		friend class FixedVector;
	};

public:
	FixedVector()
	{
	}

	~FixedVector()
	{
		Finalize();
	}

	MM_COLLECTION_ITER_BOILERPLATE(0, Size > 0 ? Size - 1 : Size, Size)
	MM_COLLECTION_FIND_BOILERPLATE()
	MM_COLLECTION_INDEXOF_BOILERPLATE()
	MM_COLLECTION_INSERT_BOILERPLATE()
	MM_COLLECTION_REMOVE_BOILERPLATE()
	MM_COLLECTION_BINARYSEARCH_BOILERPLATE(&Items[0], &Items[Size])
	MM_COLLECTION_SORT_BOILERPLATE(&Items[0], &Items[Size])

	void Initialize(mm::MemHandle InMemHandle, uint32 InCapacity)
	{
		MM_ASSERT(InCapacity > 0);

		Finalize();

		MemHandle = InMemHandle;
		Size = 0;
		Capacity = InCapacity;
		Items = mm::MallocN<TItemType>(MM_TAG_ALLOC(InMemHandle), InCapacity);

#if MM_DEBUG
		Version++;
#endif
	}

	void Finalize()
	{
		Clear();

		mm::SafeFree(MemHandle, Items);

		Capacity = 0;
		MemHandle = nullptr;

#if MM_DEBUG
		Version++;
#endif
	}

	template <typename... TArgs>
	TItemType& Add(TArgs&&... args)
	{
		MM_ASSERT(Size < Capacity);

		TItemType* Item = mm::Construct(Items + Size, mm::Forward<TArgs>(args)...);

		Size++;

#if MM_DEBUG
		Version++;
#endif

		return *Item;
	}

	template <typename... TArgs>
	TItemType& Insert(const ConstIteratorType& Iter, TArgs&&... args)
	{
#if MM_DEBUG
		MM_ASSERT(Iter.Version == Version);
#endif

		return InsertAt(Iter.Index, mm::Forward<TArgs>(args)...);
	}

	template <typename... TArgs>
	TItemType& InsertAt(uint32 InIndex, TArgs&&... args)
	{
		MM_ASSERT(InIndex <= Size);
		MM_ASSERT(Size < Capacity);

		if (InIndex != Size)
		{
			mm::Construct(Items + Size, mm::Transfer(Items[Size - 1]));

			for (uint32 i = Size - 1; i > InIndex; --i)
			{
				Items[i] = mm::Transfer(Items[i - 1]);
			}

			mm::Destruct(Items + InIndex);
		}

		TItemType* Item = mm::Construct(Items + InIndex, mm::Forward<TArgs>(args)...);

		Size++;

#if MM_DEBUG
		Version++;
#endif

		return *Item;
	}

	void Remove(const ConstIteratorType& Iter)
	{
#if MM_DEBUG
		MM_ASSERT(Iter.Version == Version);
#endif
		MM_ASSERT(Iter);

		RemoveAt(Iter.Index);
	}

	void RemoveAt(uint32 InIndex)
	{
		MM_ASSERT(InIndex < Size);

		for (uint32 i = InIndex + 1; i < Size; ++i)
		{
			Items[i - 1] = mm::Transfer(Items[i]);
		}

		mm::Destruct(Items + Size - 1);

		--Size;

#if MM_DEBUG
		Version++;
#endif
	}

	TItemType Pop()
	{
		MM_ASSERT(Size > 0);

		TItemType Item = mm::Transfer(Items[Size - 1]);

		mm::Destruct(Items + Size - 1);

		--Size;

#if MM_DEBUG
		Version++;
#endif

		return Item;
	}

	MM_FORCEINLINE void Resize(uint32 InSize)
	{
		if (InSize == Size)
		{
			return;
		}

		if (InSize > Size)
		{
			for (uint32 i = Size; i < InSize; ++i)
			{
				mm::Construct(Items + i);
			}
		}
		else if (InSize < Size)
		{
			for (uint32 i = InSize; i < Size; ++i)
			{
				mm::Destruct(Items + i);
			}
		}

		Size = InSize;

#if MM_DEBUG
		Version++;
#endif
	}

	MM_FORCEINLINE void Clear()
	{
		mm::DestructN(Items, Size);

		Size = 0;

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

	MM_FORCEINLINE uint32 GetCapacity() const
	{
		return Capacity;
	}

	MM_FORCEINLINE bool IsEmpty() const
	{
		return Size == 0;
	}

	MM_FORCEINLINE bool IsFull() const
	{
		return Size >= Capacity;
	}

	TItemType& operator [](uint32 InIndex)
	{
		MM_ASSERT(InIndex < Size);

		return Items[InIndex];
	}

	const TItemType& operator [](uint32 InIndex) const
	{
		MM_ASSERT(InIndex < Size);

		return Items[InIndex];
	}

private:
	TItemType* Items = nullptr;
	uint32 Size = 0;
	uint32 Capacity = 0;
	mm::MemHandle MemHandle;
#if MM_DEBUG
	uint32 Version = 0;
#endif
};

MM_NAMESPACE_END()
