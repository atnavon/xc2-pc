#include "CompositeNode.h"

#include "mm/Vector.h"

ai::CompositeNode::CompositeNode(const char* InName, uint32 InChildCount, mm::MemHandle InMemHandle)
	: ai::BehaviorNode(InName)
{
	ChildNodes.Initialize(InMemHandle);
	ChildNodes.Resize(InChildCount);
}

ai::CompositeNode::~CompositeNode()
{
}

void ai::CompositeNode::SetActiveNotifyChildren(ai::Blackboard& InBlackboard, bool bInActive)
{
	SetActive(InBlackboard, bInActive);

	for (ai::BehaviorNode* ChildNode : ChildNodes)
	{
		if (ChildNode)
		{
			ChildNode->SetActiveNotifyChildren(InBlackboard, bInActive);
		}
	}
}

void ai::CompositeNode::AttachChild(uint32 InIndex, ai::BehaviorNode* InNode)
{
	MM_ASSERT(InIndex < ChildNodes.GetSize());
	MM_ASSERT(not ChildNodes[InIndex]);

	ChildNodes[InIndex] = InNode;
}

void ai::CompositeNode::DetachChild(uint32 InIndex)
{
	MM_ASSERT(InIndex < ChildNodes.GetSize());

	ChildNodes[InIndex] = nullptr;
}

ai::BehaviorNode* ai::CompositeNode::GetChildNode(uint32 InIndex) const
{
	MM_ASSERT(InIndex < ChildNodes.GetSize());

	return ChildNodes[InIndex];
}

uint32 ai::CompositeNode::GetChildCount() const
{
	return ChildNodes.GetSize();
}
