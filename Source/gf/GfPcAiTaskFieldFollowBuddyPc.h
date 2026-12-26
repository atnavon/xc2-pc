#pragma once

#include "gf.h"

#include "GfPcAiTaskField.h"

MM_NAMESPACE(gf)

class GfPcAiTaskFieldFollowBuddyPc : public GfPcAiTaskField<true, false, false>
{
public:
	MM_RTTI_CHILD(GfPcAiTaskFieldFollowBuddyPc, ai::TaskNode);

	explicit GfPcAiTaskFieldFollowBuddyPc(const char* InName);
	virtual ~GfPcAiTaskFieldFollowBuddyPc() override;
	virtual bool TestCondition(const GfPcAiBlackboardField& InBlackboard) override;
	virtual void Update(GfPcAiBlackboardField& InBlackboard) override;
	virtual void OnChangeActive(GfPcAiBlackboardField& InBlackboard, bool bInActive) override;
};

MM_NAMESPACE_END()
