#pragma once

#include "mm.h"

MM_NAMESPACE(mm)

MM_FORWARD_TEMPLATE template <typename TItemType>
class Queue
{
	template <bool TConst>
	class Iterator
	{
	public:
		using QueueType = T_Cond<TConst, const Queue, Queue>;
		using ItemType = T_Cond<TConst, const TItemType, TItemType>;

		explicit Iterator(QueueType& InQueue, uint32 InIndex)
			: Owner(InQueue)
			, Index(InIndex)
#if MM_DEBUG
			, Version(InQueue.Version)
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
		QueueType& Owner;
		uint32 Index;
#if MM_DEBUG
		uint32 Version;
#endif

		friend class Queue;
	};

public:
	Queue()
	{
	}

	~Queue()
	{
		Finalize();
	}

	MM_COLLECTION_ITER_BOILERPLATE(0, Size > 0 ? Size - 1 : Size, Size)
	MM_COLLECTION_FIND_BOILERPLATE()
	MM_COLLECTION_INSERT_BOILERPLATE()
	MM_COLLECTION_REMOVE_BOILERPLATE()

	void Initialize(mm::MemHandle InMemHandle, uint32 InCapacity = 0)
	{
		if (MemHandle == InMemHandle)
		{
			Clear();
			Expand(InCapacity);

			return;
		}

		Finalize();

		MemHandle = InMemHandle;

		Expand(InCapacity);

#if MM_DEBUG
		Version++;
#endif
	}

	void Finalize()
	{
		Clear();

		mm::SafeFree(MemHandle, Items);

		MemHandle = nullptr;
		Head = 0;
		Size = 0;
		Capacity = 0;

#if MM_DEBUG
		Version++;
#endif
	}

	void Expand(uint32 InCapacity)
	{
		MM_ASSERT(MemHandle);

		if (InCapacity <= Capacity)
		{
			return;
		}

		TItemType* NewItems = mm::MallocN<TItemType>(MM_TAG_ALLOC(MemHandle), InCapacity);

		MM_ASSERT(NewItems);

		if (Size)
		{
			for (uint32 i = 0; i < Size; ++i)
			{
				mm::Construct(NewItems + i, mm::Transfer(GetItem(i)));
				mm::Destruct(&GetItem(i));
			}
		}

		mm::Free(MemHandle, Items);

		Capacity = InCapacity;
		Items = NewItems;
		Head = 0;

#if MM_DEBUG
		Version++;
#endif
	}

	template <typename... TArgs>
	TItemType& PushBack(TArgs&&... args)
	{
		if (Size == Capacity)
		{
			Expand(Size ? Size * 2 : 16);
		}

		TItemType* Item = mm::Construct(&GetItem(Size), mm::Forward<TArgs>(args)...);

		Size++;

#if MM_DEBUG
		Version++;
#endif

		return *Item;
	}

	template <typename... TArgs>
	TItemType& PushFront(TArgs&&... args)
	{
		if (Size == Capacity)
		{
			Expand(Size ? Size * 2 : 16);
		}

		Head = (Head + Capacity - 1) % Capacity;

		TItemType* Item = mm::Construct(Items + Head, mm::Forward<TArgs>(args)...);

		Size++;

#if MM_DEBUG
		Version++;
#endif

		return *Item;
	}

	TItemType PopBack()
	{
		MM_ASSERT(Size > 0);

		TItemType Item = mm::Transfer(GetItem(Size - 1));

		mm::Destruct(&GetItem(Size - 1));

		--Size;

#if MM_DEBUG
		Version++;
#endif

		return Item;
	}

	TItemType PopFront()
	{
		MM_ASSERT(Size > 0);

		TItemType Item = mm::Transfer(Items[Head]);

		mm::Destruct(Items + Head);

		Head = (Head + 1) % Capacity;
		--Size;

#if MM_DEBUG
		Version++;
#endif

		return Item;
	}

	bool TryPopBack(TItemType& OutItem)
	{
		if (Size == 0)
		{
			return false;
		}

		OutItem = mm::Transfer(GetItem(Size - 1));

		mm::Destruct(&GetItem(Size - 1));

		--Size;

#if MM_DEBUG
		Version++;
#endif

		return true;
	}

	bool TryPopFront(TItemType& OutItem)
	{
		if (Size == 0)
		{
			return false;
		}

		OutItem = mm::Transfer(Items[Head]);

		mm::Destruct(Items + Head);

		Head = (Head + 1) % Capacity;
		--Size;

#if MM_DEBUG
		Version++;
#endif

		return true;
	}

	const TItemType& PeekBack()
	{
		MM_ASSERT(Size > 0);

		return GetItem(Size - 1);
	}

	const TItemType& PeekFront()
	{
		MM_ASSERT(Size > 0);

		return Items[Head];
	}

	bool TryPeekBack(TItemType& OutItem)
	{
		if (Size == 0)
		{
			return false;
		}

		OutItem = GetItem(Size - 1);

		return true;
	}

	bool TryPeekFront(TItemType& OutItem)
	{
		if (Size == 0)
		{
			return false;
		}

		OutItem = Items[Head];

		return true;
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

		if (Size == Capacity)
		{
			Expand(Size ? Size * 2 : 16);
		}

		if (InIndex != Size)
		{
			mm::Construct(&GetItem(Size), mm::Transfer(GetItem(Size - 1)));

			for (uint32 i = Size - 1; i > InIndex; --i)
			{
				GetItem(i) = mm::Transfer(GetItem(i - 1));
			}

			mm::Destruct(&GetItem(InIndex));
		}

		TItemType* Item = mm::Construct(&GetItem(InIndex), mm::Forward<TArgs>(args)...);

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

		if (InIndex == 0)
		{
			mm::Destruct(Items + Head);

			Head = (Head + 1) % Capacity;
		}
		else
		{
			for (uint32 i = InIndex + 1; i < Size; ++i)
			{
				GetItem(i - 1) = mm::Transfer(GetItem(i));
			}

			mm::Destruct(&GetItem(Size - 1));
		}

		--Size;

		if (not Size)
		{
			Head = 0;
		}

#if MM_DEBUG
		Version++;
#endif
	}

	MM_FORCEINLINE void Clear()
	{
		for (uint32 i = 0; i < Size; ++i)
		{
			mm::Destruct(&GetItem(i));
		}

		Head = 0;
		Size = 0;

#if MM_DEBUG
		Version++;
#endif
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

	TItemType& operator [](uint32 InIndex)
	{
		MM_ASSERT(InIndex < Size);

		return GetItem(InIndex);
	}

	const TItemType& operator [](uint32 InIndex) const
	{
		MM_ASSERT(InIndex < Size);

		return GetItem(InIndex);
	}

private:
	TItemType* Items = nullptr;
	uint32 Head = 0;
	uint32 Size = 0;
	uint32 Capacity = 0;
	mm::MemHandle MemHandle;
#if MM_DEBUG
	uint32 Version = 0;
#endif

	MM_FORCEINLINE TItemType& GetItem(uint32 InIndex)
	{
		return Items[(Head + InIndex) % Capacity];
	}

	MM_FORCEINLINE const TItemType& GetItem(uint32 InIndex) const
	{
		return Items[(Head + InIndex) % Capacity];
	}
};

MM_NAMESPACE_END()
