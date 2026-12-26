#include "SelectorNode.h"

ai::SelectorNode::SelectorNode(const char* InName, uint32 InChildCount, mm::MemHandle InMemHandle)
	: ai::CompositeNode(InName, InChildCount, InMemHandle)
{
}

ai::SelectorNode::~SelectorNode()
{
}

bool ai::SelectorNode::CheckCondition(const ai::Blackboard& InBlackboard)
{
	return true;
}

bool ai::SelectorNode::Execute(ai::Blackboard& InBlackboard)
{
	bool bActive = false;

	for (ai::BehaviorNode* ChildNode : ChildNodes)
	{
		if (ChildNode)
		{
			if (not bActive and ChildNode->CheckCondition(InBlackboard))
			{
				bool bNodeActive = ChildNode->Execute(InBlackboard);

				ChildNode->SetActive(InBlackboard, bNodeActive);

				bActive |= bNodeActive;
			}
			else
			{
				ChildNode->SetActiveNotifyChildren(InBlackboard, false);
			}
		}
	}

	return bActive;
}
