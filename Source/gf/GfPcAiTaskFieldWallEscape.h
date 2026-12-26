#pragma once

#include "gf.h"

#include "GfPcAiTaskField.h"

MM_NAMESPACE(gf)

class GfPcAiTaskFieldWallEscape : public GfPcAiTaskField<false, false, false>
{
public:
	MM_RTTI_CHILD(GfPcAiTaskFieldWallEscape, ai::TaskNode);

	explicit GfPcAiTaskFieldWallEscape(const char* InName);
	virtual ~GfPcAiTaskFieldWallEscape() override;
	virtual bool TestCondition(const GfPcAiBlackboardField& InBlackboard) override;
	virtual void Update(GfPcAiBlackboardField& InBlackboard) override;

private:
	mm::Vec3 PushVector = mm::Vec3::Zero;
};

MM_NAMESPACE_END()
