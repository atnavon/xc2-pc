#pragma once

#include "ui.h"

#include "EventCondition.h"

MM_NAMESPACE(ui)

class EventConditionDisp : public ui::EventCondition
{
public:
	MM_RTTI_CHILD(ui::EventConditionDisp, ui::EventCondition);

	static ui::EventConditionDisp* Create(uint32 InId, uint32 InIndex, ui::ObjPluginDisp* InPlugin);

	explicit EventConditionDisp(mm::MemHandle InMemHandle, uint32 InId, uint32 InIndex, ui::ObjPluginDisp* InPlugin);
	virtual ~EventConditionDisp() override;
	virtual ui::EventConditionResult Update() override;

private:
	ui::ObjPluginDisp* Plugin = nullptr;
	bool bCachedDisp = false;
};

MM_NAMESPACE_END()
