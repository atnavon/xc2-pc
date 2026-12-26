#pragma once

#include "ui.h"

#include "EventCondition.h"

MM_NAMESPACE(ui)

class EventConditionPosition : public ui::EventCondition
{
public:
	MM_RTTI_CHILD(ui::EventConditionPosition, ui::EventCondition);

	static ui::EventConditionPosition* Create(uint32 InId, uint32 InIndex, ui::ObjPluginPosition* InPlugin);

	explicit EventConditionPosition(mm::MemHandle InMemHandle, uint32 InId, uint32 InIndex, ui::ObjPluginPosition* InPlugin);
	virtual ~EventConditionPosition() override;
	virtual ui::EventConditionResult Update() override;

private:
	ui::ObjPluginPosition* Plugin = nullptr;
	bool bCachedScreenAdjusting = false;
};

MM_NAMESPACE_END()
