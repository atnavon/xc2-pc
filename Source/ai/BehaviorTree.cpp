#include "BehaviorTree.h"

#include "Blackboard.h"
#include "CompositeNode.h"
#include "DecoratorNode.h"

ai::BehaviorTree::BehaviorTree()
{
}

ai::BehaviorTree::~BehaviorTree()
{
}

void ai::BehaviorTree::BeginSetup(uint32 InNodeCount, mm::MemHandle InMemHandle)
{
	MemHandle = InMemHandle;
	Nodes.Initialize(InMemHandle);
	Nodes.Resize(InNodeCount);
	bSetup = true;
}

void ai::BehaviorTree::EndSetup()
{
	bSetup = false;
}

void ai::BehaviorTree::Cleanup()
{
	for (ai::BehaviorNode* Node : Nodes)
	{
		if (Node)
		{
			Node->Cleanup(GetBlackboard());

			mm::Delete(MemHandle, Node);
		}
	}

	Nodes.Finalize();

	mm::SafeDelete(MemHandle, Blackboard);
}

void ai::BehaviorTree::Execute()
{
	MM_ASSERT(Blackboard);

	bool bActive = RootNode.Execute(*Blackboard);

	RootNode.SetActive(*Blackboard, bActive);
}

void ai::BehaviorTree::Query(mm::MemHandle InMemHandle, ai::BehaviorNodeInfo& InNodeInfo) const
{
	if (ai::BehaviorNode* Node = RootNode.GetChildNode())
	{
		Query(Node, InMemHandle, InNodeInfo);
	}
}

void ai::BehaviorTree::Query(ai::BehaviorNode* InNode, mm::MemHandle InMemHandle, ai::BehaviorNodeInfo& InNodeInfo) const
{
	InNodeInfo.Name = InNode->GetName();
	InNodeInfo.bActive = InNode->IsActive();

	if (ai::CompositeNode* CompositeNode = mm::RTTI::Cast<ai::CompositeNode>(InNode))
	{
		InNodeInfo.ChildNodes.Initialize(InMemHandle, CompositeNode->GetChildCount());
		InNodeInfo.ChildNodes.Resize(CompositeNode->GetChildCount());

		for (uint32 i = 0; i < CompositeNode->GetChildCount(); ++i)
		{
			if (ai::BehaviorNode* ChildNode = CompositeNode->GetChildNode(i))
			{
				Query(ChildNode, InMemHandle, InNodeInfo.ChildNodes[i]);
			}
		}
	}
	else if (ai::DecoratorNode* DecoratorNode = mm::RTTI::Cast<ai::DecoratorNode>(InNode))
	{
		InNodeInfo.ChildNodes.Initialize(InMemHandle, 1);
		InNodeInfo.ChildNodes.Resize(1);

		if (ai::BehaviorNode* ChildNode = DecoratorNode->GetChildNode())
		{
			Query(ChildNode, InMemHandle, InNodeInfo.ChildNodes[0]);
		}
	}
}

void ai::BehaviorTree::AttachRoot(uint32 InIndex)
{
	MM_ASSERT(InIndex < Nodes.GetSize());

	ai::BehaviorNode* Node = Nodes[InIndex];

	MM_ASSERT(Node);

	RootNode.AttachChild(Nodes[InIndex]);
}

void ai::BehaviorTree::AttachComposite(uint32 InCompositeIndex, uint32 InIndex, uint32 InAttachIndex)
{
	MM_ASSERT(InCompositeIndex < Nodes.GetSize());
	MM_ASSERT(InIndex < Nodes.GetSize());

	ai::CompositeNode* CompositeNode = mm::RTTI::Cast<ai::CompositeNode>(Nodes[InCompositeIndex]);

	MM_ASSERT(CompositeNode);

	ai::BehaviorNode* Node = Nodes[InIndex];

	MM_ASSERT(Node);

	CompositeNode->AttachChild(InAttachIndex, Nodes[InIndex]);
}

void ai::BehaviorTree::AttachDecorator(uint32 InDecoratorIndex, uint32 InIndex)
{
	MM_ASSERT(InDecoratorIndex < Nodes.GetSize());
	MM_ASSERT(InIndex < Nodes.GetSize());

	ai::DecoratorNode* DecoratorNode = mm::RTTI::Cast<ai::DecoratorNode>(Nodes[InDecoratorIndex]);

	MM_ASSERT(DecoratorNode);

	ai::BehaviorNode* Node = Nodes[InIndex];

	MM_ASSERT(Node);

	DecoratorNode->AttachChild(Nodes[InIndex]);
}

void ai::BehaviorTree::SetBlackboard(ai::Blackboard* InBlackboard)
{
	if (Blackboard != InBlackboard)
	{
		mm::SafeDelete(MemHandle, Blackboard);

		Blackboard = InBlackboard;
	}
}

ai::Blackboard& ai::BehaviorTree::GetBlackboard()
{
	MM_ASSERT(Blackboard);

	return *Blackboard;
}
