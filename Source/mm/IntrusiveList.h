#pragma once

#include "mm.h"

MM_NAMESPACE(mm)

#define MM_INTRUSIVE_LIST_OBJ(type) struct { type* Next = nullptr; type* Prev = nullptr; void* List = nullptr; } IntrusiveListNode; friend class mm::IntrusiveList<type>;
#define MM_INTRUSIVE_LIST_OBJ_CHILD(type) friend class mm::IntrusiveList<type>;

MM_FORWARD_TEMPLATE template <typename TItemType> requires (not C_Pointer<TItemType>)
class IntrusiveList
{
	template <bool TConst>
	class Iterator
	{
	public:
		using ListType = T_Cond<TConst, const IntrusiveList, IntrusiveList>;
		using ItemType = TItemType*;

		explicit Iterator(ListType& InList, TItemType* InItem)
			: Owner(InList)
			, Item(InItem)
#if MM_DEBUG
			, Version(InList.Version)
#endif
		{
		}

		MM_FORCEINLINE bool operator !=(const Iterator& InOther) const
		{
#if MM_DEBUG
			MM_ASSERT(Version == Owner.Version);
			MM_ASSERT(Version == InOther.Version);
#endif

			return Item != InOther.Item;
		}

		MM_FORCEINLINE void operator ++()
		{
#if MM_DEBUG
			MM_ASSERT(Version == Owner.Version);
#endif

			if (not Item)
			{
				Item = Owner.Head;
			}
			else
			{
				Item = Next(Item);
			}
		}

		MM_FORCEINLINE ItemType operator *()
		{
#if MM_DEBUG
			MM_ASSERT(Version == Owner.Version);
#endif

			return Item;
		}

		MM_FORCEINLINE explicit operator bool() const
		{
#if MM_DEBUG
			MM_ASSERT(Version == Owner.Version);
#endif

			return Item != nullptr;
		}

		MM_FORCEINLINE operator Iterator<true>() const requires (not TConst)
		{
			return Iterator<true>(Owner, Item);
		}

		MM_FORCEINLINE void RemoveCurrent() requires (not TConst)
		{
#if MM_DEBUG
			MM_ASSERT(Version == Owner.Version);
#endif

			ItemType PrevItem = Prev(Item);

			Owner.Remove(Item);
			Item = PrevItem;
#if MM_DEBUG
			Version = Owner.Version;
#endif
		}

		MM_FORCEINLINE void DeleteCurrent(mm::MemHandle InMemHandle) requires (not TConst)
		{
#if MM_DEBUG
			MM_ASSERT(Version == Owner.Version);
#endif

			ItemType PrevItem = Prev(Item);

			Owner.Delete(InMemHandle, Item);
			Item = PrevItem;
#if MM_DEBUG
			Version = Owner.Version;
#endif
		}

	private:
		ListType& Owner;
		ItemType Item;
#if MM_DEBUG
		uint32 Version;
#endif

		friend class IntrusiveList;
	};

public:
	IntrusiveList()
	{
	}

	MM_COLLECTION_ITER_BOILERPLATE(Head, Tail, nullptr)

	void Add(TItemType* InItem)
	{
		MM_ASSERT(InItem);
		MM_ASSERT(not List(InItem));
		MM_ASSERT(not Prev(InItem));
		MM_ASSERT(not Next(InItem));

		Prev(InItem) = Tail;
		Next(InItem) = nullptr;
		List(InItem) = this;

		if (Tail)
		{
			Next(Tail) = InItem;
		}
		else
		{
			MM_ASSERT(not Head);

			Head = InItem;
		}

		Tail = InItem;
		Size++;

#if MM_DEBUG
		Version++;
#endif
	}

	void AddFront(TItemType* InItem)
	{
		MM_ASSERT(InItem);
		MM_ASSERT(not List(InItem));
		MM_ASSERT(not Prev(InItem));
		MM_ASSERT(not Next(InItem));

		Next(InItem) = Head;
		Prev(InItem) = nullptr;
		List(InItem) = this;

		if (Head)
		{
			Prev(Head) = InItem;
		}
		else
		{
			MM_ASSERT(not Tail);

			Tail = InItem;
		}

		Head = InItem;
		Size++;

#if MM_DEBUG
		Version++;
#endif
	}

	void Insert(TItemType* InBeforeItem, TItemType* InItem)
	{
		if (not InBeforeItem)
		{
			Add(InItem);

			return;
		}

		MM_ASSERT(InBeforeItem);
		MM_ASSERT(InItem);
		MM_ASSERT(not List(InItem));
		MM_ASSERT(not Prev(InItem));
		MM_ASSERT(not Next(InItem));

		if (InBeforeItem == Head)
		{
			MM_ASSERT(not Prev(InBeforeItem));

			Head = InItem;
		}
		else
		{
			Next(Prev(InBeforeItem)) = InItem;
		}

		Prev(InItem) = Prev(InBeforeItem);
		Next(InItem) = InBeforeItem;
		List(InItem) = this;

		Prev(InBeforeItem) = InItem;

		Size++;

#if MM_DEBUG
		Version++;
#endif
	}

	template <C_Invocable<bool, const TItemType*> TFunction>
	void InsertWhere(const TFunction& InFunction, TItemType* InItem)
	{
		TItemType* Iter = Head;

		while (Iter)
		{
			if (InFunction(Iter))
			{
				Insert(Iter, InItem);

				return;
			}

			Iter = Next(Iter);
		}

		Add(InItem);
	}

	bool Remove(TItemType* InItem)
	{
		if (not List(InItem))
		{
			return false;
		}

		MM_ASSERT(List(InItem) == this);

		if (InItem == Head)
		{
			MM_ASSERT(not Prev(InItem));

			Head = Next(Head);
		}
		else
		{
			Next(Prev(InItem)) = Next(InItem);
		}

		if (InItem == Tail)
		{
			MM_ASSERT(not Next(InItem));

			Tail = Prev(Tail);
		}
		else
		{
			Prev(Next(InItem)) = Prev(InItem);
		}

		Prev(InItem) = nullptr;
		Next(InItem) = nullptr;
		List(InItem) = nullptr;

		--Size;

#if MM_DEBUG
		Version++;
#endif

		return true;
	}

	template <C_Invocable<bool, const TItemType*> TFunction>
	bool RemoveWhere(const TFunction& InFunction)
	{
		TItemType* Iter = Head;

		while (Iter)
		{
			if (InFunction(Iter))
			{
				Remove(Iter);

				return true;
			}

			Iter = Next(Iter);
		}

		return false;
	}

	void Delete(mm::MemHandle InMemHandle, TItemType* InItem)
	{
		Remove(InItem);

		mm::Delete(InMemHandle, InItem);
	}

	void DeleteAll(mm::MemHandle InMemHandle)
	{
		TItemType* Item = Head;

		while (Item)
		{
			TItemType* NextItem = Next(Item);

			mm::Delete(InMemHandle, Item);

			Item = NextItem;
		}

		Head = nullptr;
		Tail = nullptr;
		Size = 0;

#if MM_DEBUG
		Version++;
#endif
	}

	TItemType* PopBack()
	{
		if (not Size)
		{
			return nullptr;
		}

		TItemType* Item = Tail;

		if (Item == Head)
		{
			Head = Next(Head);
		}
		else
		{
			Next(Prev(Item)) = Next(Item);
		}

		Tail = Prev(Tail);

		Prev(Item) = nullptr;
		Next(Item) = nullptr;
		List(Item) = nullptr;

		--Size;

#if MM_DEBUG
		Version++;
#endif

		return Item;
	}

	TItemType* PopFront()
	{
		if (not Size)
		{
			return nullptr;
		}

		TItemType* Item = Head;

		Head = Next(Head);

		if (Item == Tail)
		{
			Tail = Prev(Tail);
		}
		else
		{
			Prev(Next(Item)) = Prev(Item);
		}

		Prev(Item) = nullptr;
		Next(Item) = nullptr;
		List(Item) = nullptr;

		--Size;

#if MM_DEBUG
		Version++;
#endif

		return Item;
	}

	bool Contains(const TItemType* InItem) const
	{
		if (InItem and List(InItem) == this)
		{
			return true;
		}

		return false;
	}

	template <C_Invocable<bool, const TItemType*> TFunction>
	bool ContainsWhere(const TFunction& InFunction) const
	{
		TItemType* Iter = Head;

		while (Iter)
		{
			if (InFunction(Iter))
			{
				return true;
			}

			Iter = Next(Iter);
		}

		return false;
	}

	void Clear()
	{
		while (Head)
		{
			Remove(Head);
		}

#if MM_DEBUG
		Version++;
#endif
	}

	MM_FORCEINLINE TItemType* GetHead() const
	{
		return Head;
	}

	MM_FORCEINLINE TItemType* GetTail() const
	{
		return Tail;
	}

	MM_FORCEINLINE TItemType* GetPrev(TItemType* InItem, bool bInWrap = false) const
	{
		MM_ASSERT(InItem);
		MM_ASSERT(List(InItem) == this);

		if (bInWrap and not Prev(InItem))
		{
			return Tail;
		}

		return Prev(InItem);
	}

	MM_FORCEINLINE TItemType* GetNext(TItemType* InItem, bool bInWrap = false) const
	{
		MM_ASSERT(InItem);
		MM_ASSERT(List(InItem) == this);

		if (bInWrap and not Next(InItem))
		{
			return Head;
		}

		return Next(InItem);
	}

	MM_FORCEINLINE uint32 GetSize() const
	{
		return Size;
	}

	MM_FORCEINLINE bool IsEmpty() const
	{
		return Size == 0;
	}

private:
	TItemType* Head = nullptr;
	TItemType* Tail = nullptr;
	uint32 Size = 0;
#if MM_DEBUG
	uint32 Version = 0;
#endif

	MM_FORCEINLINE static TItemType* Next(const TItemType* InItem)
	{
		return mm::PtrCast<TItemType>(InItem->IntrusiveListNode.Next);
	}

	MM_FORCEINLINE static TItemType*& Next(TItemType* InItem)
	{
		return *mm::PtrCast<TItemType*>(&InItem->IntrusiveListNode.Next);
	}

	MM_FORCEINLINE static TItemType* Prev(const TItemType* InItem)
	{
		return mm::PtrCast<TItemType>(InItem->IntrusiveListNode.Prev);
	}

	MM_FORCEINLINE static TItemType*& Prev(TItemType* InItem)
	{
		return *mm::PtrCast<TItemType*>(&InItem->IntrusiveListNode.Prev);
	}

	MM_FORCEINLINE static IntrusiveList* List(const TItemType* InItem)
	{
		return mm::PtrCast<IntrusiveList>(InItem->IntrusiveListNode.List);
	}

	MM_FORCEINLINE static IntrusiveList*& List(TItemType* InItem)
	{
		return *mm::PtrCast<IntrusiveList*>(&InItem->IntrusiveListNode.List);
	}
};

MM_NAMESPACE_END()
