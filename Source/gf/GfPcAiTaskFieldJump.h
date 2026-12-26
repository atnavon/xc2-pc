#pragma once

#include "gf.h"

#include "GfPcAiTaskField.h"

MM_NAMESPACE(gf)

class GfPcAiTaskFieldJump : public GfPcAiTaskField<false, false, false>
{
public:
	MM_RTTI_CHILD(GfPcAiTaskFieldJump, ai::TaskNode);

	explicit GfPcAiTaskFieldJump(const char* InName);
	virtual ~GfPcAiTaskFieldJump() override;
	virtual bool TestCondition(const GfPcAiBlackboardField& InBlackboard) override;
	virtual void Update(GfPcAiBlackboardField& InBlackboard) override;
};

MM_NAMESPACE_END()
