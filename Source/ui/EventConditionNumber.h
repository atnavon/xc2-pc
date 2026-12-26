#pragma once

#include "ui.h"

#include "EventCondition.h"

MM_NAMESPACE(ui)

class EventConditionNumber : public ui::EventCondition
{
public:
	MM_RTTI_CHILD(ui::EventConditionNumber, ui::EventCondition);

	static ui::EventConditionNumber* Create(uint32 InId, uint32 InIndex, ui::ObjPluginNumber* InPlugin);
	static ui::EventConditionNumber* Create(uint32 InId, uint32 InIndex, ui::ObjPluginNumber* InPlugin, float InThreshold);
	static ui::EventConditionNumber* Create(uint32 InId, uint32 InIndex, ui::ObjPluginNumber* InPlugin, int32 InThresholdNumber);

	explicit EventConditionNumber(mm::MemHandle InMemHandle, uint32 InId, uint32 InIndex, ui::ObjPluginNumber* InPlugin);
	virtual ~EventConditionNumber() override;
	virtual ui::EventConditionResult Update() override;
	virtual int32 GetValue() override;

private:
	ui::ObjPluginNumber* Plugin = nullptr;
	int32 CachedNumber = 0;
	float ThresholdAlpha = 0.0f;
	bool bThreshold = false;
	bool bFirstUpdate = true;
};

MM_NAMESPACE_END()
