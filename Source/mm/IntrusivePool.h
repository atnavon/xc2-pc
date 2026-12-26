#pragma once

#include "mm.h"

MM_NAMESPACE(mm)

#define MM_INTRUSIVE_POOL_OBJ(type) struct { type* Next = nullptr; type* Prev = nullptr; void* Pool = nullptr; } IntrusivePoolNode; friend class mm::IntrusivePool<type>;
#define MM_INTRUSIVE_POOL_OBJ_CHILD(type) friend class mm::IntrusivePool<type>;

MM_FORWARD_TEMPLATE template <typename TItemType> requires (not C_Pointer<TItemType>)
class IntrusivePool
{
public:
	IntrusivePool()
	{
	}

	~IntrusivePool()
	{
		Finalize();
	}

	void Initialize(mm::MemHandle InMemHandle, uint32 InInitialCapacity = 0, uint32 InSlack = UINT32_MAX)
	{
		Finalize();

		MemHandle = InMemHandle;
		Slack = InSlack;
		FreeSize = mm::Math::Min(InInitialCapacity, InSlack);

		for (uint32 i = 0; i < FreeSize; ++i)
		{
			TItemType* Item = mm::Malloc<TItemType>(MM_TAG_ALLOC(MemHandle));

			Pool(Item) = this;
			Prev(Item) = FreeTail;
			Next(Item) = nullptr;

			if (FreeTail)
			{
				Next(FreeTail) = Item;
			}
			else
			{
				FreeHead = Item;
			}

			FreeTail = Item;
		}
	}

	void Finalize()
	{
		TItemType* FreeIter = FreeHead;

		while (FreeIter)
		{
			TItemType* Item = FreeIter;

			FreeIter = Next(FreeIter);

			mm::Free(MemHandle, Item);
		}

		TItemType* UsedIter = UsedHead;

		while (UsedIter)
		{
			TItemType* Item = UsedIter;

			UsedIter = Next(UsedIter);

			mm::Destruct(Item);
			mm::Free(MemHandle, Item);
		}

		MemHandle = nullptr;
		FreeHead = nullptr;
		FreeTail = nullptr;
		UsedHead = nullptr;
		UsedTail = nullptr;
		UsedSize = 0;
		FreeSize = 0;
		Slack = 0;
	}

	template <typename... TArgs>
	TItemType* Allocate(TArgs&&... InArgs)
	{
		TItemType* Item = FreeTail;

		if (Item)
		{
			if (FreeHead == FreeTail)
			{
				FreeHead = nullptr;
				FreeTail = nullptr;
			}
			else
			{
				Next(Prev(Item)) = nullptr;

				FreeTail = Prev(Item);
			}

			--FreeSize;
		}
		else
		{
			Item = mm::Malloc<TItemType>(MM_TAG_ALLOC(MemHandle));
		}

		mm::Construct(Item, mm::Forward<TArgs>(InArgs)...);

		Pool(Item) = this;
		Prev(Item) = UsedTail;
		Next(Item) = nullptr;

		if (UsedTail)
		{
			Next(UsedTail) = Item;
		}
		else
		{
			MM_ASSERT(not UsedHead);

			UsedHead = Item;
		}

		UsedTail = Item;
		UsedSize++;

		return Item;
	}

	void Free(TItemType* InItem)
	{
		MM_ASSERT(InItem);
		MM_ASSERT(Pool(InItem) == this);

		if (InItem == UsedHead)
		{
			MM_ASSERT(not Prev(InItem));

			UsedHead = Next(UsedHead);
		}
		else
		{
			Next(Prev(InItem)) = Next(InItem);
		}

		if (InItem == UsedTail)
		{
			MM_ASSERT(not Next(InItem));

			UsedTail = Prev(UsedTail);
		}
		else
		{
			Prev(Next(InItem)) = Prev(InItem);
		}

		--UsedSize;

		mm::Destruct(InItem);

		if (FreeSize >= Slack)
		{
			mm::Free(MemHandle, InItem);
		}
		else
		{
			Prev(InItem) = FreeTail;
			Next(InItem) = nullptr;

			if (FreeTail)
			{
				Next(FreeTail) = InItem;
			}
			else
			{
				MM_ASSERT(not FreeHead);

				FreeHead = InItem;
			}

			FreeTail = InItem;

			FreeSize++;
		}
	}

	MM_FORCEINLINE uint32 GetSize() const
	{
		return UsedSize;
	}

private:
	TItemType* FreeHead = nullptr;
	TItemType* FreeTail = nullptr;
	TItemType* UsedHead = nullptr;
	TItemType* UsedTail = nullptr;
	uint32 UsedSize = 0;
	uint32 FreeSize = 0;
	uint32 Slack = 0;
	mm::MemHandle MemHandle;

	MM_FORCEINLINE static TItemType* Next(const TItemType* InItem)
	{
		return mm::PtrCast<TItemType>(InItem->IntrusivePoolNode.Next);
	}

	MM_FORCEINLINE static TItemType*& Next(TItemType* InItem)
	{
		return *mm::PtrCast<TItemType*>(&InItem->IntrusivePoolNode.Next);
	}

	MM_FORCEINLINE static TItemType* Prev(const TItemType* InItem)
	{
		return mm::PtrCast<TItemType>(InItem->IntrusivePoolNode.Prev);
	}

	MM_FORCEINLINE static TItemType*& Prev(TItemType* InItem)
	{
		return *mm::PtrCast<TItemType*>(&InItem->IntrusivePoolNode.Prev);
	}

	MM_FORCEINLINE static IntrusivePool* Pool(const TItemType* InItem)
	{
		return mm::PtrCast<IntrusivePool>(InItem->IntrusivePoolNode.Pool);
	}

	MM_FORCEINLINE static IntrusivePool*& Pool(TItemType* InItem)
	{
		return *mm::PtrCast<IntrusivePool*>(&InItem->IntrusivePoolNode.Pool);
	}
};

MM_NAMESPACE_END()
