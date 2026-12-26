#pragma once

#include "ai.h"

#include "BehaviorNode.h"

#include "mm/Vector.h"

MM_NAMESPACE(ai)

class CompositeNode : public ai::BehaviorNode
{
public:
	MM_RTTI_CHILD(ai::CompositeNode, ai::BehaviorNode);

	explicit CompositeNode(const char* InName, uint32 InChildCount, mm::MemHandle InMemHandle);
	virtual ~CompositeNode() override;
	virtual void SetActiveNotifyChildren(ai::Blackboard& InBlackboard, bool bInActive) override;
	void AttachChild(uint32 InIndex, ai::BehaviorNode* InNode);
	void DetachChild(uint32 InIndex);
	ai::BehaviorNode* GetChildNode(uint32 InIndex) const;
	uint32 GetChildCount() const;

protected:
	mm::Vector<ai::BehaviorNode*> ChildNodes;
};

MM_NAMESPACE_END()
