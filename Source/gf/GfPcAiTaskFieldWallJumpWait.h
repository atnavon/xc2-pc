#pragma once

#include "gf.h"

#include "GfPcAiTaskField.h"

MM_NAMESPACE(gf)

class GfPcAiTaskFieldWallJumpWait : public GfPcAiTaskField<false, false, false>
{
public:
	MM_RTTI_CHILD(GfPcAiTaskFieldWallJumpWait, ai::TaskNode);

	explicit GfPcAiTaskFieldWallJumpWait(const char* InName);
	virtual ~GfPcAiTaskFieldWallJumpWait() override;
	virtual bool TestCondition(const GfPcAiBlackboardField& InBlackboard) override;
	virtual void Update(GfPcAiBlackboardField& InBlackboard) override;
};

MM_NAMESPACE_END()
