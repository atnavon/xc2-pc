#pragma once

#include "ai.h"

#include "BehaviorNode.h"

MM_NAMESPACE(ai)

class TaskNode : public ai::BehaviorNode
{
public:
	MM_RTTI_CHILD(ai::TaskNode, ai::BehaviorNode);

	explicit TaskNode(const char* InName);
	virtual ~TaskNode() override;
};

MM_NAMESPACE_END()
