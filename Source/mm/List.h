#pragma once

#include "mm.h"

MM_NAMESPACE(mm)

MM_FORWARD_TEMPLATE template <typename TItemType>
class List : public mm::NoCopy
{
	struct NodeType
	{
		NodeType* Next;
		NodeType* Prev;
		alignas(alignof(TItemType)) uint8 ItemBuffer[sizeof(TItemType)];
	};

	template <bool TConst>
	class Iterator
	{
	public:
		using ListType = T_Cond<TConst, const List, List>;
		using IterNodeType = T_Cond<TConst, const NodeType, NodeType>;
		using ItemType = T_Cond<TConst, const TItemType, TItemType>;

		explicit Iterator(ListType& InList, IterNodeType* InNode)
			: Owner(InList)
			, Node(InNode)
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

			return Node != InOther.Node;
		}

		MM_FORCEINLINE void operator ++()
		{
#if MM_DEBUG
			MM_ASSERT(Version == Owner.Version);
#endif

			Node = Node->Next;
		}

		MM_FORCEINLINE ItemType& operator *()
		{
#if MM_DEBUG
			MM_ASSERT(Version == Owner.Version);
#endif

			return GetItem(Node);
		}

		MM_FORCEINLINE explicit operator bool() const
		{
#if MM_DEBUG
			MM_ASSERT(Version == Owner.Version);
#endif

			return Node != &Owner.Head;
		}

		MM_FORCEINLINE operator Iterator<true>() const requires (not TConst)
		{
			return Iterator<true>(Owner, Node);
		}

		MM_FORCEINLINE void RemoveCurrent() requires (not TConst)
		{
#if MM_DEBUG
			MM_ASSERT(Version == Owner.Version);
#endif

			IterNodeType* Prev = Node->Prev;

			Owner.Remove(*this);
			Node = Prev;
#if MM_DEBUG
			Version = Owner.Version;
#endif
		}

	private:
		ListType& Owner;
		IterNodeType* Node;
#if MM_DEBUG
		uint32 Version;
#endif

		friend class List;
	};

public:
	List()
	{
		Head.Next = &Head;
		Head.Prev = &Head;
	}

	~List()
	{
		Finalize();
	}

	MM_COLLECTION_ITER_BOILERPLATE(Head.Next, Head.Prev, &Head)
	MM_COLLECTION_FIND_BOILERPLATE()
	MM_COLLECTION_INSERT_BOILERPLATE()
	MM_COLLECTION_REMOVE_BOILERPLATE()

	template <typename... TArgs>
	TItemType& Add(TArgs&&... args)
	{
		NodeType* Node = CreateNode();

		Node->Next = &Head;
		Node->Prev = Head.Prev;

		Head.Prev->Next = Node;
		Head.Prev = Node;

		mm::Construct(&GetItem(Node), mm::Forward<TArgs>(args)...);

		Size++;

#if MM_DEBUG
		Version++;
#endif

		return GetItem(Node);
	}

	template <typename... TArgs>
	TItemType& AddFront(TArgs&&... args)
	{
		NodeType* Node = CreateNode();

		Node->Prev = &Head;
		Node->Next = Head.Next;

		Head.Next->Prev = Node;
		Head.Next = Node;

		mm::Construct(&GetItem(Node), mm::Forward<TArgs>(args)...);

		Size++;

#if MM_DEBUG
		Version++;
#endif

		return GetItem(Node);
	}

	template <typename... TArgs>
	TItemType& Insert(const ConstIteratorType& Iter, TArgs&&... args)
	{
		NodeType* Node = CreateNode();
		NodeType* AtNode = (NodeType*)Iter.Node;

		Node->Next = AtNode;
		Node->Prev = AtNode->Prev;

		AtNode->Prev->Next = Node;
		AtNode->Prev = Node;

		mm::Construct(&GetItem(Node), mm::Forward<TArgs>(args)...);

		Size++;

#if MM_DEBUG
		Version++;
#endif

		return GetItem(Node);
	}

	void Remove(const ConstIteratorType& Iter)
	{
#if MM_DEBUG
		MM_ASSERT(Iter.Version == Version);
#endif
		MM_ASSERT(Iter.Node != &Head);

		NodeType* Node = (NodeType*)Iter.Node;

		Node->Next->Prev = Node->Prev;
		Node->Prev->Next = Node->Next;

		mm::Destruct(&GetItem(Node));

		ReleaseNode(Node);

		--Size;

#if MM_DEBUG
		Version++;
#endif
	}

	TItemType PopBack()
	{
		MM_ASSERT(Size > 0);

		NodeType* Node = Head.Prev;

		Node->Prev->Next = &Head;

		Head.Prev = Node->Prev;

		TItemType Item = mm::Transfer(GetItem(Node));

		mm::Destruct(&GetItem(Node));

		ReleaseNode(Node);

		--Size;

#if MM_DEBUG
		Version++;
#endif

		return Item;
	}

	TItemType PopFront()
	{
		MM_ASSERT(Size > 0);

		NodeType* Node = Head.Next;

		Node->Next->Prev = &Head;

		Head.Next = Node->Next;

		TItemType Item = mm::Transfer(GetItem(Node));

		mm::Destruct(&GetItem(Node));

		ReleaseNode(Node);

		--Size;

#if MM_DEBUG
		Version++;
#endif

		return Item;
	}

	void Initialize(mm::MemHandle InMemHandle, uint32 InFreeNodeMax = 0)
	{
		if (MemHandle == InMemHandle)
		{
			Clear();

			return;
		}

		Finalize();

		MemHandle = InMemHandle;
		FreeNodeMax = InFreeNodeMax;

#if MM_DEBUG
		Version++;
#endif
	}

	void Finalize()
	{
		NodeType* Node = Head.Next;

		while (Node != &Head)
		{
			NodeType* NextNode = Node->Next;

			mm::Destruct(&GetItem(Node));
			mm::Delete(MemHandle, Node);

			Node = NextNode;
		}

		while (FreeNode)
		{
			NodeType* NextNode = FreeNode->Next;

			mm::Delete(MemHandle, FreeNode);

			FreeNode = NextNode;
		}

		Head.Next = &Head;
		Head.Prev = &Head;
		MemHandle = nullptr;
		Size = 0;
		FreeNodeSize = 0;
		FreeNodeMax = 0;

#if MM_DEBUG
		Version++;
#endif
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

private:
	NodeType Head;
	NodeType* FreeNode = nullptr;
	uint32 Size = 0;
	uint32 FreeNodeSize = 0;
	uint32 FreeNodeMax = 0;
	mm::MemHandle MemHandle;
#if MM_DEBUG
	uint32 Version = 0;
#endif

	MM_FORCEINLINE NodeType* CreateNode()
	{
		NodeType* Node;

		if (FreeNodeSize)
		{
			Node = FreeNode;

			FreeNode = Node->Next;
			FreeNodeSize--;
		}
		else
		{
			Node = mm::New<NodeType>(MM_TAG_ALLOC(MemHandle));
		}

		return Node;
	}

	MM_FORCEINLINE void ReleaseNode(NodeType* InNode)
	{
		if (FreeNodeSize >= FreeNodeMax)
		{
			mm::Delete(MemHandle, InNode);
		}
		else
		{
			InNode->Next = FreeNode;

			FreeNode = InNode;
			FreeNodeSize++;
		}
	}

	MM_FORCEINLINE static TItemType& GetItem(NodeType* InNode)
	{
		return *mm::PtrCast<TItemType>(InNode->ItemBuffer);
	}

	MM_FORCEINLINE static const TItemType& GetItem(const NodeType* InNode)
	{
		return *mm::PtrCast<TItemType>(InNode->ItemBuffer);
	}
};

MM_NAMESPACE_END()
