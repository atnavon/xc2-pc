#pragma once

#include "mm.h"

MM_NAMESPACE(mm)

MM_FORWARD_TEMPLATE template <typename TItemType, uint32 TCapacity>
class InlineList
{
	using IndexType = T_Cond<TCapacity <= UINT8_MAX, uint8, T_Cond<TCapacity <= UINT16_MAX, uint16, T_Cond<TCapacity <= UINT32_MAX, uint32, uint64>>>;

	struct NodeType
	{
		IndexType Index;
		IndexType NextIndex;
		IndexType PrevIndex;
		alignas(alignof(TItemType)) uint8 ItemBuffer[sizeof(TItemType)];
	};

	template <bool TConst>
	class Iterator
	{
	public:
		using ListType = T_Cond<TConst, const InlineList, InlineList>;
		using ItemType = T_Cond<TConst, const TItemType, TItemType>;

		explicit Iterator(ListType& InList, IndexType InIndex)
			: Owner(InList)
			, Index(InIndex)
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

			return Index != InOther.Index;
		}

		MM_FORCEINLINE void operator ++()
		{
#if MM_DEBUG
			MM_ASSERT(Version == Owner.Version);
#endif

			Index = Owner.Nodes[Index].NextIndex;
		}

		MM_FORCEINLINE ItemType& operator *()
		{
#if MM_DEBUG
			MM_ASSERT(Version == Owner.Version);
#endif

			return GetItem(Owner.Nodes[Index]);
		}

		MM_FORCEINLINE explicit operator bool() const
		{
#if MM_DEBUG
			MM_ASSERT(Version == Owner.Version);
#endif

			return Index != 0;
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

			IndexType PrevIndex = Owner.Nodes[Index].PrevIndex;

			Owner.Remove(*this);
			Index = PrevIndex;
#if MM_DEBUG
			Version = Owner.Version;
#endif
		}

	private:
		ListType& Owner;
		IndexType Index;
#if MM_DEBUG
		uint32 Version;
#endif

		friend class InlineList;
	};

public:
	InlineList()
	{
		Nodes[0].Index = 0;
		Nodes[0].NextIndex = 0;
		Nodes[0].PrevIndex = 0;

		for (uint32 i = 0; i <= TCapacity; ++i)
		{
			FreeIndices[i] = i;
		}
	}

	~InlineList()
	{
		IndexType IterIndex = Nodes[0].NextIndex;

		while (IterIndex != 0)
		{
			mm::Destruct(&GetItem(Nodes[IterIndex]));

			IterIndex = Nodes[IterIndex].NextIndex;
		}
	}

	MM_COLLECTION_ITER_BOILERPLATE(Nodes[0].NextIndex, Nodes[0].PrevIndex, 0)
	MM_COLLECTION_FIND_BOILERPLATE()
	MM_COLLECTION_INSERT_BOILERPLATE()
	MM_COLLECTION_REMOVE_BOILERPLATE()

	template <typename... TArgs>
	TItemType& Add(TArgs&&... args)
	{
		MM_ASSERT(Size < TCapacity);

		IndexType Index = FreeIndices[TCapacity - Size];

#if MM_DEBUG
		MM_ASSERT(Index != 0);
#endif

		IndexType NextIndex = 0;
		IndexType PrevIndex = Nodes[0].PrevIndex;
		NodeType& Node = Nodes[Index];

#if MM_DEBUG
		FreeIndices[TCapacity - Size] = 0;
#endif

		mm::Construct(&GetItem(Node), mm::Forward<TArgs>(args)...);

		Node.Index = Index;
		Node.NextIndex = NextIndex;
		Node.PrevIndex = PrevIndex;

		Nodes[PrevIndex].NextIndex = Index;
		Nodes[NextIndex].PrevIndex = Index;

		Size++;

#if MM_DEBUG
		Version++;
#endif

		return GetItem(Node);
	}

	template <typename... TArgs>
	TItemType& AddFront(TArgs&&... args)
	{
		MM_ASSERT(Size < TCapacity);

		IndexType Index = FreeIndices[TCapacity - Size];

#if MM_DEBUG
		MM_ASSERT(Index != 0);
#endif

		IndexType PrevIndex = 0;
		IndexType NextIndex = Nodes[0].NextIndex;
		NodeType& Node = Nodes[Index];

#if MM_DEBUG
		FreeIndices[TCapacity - Size] = 0;
#endif

		mm::Construct(&GetItem(Node), mm::Forward<TArgs>(args)...);

		Node.Index = Index;
		Node.NextIndex = NextIndex;
		Node.PrevIndex = PrevIndex;

		Nodes[PrevIndex].NextIndex = Index;
		Nodes[NextIndex].PrevIndex = Index;

		Size++;

#if MM_DEBUG
		Version++;
#endif

		return GetItem(Node);
	}

	template <typename... TArgs>
	TItemType& Insert(const ConstIteratorType& Iter, TArgs&&... args)
	{
#if MM_DEBUG
		MM_ASSERT(Iter.Version == Version);
#endif
		MM_ASSERT(Size < TCapacity);

		IndexType Index = FreeIndices[TCapacity - Size];

#if MM_DEBUG
		MM_ASSERT(Index != 0);
#endif

		IndexType NextIndex = Iter.Index;
		IndexType PrevIndex = Nodes[Iter.Index].PrevIndex;
		NodeType& Node = Nodes[Index];

#if MM_DEBUG
		FreeIndices[TCapacity - Size] = 0;
#endif

		mm::Construct(&GetItem(Node), mm::Forward<TArgs>(args)...);

		Node.Index = Index;
		Node.NextIndex = NextIndex;
		Node.PrevIndex = PrevIndex;

		Nodes[PrevIndex].NextIndex = Index;
		Nodes[NextIndex].PrevIndex = Index;

		Size++;

#if MM_DEBUG
		Version++;
#endif

		return GetItem(Node);
	}

	void Remove(const ConstIteratorType& Iter, TItemType* OutItem = nullptr)
	{
#if MM_DEBUG
		MM_ASSERT(Iter.Version == Version);
#endif
		MM_ASSERT(Iter.Index > 0 and Iter.Index <= TCapacity);

		NodeType& Node = Nodes[Iter.Index];

		if (OutItem)
		{
			*OutItem = mm::Transfer(GetItem(Node));
		}

		FreeIndices[TCapacity - Size + 1] = Iter.Index;

		Nodes[Node.PrevIndex].NextIndex = Node.NextIndex;
		Nodes[Node.NextIndex].PrevIndex = Node.PrevIndex;

		mm::Destruct(&GetItem(Node));

#if MM_DEBUG
		Node.Index = 0;
		Node.NextIndex = 0;
		Node.PrevIndex = 0;
#endif

		--Size;

#if MM_DEBUG
		Version++;
#endif
	}

	bool RemoveRef(const TItemType& InItem)
	{
		NodeType* Node = (NodeType*)((uint64)(&InItem) - offsetof(NodeType, ItemBuffer));

		MM_ASSERT(Node->Index == Node - Nodes);

		if (Node < Nodes + 1 or Node > Nodes + TCapacity)
		{
			return false;
		}

		FreeIndices[TCapacity - Size + 1] = Node->Index;

		Nodes[Node->PrevIndex].NextIndex = Node->NextIndex;
		Nodes[Node->NextIndex].PrevIndex = Node->PrevIndex;

		mm::Destruct(&GetItem(*Node));

#if MM_DEBUG
		Node->Index = 0;
		Node->NextIndex = 0;
		Node->PrevIndex = 0;
#endif

		--Size;

#if MM_DEBUG
		Version++;
#endif

		return true;
	}

	TItemType PopBack()
	{
		MM_ASSERT(Size > 0);

		IndexType NodeIndex = Nodes[0].PrevIndex;
		NodeType& Node = Nodes[NodeIndex];

		FreeIndices[TCapacity - Size + 1] = NodeIndex;

		Nodes[Node.PrevIndex].NextIndex = 0;
		Nodes[0].PrevIndex = Node.PrevIndex;

		TItemType Item = mm::Transfer(GetItem(Node));

		mm::Destruct(&GetItem(Node));

#if MM_DEBUG
		Node.Index = 0;
		Node.NextIndex = 0;
		Node.PrevIndex = 0;
#endif

		--Size;

#if MM_DEBUG
		Version++;
#endif

		return Item;
	}

	TItemType PopFront()
	{
		MM_ASSERT(Size > 0);

		IndexType NodeIndex = Nodes[0].NextIndex;
		NodeType& Node = Nodes[NodeIndex];

		FreeIndices[TCapacity - Size + 1] = NodeIndex;

		Nodes[Node.NextIndex].PrevIndex = 0;
		Nodes[0].NextIndex = Node.NextIndex;

		TItemType Item = mm::Transfer(GetItem(Node));

		mm::Destruct(&GetItem(Node));

#if MM_DEBUG
		Node.Index = 0;
		Node.NextIndex = 0;
		Node.PrevIndex = 0;
#endif

		--Size;

#if MM_DEBUG
		Version++;
#endif

		return Item;
	}

	MM_FORCEINLINE void Clear()
	{
		while (auto Iter = Front())
		{
			Iter.RemoveCurrent();
		}

#if MM_DEBUG
		Version++;
#endif
	}

	MM_FORCEINLINE uint32 GetSize() const
	{
		return Size;
	}

	MM_FORCEINLINE bool IsEmpty() const
	{
		return Size == 0;
	}

	MM_FORCEINLINE bool IsFull() const
	{
		return Size >= TCapacity;
	}

	MM_FORCEINLINE TItemType& GetHead()
	{
		MM_ASSERT(Size > 0);

		return GetItem(Nodes[Nodes[0].NextIndex]);
	}

	MM_FORCEINLINE const TItemType& GetHead() const
	{
		MM_ASSERT(Size > 0);

		return GetItem(Nodes[Nodes[0].NextIndex]);
	}

	MM_FORCEINLINE TItemType& GetTail()
	{
		MM_ASSERT(Size > 0);

		return GetItem(Nodes[Nodes[0].PrevIndex]);
	}

	MM_FORCEINLINE const TItemType& GetTail() const
	{
		MM_ASSERT(Size > 0);

		return GetItem(Nodes[Nodes[0].PrevIndex]);
	}

private:
	NodeType Nodes[TCapacity + 1];
	IndexType FreeIndices[TCapacity + 1];
	IndexType Size = 0;
#if MM_DEBUG
	uint32 Version = 0;
#endif

	MM_FORCEINLINE static TItemType& GetItem(NodeType& InNode)
	{
		return *mm::PtrCast<TItemType>(InNode.ItemBuffer);
	}

	MM_FORCEINLINE static const TItemType& GetItem(const NodeType& InNode)
	{
		return *mm::PtrCast<TItemType>(InNode.ItemBuffer);
	}
};

MM_NAMESPACE_END()
