#pragma once

#include "ai.h"

#include "RootNode.h"

#include "mm/FixedVector.h"
#include "mm/Vector.h"

MM_NAMESPACE(ai)

struct BehaviorNodeInfo
{
	const char* Name = nullptr;
	bool bActive = false;
	mm::FixedVector<ai::BehaviorNodeInfo> ChildNodes;
};

class BehaviorTree : public mm::NoCopy
{
public:
	BehaviorTree();
	~BehaviorTree();
	void BeginSetup(uint32 InNodeCount, mm::MemHandle InMemHandle);
	void EndSetup();
	void Cleanup();
	void Execute();
	void Query(mm::MemHandle InMemHandle, ai::BehaviorNodeInfo& InNodeInfo) const;
	void Query(ai::BehaviorNode* InNode, mm::MemHandle InMemHandle, ai::BehaviorNodeInfo& InNodeInfo) const;
	void AttachRoot(uint32 InIndex);
	void AttachComposite(uint32 InCompositeIndex, uint32 InIndex, uint32 InAttachIndex);
	void AttachDecorator(uint32 InDecoratorIndex, uint32 InIndex);
	void SetBlackboard(ai::Blackboard* InBlackboard);
	ai::Blackboard& GetBlackboard();

	template <typename TType>
	void CreateBlackboard()
	{
		SetBlackboard(mm::New<TType>(MM_TAG_ALLOC(MemHandle)));
	}

	template <typename TType>
	void CreateComposite(uint32 InIndex, const char* InName, uint32 InChildCount)
	{
		MM_ASSERT(bSetup);
		MM_ASSERT(InIndex < Nodes.GetSize());
		MM_ASSERT(not Nodes[InIndex]);

		TType* Node = mm::New<TType>(MM_TAG_ALLOC(MemHandle), InName, InChildCount, MemHandle);

		Nodes[InIndex] = Node;

		Node->Setup(GetBlackboard());
	}

	template <typename TType>
	void CreateDecorator(uint32 InIndex, const char* InName)
	{
		MM_ASSERT(bSetup);
		MM_ASSERT(InIndex < Nodes.GetSize());
		MM_ASSERT(not Nodes[InIndex]);

		TType* Node = mm::New<TType>(MM_TAG_ALLOC(MemHandle), InName);

		Nodes[InIndex] = Node;

		Node->Setup(GetBlackboard());
	}

	template <typename TType>
	void CreateTask(uint32 InIndex, const char* InName)
	{
		MM_ASSERT(bSetup);
		MM_ASSERT(InIndex < Nodes.GetSize());
		MM_ASSERT(not Nodes[InIndex]);

		TType* Node = mm::New<TType>(MM_TAG_ALLOC(MemHandle), InName);

		Nodes[InIndex] = Node;

		Node->Setup(GetBlackboard());
	}

private:
	mm::MemHandle MemHandle;
	ai::RootNode RootNode;
	ai::Blackboard* Blackboard = nullptr;
	mm::Vector<ai::BehaviorNode*> Nodes;
	bool bSetup = false;
};

MM_NAMESPACE_END()
