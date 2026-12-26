#pragma once

#include "ai.h"

#include "CompositeNode.h"

MM_NAMESPACE(ai)

class ParallelNode : public ai::CompositeNode
{
public:
	MM_RTTI_CHILD(ai::ParallelNode, ai::CompositeNode);

	explicit ParallelNode(const char* InName, uint32 InChildCount, mm::MemHandle InMemHandle);
	virtual ~ParallelNode() override;
	virtual bool CheckCondition(const ai::Blackboard& InBlackboard) override;
	virtual bool Execute(ai::Blackboard& InBlackboard) override;
};

MM_NAMESPACE_END()
