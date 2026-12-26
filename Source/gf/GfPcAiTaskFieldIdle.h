#pragma once

#include "gf.h"

#include "GfPcAiTaskField.h"

MM_NAMESPACE(gf)

class GfPcAiTaskFieldIdle : public GfPcAiTaskField<false, false, false>
{
public:
	MM_RTTI_CHILD(GfPcAiTaskFieldIdle, ai::TaskNode);

	explicit GfPcAiTaskFieldIdle(const char* InName);
	virtual ~GfPcAiTaskFieldIdle() override;
	virtual void Update(GfPcAiBlackboardField& InBlackboard) override;
};

MM_NAMESPACE_END()
