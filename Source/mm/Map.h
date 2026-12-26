#pragma once

#include "mm.h"

#include "Pair.h"

MM_NAMESPACE(mm)

template <typename TType>
int32 MapComparator(const TType& InItem1, const TType& InItem2)
{
	if (InItem1 < InItem2)
	{
		return -1;
	}
	else if (InItem1 > InItem2)
	{
		return 1;
	}
	else
	{
		return 0;
	}
}

template <>
inline int32 MapComparator<const char*>(const char* const& InItem1, const char* const& InItem2)
{
	return strcmp(InItem1, InItem2);
}

MM_FORWARD_TEMPLATE template <typename TKeyType, typename TValueType>
class Map : public mm::NoCopy
{
	static constexpr uint8 RED = 1;
	static constexpr uint8 BLACK = 0;

	struct Node
	{
		Pair<TKeyType, TValueType> Pair;
		uint8 Color;
		Node* Parent;
		Node* Left;
		Node* Right;
	};

	template <bool TConst>
	class Iterator
	{
	public:
		using MapType = T_Cond<TConst, const Map, Map>;
		using ValueType = T_Cond<TConst, const TValueType, TValueType>;
		using ItemType = T_Cond<TConst, const Pair<TKeyType, TValueType>, Pair<TKeyType, TValueType>>;
		using NodeType = Node;

		explicit Iterator(MapType& InMap, Node* InNode)
			: Owner(InMap)
			, Node(InNode)
#if MM_DEBUG
			, Version(InMap.Version)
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

			if (bDeleted)
			{
				bDeleted = false;
			}
			else
			{
				Node = Owner.GetNext(Node);
			}
		}

		MM_FORCEINLINE ItemType& operator *()
		{
#if MM_DEBUG
			MM_ASSERT(Version == Owner.Version);
#endif

			return Node->Pair;
		}

		MM_FORCEINLINE explicit operator bool() const
		{
#if MM_DEBUG
			MM_ASSERT(Version == Owner.Version);
#endif

			return Node != &Owner.Anchor;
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
			NodeType* NextNode = Owner.GetNext(Node);

			Owner.Remove(*this);
			Node = NextNode;
			bDeleted = true;

#if MM_DEBUG
			Version = Owner.Version;
#endif
		}

	private:
		MapType& Owner;
		NodeType* Node;
		bool bDeleted = false;
#if MM_DEBUG
		uint32 Version;
#endif

		friend class Map;
	};

public:
	Map()
	{
		Anchor.Color = RED;
		Anchor.Left = &Anchor;
		Anchor.Right = &Anchor;
		Anchor.Parent = nullptr;
	}

	~Map()
	{
		Finalize();
	}

	MM_COLLECTION_ITER_BOILERPLATE(Anchor.Left, Anchor.Right, &Anchor)

	void Initialize(mm::MemHandle InMemHandle)
	{
		if (MemHandle == InMemHandle)
		{
			Clear();

			return;
		}

		Finalize();

		Size = 0;
		MemHandle = InMemHandle;

#if MM_DEBUG
		Version++;
#endif
	}

	void Finalize()
	{
		Clear();

		MemHandle = nullptr;
		Size = 0;

#if MM_DEBUG
		Version++;
#endif
	}

	TValueType& FindOrAdd(const TKeyType& InKey, bool* bFound = nullptr)
	{
		Node* ParentNode = &Anchor;
		Node* IterNode = Anchor.Parent;
		bool bLeft = true;

		while (IterNode)
		{
			ParentNode = IterNode;

			int32 Cmp = MapComparator<TKeyType>(InKey, IterNode->Pair.Key);

			if (Cmp < 0)
			{
				IterNode = IterNode->Left;
				bLeft = true;
			}
			else if (Cmp > 0)
			{
				IterNode = IterNode->Right;
				bLeft = false;
			}
			else
			{
				if (bFound)
				{
					*bFound = true;
				}

				return IterNode->Pair.Value;
			}
		}

		Node* NewNode = mm::New<Node>(MM_TAG_ALLOC(MemHandle));
		NewNode->Pair.Key = InKey;
		NewNode->Pair.Value = TValueType();

		InsertNode(NewNode, ParentNode, bLeft);

		Size++;

#if MM_DEBUG
		Version++;
#endif

		if (bFound)
		{
			*bFound = false;
		}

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
		Node* Node = FindNode(InKey);

		if (not Node)
		{
			return false;
		}

		RemoveNode(Node);

		--Size;

#if MM_DEBUG
		Version++;
#endif

		return true;
	}

	bool Remove(const TKeyType& InKey, TValueType& OutValue)
	{
		Node* Node = FindNode(InKey);

		if (not Node)
		{
			return false;
		}

		OutValue = Node->Pair.Value;

		RemoveNode(Node);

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

		RemoveNode(Iter.Node);

		--Size;

#if MM_DEBUG
		Version++;
#endif
	}

	MM_FORCEINLINE void Clear()
	{
		Delete(Anchor.Parent);

		Anchor.Color = RED;
		Anchor.Left = &Anchor;
		Anchor.Right = &Anchor;
		Anchor.Parent = nullptr;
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
	void InsertNode(Node* InNode, Node* InParent, bool bInLeft)
	{
		InNode->Parent = InParent;
		InNode->Right = nullptr;
		InNode->Left = nullptr;
		InNode->Color = RED;

		if (bInLeft)
		{
			InParent->Left = InNode;

			if (InParent == &Anchor)
			{
				Anchor.Parent = InNode;
				Anchor.Right = InNode;
			}
			else if (InParent == Anchor.Left)
			{
				Anchor.Left = InNode;
			}
		}
		else
		{
			InParent->Right = InNode;

			if (InParent == Anchor.Right)
			{
				Anchor.Right = InNode;
			}
		}

		while ((InNode != Anchor.Parent) and (InNode->Parent->Color == RED))
		{
			Node* ParentParent = InNode->Parent->Parent;

			if (InNode->Parent == ParentParent->Left)
			{
				Node* Temp = ParentParent->Right;

				if (Temp and (Temp->Color == RED))
				{
					InNode->Parent->Color = BLACK;
					Temp->Color = BLACK;
					ParentParent->Color = RED;
					InNode = ParentParent;
				}
				else
				{
					if (InNode->Parent and InNode == InNode->Parent->Right)
					{
						InNode = InNode->Parent;
						RotateLeft(InNode);
					}

					InNode->Parent->Color = BLACK;
					ParentParent->Color = RED;
					RotateRight(ParentParent);
				}
			}
			else
			{
				Node* Temp = ParentParent->Left;

				if (Temp and (Temp->Color == RED))
				{
					InNode->Parent->Color = BLACK;
					Temp->Color = BLACK;
					ParentParent->Color = RED;
					InNode = ParentParent;
				}
				else
				{
					if (InNode->Parent and InNode == InNode->Parent->Left)
					{
						InNode = InNode->Parent;
						RotateRight(InNode);
					}

					InNode->Parent->Color = BLACK;
					ParentParent->Color = RED;
					RotateLeft(ParentParent);
				}
			}
		}

		Anchor.Parent->Color = BLACK;
	}

	void RemoveNode(Node* InNode)
	{
		Node* Successor = InNode;
		Node* Child = nullptr;
		Node* ChildParent = nullptr;

		if (not Successor->Left)
		{
			Child = Successor->Right;
		}
		else if (not Successor->Right)
		{
			Child = Successor->Left;
		}
		else
		{
			Successor = Successor->Right;

			while (Successor->Left)
			{
				Successor = Successor->Left;
			}

			Child = Successor->Right;
		}

		if (Successor == InNode)
		{
			ChildParent = Successor->Parent;

			if (Child)
			{
				Child->Parent = Successor->Parent;
			}

			if (InNode == Anchor.Parent)
			{
				Anchor.Parent = Child;
			}
			else
			{
				if (InNode == InNode->Parent->Left)
				{
					InNode->Parent->Left = Child;
				}
				else
				{
					InNode->Parent->Right = Child;
				}
			}

			if (InNode == Anchor.Left)
			{
				if (InNode->Right and Child)
				{
					Anchor.Left = GetMin(Child);
				}
				else
				{
					Anchor.Left = InNode->Parent;
				}
			}

			if (InNode == Anchor.Right)
			{
				if (InNode->Left and Child)
				{
					Anchor.Right = GetMax(Child);
				}
				else
				{
					Anchor.Right = InNode->Parent;
				}
			}
		}
		else
		{
			InNode->Left->Parent = Successor;
			Successor->Left = InNode->Left;

			if (Successor == InNode->Right)
			{
				ChildParent = Successor;
			}
			else
			{
				ChildParent = Successor->Parent;

				if (Child)
				{
					Child->Parent = ChildParent;
				}

				ChildParent->Left = Child;

				Successor->Right = InNode->Right;
				InNode->Right->Parent = Successor;
			}

			if (InNode == Anchor.Parent)
			{
				Anchor.Parent = Successor;
			}
			else if (InNode == InNode->Parent->Left)
			{
				InNode->Parent->Left = Successor;
			}
			else
			{
				InNode->Parent->Right = Successor;
			}

			Successor->Parent = InNode->Parent;

			mm::Swap(Successor->Color, InNode->Color);
		}

		if (InNode->Color == BLACK)
		{
			while ((Child != Anchor.Parent) and (not Child or (Child->Color == BLACK)))
			{
				if (Child == ChildParent->Left)
				{
					Node* InNodeTemp = ChildParent->Right;

					if (InNodeTemp->Color == RED)
					{
						InNodeTemp->Color = BLACK;
						ChildParent->Color = RED;
						RotateLeft(ChildParent);
						InNodeTemp = ChildParent->Right;
					}

					if ((not InNodeTemp->Left or (InNodeTemp->Left->Color == BLACK)) and (not InNodeTemp->Right or (InNodeTemp->Right->Color == BLACK)))
					{
						InNodeTemp->Color = RED;
						Child = ChildParent;
						ChildParent = ChildParent->Parent;
					}
					else
					{
						if (not InNodeTemp->Right or (InNodeTemp->Right->Color == BLACK))
						{
							InNodeTemp->Left->Color = BLACK;
							InNodeTemp->Color = RED;
							RotateRight(InNodeTemp);
							InNodeTemp = ChildParent->Right;
						}

						InNodeTemp->Color = ChildParent->Color;
						ChildParent->Color = BLACK;

						if (InNodeTemp->Right)
						{
							InNodeTemp->Right->Color = BLACK;
						}

						RotateLeft(ChildParent);

						break;
					}
				}
				else
				{
					Node* InNodeTemp = ChildParent->Left;

					if (InNodeTemp->Color == RED)
					{
						InNodeTemp->Color = BLACK;
						ChildParent->Color = RED;

						RotateRight(ChildParent);
						InNodeTemp = ChildParent->Left;
					}

					if ((not InNodeTemp->Right or (InNodeTemp->Right->Color == BLACK)) and (not InNodeTemp->Left or (InNodeTemp->Left->Color == BLACK)))
					{
						InNodeTemp->Color = RED;
						Child = ChildParent;
						ChildParent = ChildParent->Parent;
					}
					else
					{
						if (not InNodeTemp->Left or (InNodeTemp->Left->Color == BLACK))
						{
							InNodeTemp->Right->Color = BLACK;
							InNodeTemp->Color = RED;

							RotateLeft(InNodeTemp);
							InNodeTemp = ChildParent->Left;
						}

						InNodeTemp->Color = ChildParent->Color;
						ChildParent->Color = BLACK;

						if (InNodeTemp->Left)
						{
							InNodeTemp->Left->Color = BLACK;
						}

						RotateRight(ChildParent);

						break;
					}
				}
			}

			if (Child)
			{
				Child->Color = BLACK;
			}
		}

		mm::Delete(MemHandle, InNode);
	}

	Node* FindNode(const TKeyType& InKey) const
	{
		Node* Temp = Anchor.Parent;

		while (Temp)
		{
			int32 Cmp = MapComparator<TKeyType>(InKey, Temp->Pair.Key);

			if (Cmp < 0)
			{
				Temp = Temp->Left;
			}
			else if (Cmp > 0)
			{
				Temp = Temp->Right;
			}
			else
			{
				return Temp;
			}
		}

		return nullptr;
	}

	void RotateLeft(Node* InNode)
	{
		Node* Temp = InNode->Right;

		InNode->Right = Temp->Left;

		if (Temp->Left)
		{
			Temp->Left->Parent = InNode;
		}

		Temp->Parent = InNode->Parent;

		if (InNode == Anchor.Parent)
		{
			Anchor.Parent = Temp;
		}
		else if (InNode == InNode->Parent->Left)
		{
			InNode->Parent->Left = Temp;
		}
		else
		{
			InNode->Parent->Right = Temp;
		}

		Temp->Left = InNode;
		InNode->Parent = Temp;
	}

	void RotateRight(Node* InNode)
	{
		Node* Temp = InNode->Left;

		InNode->Left = Temp->Right;

		if (Temp->Right)
		{
			Temp->Right->Parent = InNode;
		}

		Temp->Parent = InNode->Parent;

		if (InNode == Anchor.Parent)
		{
			Anchor.Parent = Temp;
		}
		else if (InNode == InNode->Parent->Right)
		{
			InNode->Parent->Right = Temp;
		}
		else
		{
			InNode->Parent->Left = Temp;
		}

		Temp->Right = InNode;
		InNode->Parent = Temp;
	}

	Node* GetFirst() const
	{
		return Anchor.Left;
	}

	Node* GetLast() const
	{
		return Anchor.Right;
	}

	Node* GetMin(Node* InNode) const
	{
		while (InNode->Left)
		{
			InNode = InNode->Left;
		}

		return InNode;
	}

	Node* GetMax(Node* InNode) const
	{
		while (InNode->Right)
		{
			InNode = InNode->Right;
		}

		return InNode;
	}

	Node* GetPrev(Node* InNode) const
	{
		if ((InNode->Parent->Parent == InNode) and (InNode->Color == RED))
		{
			return InNode->Right;
		}
		else if (InNode->Left)
		{
			Node* Temp = InNode->Left;

			while (Temp->Right)
			{
				Temp = Temp->Right;
			}

			return Temp;
		}

		Node* Temp = InNode->Parent;

		while (InNode == Temp->Left)
		{
			InNode = Temp;
			Temp = Temp->Parent;
		}

		return Temp;
	}

	Node* GetNext(Node* InNode) const
	{
		if (InNode->Right)
		{
			InNode = InNode->Right;

			while (InNode->Left)
			{
				InNode = InNode->Left;
			}
		}
		else
		{
			Node* Temp = InNode->Parent;

			while (InNode == Temp->Right)
			{
				InNode = Temp;
				Temp = Temp->Parent;
			}

			if (InNode->Right != Temp)
			{
				InNode = Temp;
			}
		}

		return InNode;
	}

	void Delete(Node* InNode)
	{
		if (not InNode)
		{
			return;
		}

		Delete(InNode->Left);
		Delete(InNode->Right);

		mm::Delete(MemHandle, InNode);
	}

private:
	Node Anchor;
	uint32 Size = 0;
	mm::MemHandle MemHandle;
#if MM_DEBUG
	uint32 Version = 0;
#endif
};

MM_NAMESPACE_END()
