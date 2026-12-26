#pragma once

#include "gf.h"

#include "GfPcAiTaskField.h"

MM_NAMESPACE(gf)

class GfPcAiTaskFieldWallFollow : public GfPcAiTaskField<false, false, false>
{
public:
	MM_RTTI_CHILD(GfPcAiTaskFieldWallFollow, ai::TaskNode);

	explicit GfPcAiTaskFieldWallFollow(const char* InName);
	virtual ~GfPcAiTaskFieldWallFollow() override;
	virtual bool TestCondition(const GfPcAiBlackboardField& InBlackboard) override;
	virtual void Update(GfPcAiBlackboardField& InBlackboard) override;
};

MM_NAMESPACE_END()
