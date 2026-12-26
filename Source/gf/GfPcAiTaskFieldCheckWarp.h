#pragma once

#include "gf.h"

#include "GfPcAiTaskField.h"

MM_NAMESPACE(gf)

class GfPcAiTaskFieldCheckWarp : public GfPcAiTaskField<true, false, false>
{
public:
	MM_RTTI_CHILD(GfPcAiTaskFieldCheckWarp, ai::TaskNode);

	explicit GfPcAiTaskFieldCheckWarp(const char* InName);
	virtual ~GfPcAiTaskFieldCheckWarp() override;
	virtual bool TestCondition(const GfPcAiBlackboardField& InBlackboard) override;
	virtual void Update(GfPcAiBlackboardField& InBlackboard) override;
	virtual void OnChangeActive(GfPcAiBlackboardField& InBlackboard, bool bInActive) override;

private:
	float StuckElapsed = 0.0f;
};

MM_NAMESPACE_END()
