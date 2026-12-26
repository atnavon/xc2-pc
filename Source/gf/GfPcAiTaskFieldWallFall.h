#pragma once

#include "gf.h"

#include "GfPcAiTaskField.h"

MM_NAMESPACE(gf)

class GfPcAiTaskFieldWallFall : public GfPcAiTaskField<true, true, false>
{
public:
	MM_RTTI_CHILD(GfPcAiTaskFieldWallFall, ai::TaskNode);

	explicit GfPcAiTaskFieldWallFall(const char* InName);
	virtual ~GfPcAiTaskFieldWallFall() override;
	virtual bool TestCondition(const GfPcAiBlackboardField& InBlackboard) override;
	virtual void Update(GfPcAiBlackboardField& InBlackboard) override;
	virtual void OnChangeActive(GfPcAiBlackboardField& InBlackboard, bool bInActive) override;
	virtual void OnSetup(GfPcAiBlackboardField& InBlackboard) override;

private:
	float Elapsed = 0.0f;
};

MM_NAMESPACE_END()
