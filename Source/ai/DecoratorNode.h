#pragma once

#include "ai.h"

#include "BehaviorNode.h"

MM_NAMESPACE(ai)

class DecoratorNode : public ai::BehaviorNode
{
public:
	MM_RTTI_CHILD(ai::DecoratorNode, ai::BehaviorNode);

	explicit DecoratorNode(const char* InName);
	virtual ~DecoratorNode() override;
	virtual bool Execute(ai::Blackboard& InBlackboard) override;
	virtual void SetActiveNotifyChildren(ai::Blackboard& InBlackboard, bool bInActive) override;
	void AttachChild(ai::BehaviorNode* InNode);
	void DetachChild();
	ai::BehaviorNode* GetChildNode() const;

private:
	ai::BehaviorNode* ChildNode = nullptr;
};

MM_NAMESPACE_END()
