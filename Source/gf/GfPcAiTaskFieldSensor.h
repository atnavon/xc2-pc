#pragma once

#include "gf.h"

#include "GfPcAiTaskField.h"

MM_NAMESPACE(gf)

class GfPcAiTaskFieldSensor : public GfPcAiTaskField<true, false, false>
{
public:
	MM_RTTI_CHILD(GfPcAiTaskFieldSensor, ai::TaskNode);

	explicit GfPcAiTaskFieldSensor(const char* InName);
	virtual ~GfPcAiTaskFieldSensor() override;
	virtual void Update(GfPcAiBlackboardField& InBlackboard) override;
	virtual void OnChangeActive(GfPcAiBlackboardField& InBlackboard, bool bInActive) override;
};

MM_NAMESPACE_END()
