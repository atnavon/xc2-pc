#pragma once

#include "gf.h"

#include "GfPcAiTaskField.h"

MM_NAMESPACE(gf)

class GfPcAiTaskFieldFollowMainPc : public GfPcAiTaskField<true, true, false>
{
public:
	MM_RTTI_CHILD(GfPcAiTaskFieldFollowMainPc, ai::TaskNode);

	explicit GfPcAiTaskFieldFollowMainPc(const char* InName);
	virtual ~GfPcAiTaskFieldFollowMainPc() override;
	virtual bool TestCondition(const GfPcAiBlackboardField& InBlackboard) override;
	virtual void Update(GfPcAiBlackboardField& InBlackboard) override;
	virtual void OnChangeActive(GfPcAiBlackboardField& InBlackboard, bool bInActive) override;
	virtual void OnSetup(GfPcAiBlackboardField& InBlackboard) override;

private:
	float AdjustElapsed = 0.0f;
	bool bAdjust = false;
};

MM_NAMESPACE_END()
