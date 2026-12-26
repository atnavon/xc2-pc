#pragma once

#include "gf.h"

#include "GfPcAiTaskField.h"

MM_NAMESPACE(gf)

class GfPcAiTaskFieldCheckWarpWaterDead : public GfPcAiTaskField<true, true, false>
{
public:
	MM_RTTI_CHILD(GfPcAiTaskFieldCheckWarpWaterDead, ai::TaskNode);

	explicit GfPcAiTaskFieldCheckWarpWaterDead(const char* InName);
	virtual ~GfPcAiTaskFieldCheckWarpWaterDead() override;
	virtual bool TestCondition(const GfPcAiBlackboardField& InBlackboard) override;
	virtual void Update(GfPcAiBlackboardField& InBlackboard) override;
	virtual void OnChangeActive(GfPcAiBlackboardField& InBlackboard, bool bInActive) override;

private:
	float Elapsed = 0.0f;
};

MM_NAMESPACE_END()
