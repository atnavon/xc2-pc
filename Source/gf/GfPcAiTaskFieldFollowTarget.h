#pragma once

#include "gf.h"

#include "GfPcAiTaskField.h"

MM_NAMESPACE(gf)

class GfPcAiTaskFieldFollowTarget : public GfPcAiTaskField<false, false, false>
{
public:
	MM_RTTI_CHILD(GfPcAiTaskFieldFollowTarget, ai::TaskNode);

	explicit GfPcAiTaskFieldFollowTarget(const char* InName);
	virtual ~GfPcAiTaskFieldFollowTarget() override;
	virtual bool TestCondition(const GfPcAiBlackboardField& InBlackboard) override;
	virtual void Update(GfPcAiBlackboardField& InBlackboard) override;
};

MM_NAMESPACE_END()
