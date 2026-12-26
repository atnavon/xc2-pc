#include "ParallelNode.h"

ai::ParallelNode::ParallelNode(const char* InName, uint32 InChildCount, mm::MemHandle InMemHandle)
	: ai::CompositeNode(InName, InChildCount, InMemHandle)
{
}

ai::ParallelNode::~ParallelNode()
{
}

bool ai::ParallelNode::CheckCondition(const ai::Blackboard& InBlackboard)
{
	return true;
}

bool ai::ParallelNode::Execute(ai::Blackboard& InBlackboard)
{
	bool bActive = false;

	for (ai::BehaviorNode* ChildNode : ChildNodes)
	{
		if (ChildNode)
		{
			if (ChildNode->CheckCondition(InBlackboard))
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
