#include "SequenceNode.h"

ai::SequenceNode::SequenceNode(const char* InName, uint32 InChildCount, mm::MemHandle InMemHandle)
	: ai::CompositeNode(InName, InChildCount, InMemHandle)
{
}

ai::SequenceNode::~SequenceNode()
{
}

bool ai::SequenceNode::CheckCondition(const ai::Blackboard& InBlackboard)
{
	return true;
}

bool ai::SequenceNode::Execute(ai::Blackboard& InBlackboard)
{
	bool bActive = true;

	for (ai::BehaviorNode* ChildNode : ChildNodes)
	{
		if (ChildNode)
		{
			if (bActive and ChildNode->CheckCondition(InBlackboard))
			{
				bool bNodeActive = ChildNode->Execute(InBlackboard);

				ChildNode->SetActive(InBlackboard, bNodeActive);

				bActive &= bNodeActive;
			}
			else
			{
				ChildNode->SetActiveNotifyChildren(InBlackboard, false);

				bActive = false;
			}
		}
	}

	return bActive;
}
