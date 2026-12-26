#pragma once

#include "mm.h"

MM_NAMESPACE(mm)

MM_FORWARD_TEMPLATE template <typename TItemType, uint32 TCapacity>
class InlineVector
{
	template <bool TConst>
	class Iterator
	{
	public:
		using VectorType = T_Cond<TConst, const InlineVector, InlineVector>;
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

		friend class InlineVector;
	};

public:
	InlineVector()
	{
	}

	InlineVector(const InlineVector& InOther)
	{
		Size = InOther.Size;

		for (uint32 i = 0; i < Size; ++i)
		{
			mm::Construct(GetData() + i, InOther[i]);
		}
	}

	InlineVector(InlineVector&& InOther)
	{
		Size = InOther.Size;

		for (uint32 i = 0; i < Size; ++i)
		{
			mm::Construct(GetData() + i, mm::Transfer(InOther[i]));
		}
	}

	~InlineVector()
	{
		Clear();
	}

	MM_COLLECTION_ITER_BOILERPLATE(0, Size > 0 ? Size - 1 : Size, Size)
	MM_COLLECTION_FIND_BOILERPLATE()
	MM_COLLECTION_INDEXOF_BOILERPLATE()
	MM_COLLECTION_INSERT_BOILERPLATE()
	MM_COLLECTION_REMOVE_BOILERPLATE()
	MM_COLLECTION_BINARYSEARCH_BOILERPLATE(GetData(), GetData() + Size)
	MM_COLLECTION_SORT_BOILERPLATE(GetData(), GetData() + Size)
	MM_COLLECTION_RAND_BOILERPLATE(GetData(), Size)

	template <typename... TArgs>
	TItemType& Add(TArgs&&... args)
	{
		MM_ASSERT(Size < TCapacity);

		TItemType* Item = mm::Construct(GetData() + Size, mm::Forward<TArgs>(args)...);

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
		MM_ASSERT(Size < TCapacity);
		MM_ASSERT(InIndex <= Size);

		if (InIndex != Size)
		{
			mm::Construct(GetData() + Size, mm::Transfer(GetData()[Size - 1]));

			for (uint32 i = Size - 1; i > InIndex; --i)
			{
				GetData()[i] = mm::Transfer(GetData()[i - 1]);
			}

			mm::Destruct(GetData() + InIndex);
		}

		TItemType* Item = mm::Construct(GetData() + InIndex, mm::Forward<TArgs>(args)...);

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
			GetData()[i - 1] = mm::Transfer(GetData()[i]);
		}

		mm::Destruct(GetData() + Size - 1);

		--Size;

#if MM_DEBUG
		Version++;
#endif
	}

	TItemType Pop()
	{
		MM_ASSERT(Size > 0);

		TItemType Item = mm::Transfer(GetData()[Size - 1]);

		mm::Destruct(GetData() + Size - 1);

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
				mm::Construct(GetData() + i);
			}
		}
		else if (InSize < Size)
		{
			for (uint32 i = InSize; i < Size; ++i)
			{
				mm::Destruct(GetData() + i);
			}
		}

		Size = InSize;

#if MM_DEBUG
		Version++;
#endif
	}

	MM_FORCEINLINE void Clear()
	{
		mm::DestructN(GetData(), Size);

		Size = 0;

#if MM_DEBUG
		Version++;
#endif
	}

	MM_FORCEINLINE TItemType* GetData()
	{
		return mm::PtrCast<TItemType>(Buffer);
	}

	MM_FORCEINLINE const TItemType* GetData() const
	{
		return mm::PtrCast<TItemType>(Buffer);
	}

	MM_FORCEINLINE uint32 GetSize() const
	{
		return Size;
	}

	MM_FORCEINLINE uint32 GetCapacity() const
	{
		return TCapacity;
	}

	MM_FORCEINLINE bool IsEmpty() const
	{
		return Size == 0;
	}

	MM_FORCEINLINE bool IsFull() const
	{
		return Size >= TCapacity;
	}

	InlineVector& operator =(const InlineVector& InOther)
	{
		if (this == &InOther)
		{
			return *this;
		}

		for (uint32 i = InOther.Size; i < Size; ++i)
		{
			mm::Destruct(GetData() + i);
		}

		for (uint32 i = Size; i < InOther.Size; ++i)
		{
			mm::Construct(GetData() + i, InOther[i]);
		}

		for (uint32 i = 0; i < mm::Math::Min(Size, InOther.Size); ++i)
		{
			GetData()[i] = InOther[i];
		}

		Size = InOther.Size;

#if MM_DEBUG
		Version++;
#endif

		return *this;
	}

	InlineVector& operator =(InlineVector&& InOther)
	{
		if (this == &InOther)
		{
			return *this;
		}

		for (uint32 i = InOther.Size; i < Size; ++i)
		{
			mm::Destruct(GetData() + i);
		}

		for (uint32 i = Size; i < InOther.Size; ++i)
		{
			mm::Construct(GetData() + i, mm::Transfer(InOther[i]));
		}

		for (uint32 i = 0; i < mm::Math::Min(Size, InOther.Size); ++i)
		{
			GetData()[i] = mm::Transfer(InOther[i]);
		}

		Size = InOther.Size;

#if MM_DEBUG
		Version++;
#endif

		return *this;
	}

	TItemType& operator [](uint32 InIndex)
	{
		MM_ASSERT(InIndex < Size);

		return GetData()[InIndex];
	}

	const TItemType& operator [](uint32 InIndex) const
	{
		MM_ASSERT(InIndex < Size);

		return GetData()[InIndex];
	}

private:
	alignas(alignof(TItemType)) uint8 Buffer[TCapacity * sizeof(TItemType)];
	uint32 Size = 0;
#if MM_DEBUG
	uint32 Version = 0;
#endif
};

MM_NAMESPACE_END()
