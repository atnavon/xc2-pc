#pragma once

#include "ai.h"

#include "DecoratorNode.h"

MM_NAMESPACE(ai)

class RootNode : public ai::DecoratorNode
{
public:
	MM_RTTI_CHILD(ai::RootNode, ai::DecoratorNode);

	RootNode();
	virtual ~RootNode() override;
};

MM_NAMESPACE_END()
