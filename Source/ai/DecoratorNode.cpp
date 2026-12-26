#include "DecoratorNode.h"

ai::DecoratorNode::DecoratorNode(const char* InName)
	: ai::BehaviorNode(InName)
{
}

ai::DecoratorNode::~DecoratorNode()
{
}

bool ai::DecoratorNode::Execute(ai::Blackboard& InBlackboard)
{
	bool bActive = false;

	if (ChildNode->CheckCondition(InBlackboard))
	{
		bActive = ChildNode->Execute(InBlackboard);

		ChildNode->SetActive(InBlackboard, bActive);
	}
	else
	{
		ChildNode->SetActiveNotifyChildren(InBlackboard, false);
	}

	return bActive;
}

void ai::DecoratorNode::SetActiveNotifyChildren(ai::Blackboard& InBlackboard, bool bInActive)
{
	SetActive(InBlackboard, bInActive);

	MM_ASSERT(ChildNode);

	ChildNode->SetActiveNotifyChildren(InBlackboard, bInActive);
}

void ai::DecoratorNode::AttachChild(ai::BehaviorNode* InNode)
{
	MM_ASSERT(not ChildNode);

	ChildNode = InNode;
}

void ai::DecoratorNode::DetachChild()
{
	ChildNode = nullptr;
}

ai::BehaviorNode* ai::DecoratorNode::GetChildNode() const
{
	return ChildNode;
}
