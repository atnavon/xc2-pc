#pragma once

#include "mm.h"

#include "Pair.h"

MM_NAMESPACE(mm)

template <typename TType>
bool HashMapEquals(const TType& InItem1, const TType& InItem2)
{
	return InItem1 == InItem2;
}

template <typename TType>
uint32 HashMapGetHash(const TType& InItem);

template <C_Integer TType>
uint32 HashMapGetHash(const TType& InItem)
{
	return (uint32)InItem;
}

template <>
inline bool HashMapEquals<const char*>(const char* const& InItem1, const char* const& InItem2)
{
	return mm::String::Equals(InItem1, InItem2);
}

template <>
inline uint32 HashMapGetHash(const char* const& InItem)
{
	uint32 Hash = 0;
	uint32 Length = mm::String::Length(InItem);

	for (uint32 i = 0; i < Length; ++i)
	{
		Hash = (Hash * 0x811C9DC5) ^ InItem[i];
	}

	return Hash;
}

MM_FORWARD_TEMPLATE template <typename TKeyType, typename TValueType>
class HashMap : public mm::NoCopy
{
	struct Node
	{
		Pair<TKeyType, TValueType> Pair;
		Node* Next;
	};

	struct NodeInfo
	{
		uint32 BucketIndex;
		Node* Node;
	};

	template <bool TConst>
	class Iterator
	{
	public:
		using HashMapType = T_Cond<TConst, const HashMap, HashMap>;
		using ValueType = T_Cond<TConst, const TValueType, TValueType>;
		using ItemType = T_Cond<TConst, const Pair<TKeyType, TValueType>, Pair<TKeyType, TValueType>>;
		using NodeType = Node;

		explicit Iterator(HashMapType& InHashMap, const NodeInfo& InItem)
			: Owner(InHashMap)
			, Item(InItem)
#if MM_DEBUG
			, Version(InHashMap.Version)
#endif
		{
		}

		MM_FORCEINLINE bool operator !=(const Iterator& InOther) const
		{
#if MM_DEBUG
			MM_ASSERT(Version == Owner.Version);
			MM_ASSERT(Version == InOther.Version);
#endif

			return Item.BucketIndex != InOther.Item.BucketIndex or Item.Node != InOther.Item.Node;
		}

		MM_FORCEINLINE void operator ++()
		{
#if MM_DEBUG
			MM_ASSERT(Version == Owner.Version);
#endif

			if (bDeleted)
			{
				bDeleted = false;
			}
			else
			{
				Item = Owner.GetNext(Item);
			}
		}

		MM_FORCEINLINE ItemType& operator *()
		{
#if MM_DEBUG
			MM_ASSERT(Version == Owner.Version);
#endif

			return Item.Node->Pair;
		}

		MM_FORCEINLINE explicit operator bool() const
		{
#if MM_DEBUG
			MM_ASSERT(Version == Owner.Version);
#endif

			return Item.Node;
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
			const NodeInfo& NextItem = Owner.GetNext(Item);

			Owner.Remove(*this);
			Item = NextItem;
			bDeleted = true;

#if MM_DEBUG
			Version = Owner.Version;
#endif
		}

	private:
		HashMapType& Owner;
		NodeInfo Item;
		bool bDeleted = false;
#if MM_DEBUG
		uint32 Version;
#endif

		friend class HashMap;
	};

public:
	HashMap()
	{
	}

	~HashMap()
	{
		Finalize();
	}

	MM_COLLECTION_ITER_BOILERPLATE(GetFirst(), GetLast(), NodeInfo(Capacity, nullptr))

	void Initialize(mm::MemHandle InMemHandle, uint32 InInitialCapacity = 0)
	{
		if (MemHandle == InMemHandle)
		{
			Clear();
			Expand(InInitialCapacity);

			return;
		}

		Finalize();

		Size = 0;
		Capacity = 0;
		MemHandle = InMemHandle;

		if (InInitialCapacity)
		{
			Expand(InInitialCapacity);
		}

#if MM_DEBUG
		Version++;
#endif
	}

	void Finalize()
	{
		Clear();

		mm::SafeFree(MemHandle, Buckets);

		MemHandle = nullptr;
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

		Node** NewBuckets = mm::CallocN<Node*>(MM_TAG_ALLOC(MemHandle), InCapacity);

		MM_ASSERT(NewBuckets);

		for (uint32 i = 0; i < Capacity; ++i)
		{
			Node* IterNode = Buckets[i];

			while (IterNode)
			{
				Node* NextNode = IterNode->Next;
				uint32 BucketIndex = HashMapGetHash<TKeyType>(IterNode->Pair.Key) % InCapacity;

				if (NewBuckets[BucketIndex])
				{
					IterNode->Next = NewBuckets[BucketIndex];
				}
				else
				{
					IterNode->Next = nullptr;
				}

				NewBuckets[BucketIndex] = IterNode;

				IterNode = NextNode;
			}
		}

		mm::Free(MemHandle, Buckets);

		Capacity = InCapacity;
		Buckets = NewBuckets;

#if MM_DEBUG
		Version++;
#endif
	}

	TValueType& FindOrAdd(const TKeyType& InKey)
	{
		uint32 BucketIndex;

		if (not Capacity or mm::Math::FDiv(Size, Capacity) > 2.0f)
		{
			Expand(mm::Math::Max(Capacity, 1) * 5);
		}

		if (Node* Node = FindNode(InKey, BucketIndex))
		{
			return Node->Pair.Value;
		}

		Node* NewNode = mm::New<Node>(MM_TAG_ALLOC(MemHandle));

		NewNode->Pair.Key = InKey;
		NewNode->Pair.Value = TValueType();

		if (Buckets[BucketIndex])
		{
			NewNode->Next = Buckets[BucketIndex];
		}
		else
		{
			NewNode->Next = nullptr;
		}

		Buckets[BucketIndex] = NewNode;

		Size++;

#if MM_DEBUG
		Version++;
#endif

		return NewNode->Pair.Value;
	}

	TValueType FindRef(const TKeyType& InKey) const
	{
		Node* Node = FindNode(InKey);

		if (not Node)
		{
			return TValueType();
		}

		return Node->Pair.Value;
	}

	TValueType* Find(const TKeyType& InKey)
	{
		Node* Node = FindNode(InKey);

		if (not Node)
		{
			return nullptr;
		}

		return &Node->Pair.Value;
	}

	const TValueType* Find(const TKeyType& InKey) const
	{
		Node* Node = FindNode(InKey);

		if (not Node)
		{
			return nullptr;
		}

		return &Node->Pair.Value;
	}

	bool Contains(const TKeyType& InKey) const
	{
		Node* Node = FindNode(InKey);

		return Node != nullptr;
	}

	bool Remove(const TKeyType& InKey)
	{
		uint32 BucketIndex;
		Node* Node = FindNode(InKey, BucketIndex);

		if (not Node)
		{
			return false;
		}

		RemoveNode(Node, BucketIndex);

		--Size;

#if MM_DEBUG
		Version++;
#endif

		return true;
	}

	bool Remove(const TKeyType& InKey, TValueType& OutValue)
	{
		uint32 BucketIndex;
		Node* Node = FindNode(InKey, BucketIndex);

		if (not Node)
		{
			return false;
		}

		OutValue = Node->Pair.Value;

		RemoveNode(Node, BucketIndex);

		--Size;

#if MM_DEBUG
		Version++;
#endif

		return true;
	}

	void Remove(const ConstIteratorType& Iter)
	{
#if MM_DEBUG
		MM_ASSERT(Iter.Version == Version);
#endif
		MM_ASSERT(Iter);

		RemoveNode(Iter.Item.Node, Iter.Item.BucketIndex);

		--Size;

#if MM_DEBUG
		Version++;
#endif
	}

	MM_FORCEINLINE void Clear()
	{
		for (uint32 i = 0; i < Capacity; ++i)
		{
			Node* IterNode = Buckets[i];

			while (IterNode)
			{
				Node* NextNode = IterNode->Next;

				mm::Delete(MemHandle, IterNode);

				IterNode = NextNode;
			}

			Buckets[i] = nullptr;
		}

		Size = 0;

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
		return not Size;
	}

	TValueType& operator [](const TKeyType& InKey)
	{
		return FindOrAdd(InKey);
	}

private:
	Node* FindNode(const TKeyType& InKey, uint32& OutBucketIndex) const
	{
		if (not Capacity)
		{
			return nullptr;
		}

		OutBucketIndex = HashMapGetHash<TKeyType>(InKey) % Capacity;

		Node* IterNode = Buckets[OutBucketIndex];

		while (IterNode)
		{
			if (HashMapEquals<TKeyType>(InKey, IterNode->Pair.Key))
			{
				return IterNode;
			}

			IterNode = IterNode->Next;
		}

		return nullptr;
	}

	Node* FindNode(const TKeyType& InKey) const
	{
		uint32 BucketIndex;

		return FindNode(InKey, BucketIndex);
	}

	void RemoveNode(Node* InNode, uint32 InBucketIndex)
	{
		Node* IterNode = Buckets[InBucketIndex];

		if (IterNode == InNode)
		{
			Buckets[InBucketIndex] = IterNode->Next;
		}
		else
		{
			while (IterNode)
			{
				if (IterNode->Next == InNode)
				{
					IterNode->Next = InNode->Next;

					break;
				}

				IterNode = IterNode->Next;
			}

			MM_ASSERT(IterNode);
		}

		mm::Delete(MemHandle, InNode);
	}

	NodeInfo GetFirst()
	{
		if (Size)
		{
			for (uint32 i = 0; i < Capacity; ++i)
			{
				if (Node* Node = Buckets[i])
				{
					return { i, Node };
				}
			}
		}

		return NodeInfo(Capacity, nullptr);
	}

	NodeInfo GetLast()
	{
		if (Size)
		{
			for (int32 i = Capacity - 1; i >= 0; --i)
			{
				if (Node* Node = Buckets[i])
				{
					while (Node->Next)
					{
						Node = Node->Next;
					}

					return NodeInfo(i, Node);
				}
			}
		}

		return NodeInfo(Capacity, nullptr);
	}

	NodeInfo GetNext(const NodeInfo& InNodeInfo) const
	{
		NodeInfo NextNodeInfo = InNodeInfo;

		NextNodeInfo.Node = NextNodeInfo.Node->Next;

		while (not NextNodeInfo.Node)
		{
			NextNodeInfo.BucketIndex++;

			if (NextNodeInfo.BucketIndex >= Capacity)
			{
				return NodeInfo(Capacity, nullptr);
			}

			NextNodeInfo.Node = Buckets[NextNodeInfo.BucketIndex];
		}

		return NextNodeInfo;
	}

private:
	Node** Buckets = nullptr;
	uint32 Size = 0;
	uint32 Capacity = 0;
	mm::MemHandle MemHandle;
#if MM_DEBUG
	uint32 Version = 0;
#endif
};

MM_NAMESPACE_END()
