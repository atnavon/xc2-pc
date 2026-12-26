#include "EventConditionPosition.h"

#include "ObjPluginPosition.h"

ui::EventConditionPosition* ui::EventConditionPosition::Create(uint32 InId, uint32 InIndex, ui::ObjPluginPosition* InPlugin)
{
	return mm::New<ui::EventConditionPosition>(MM_TAG_ALLOC(ui::Mem_Proc), ui::Mem_Proc, InId, InIndex, InPlugin);
}

ui::EventConditionPosition::EventConditionPosition(mm::MemHandle InMemHandle, uint32 InId, uint32 InIndex, ui::ObjPluginPosition* InPlugin)
	: ui::EventCondition(InMemHandle, InId, InIndex)
{
	Plugin = InPlugin;
	bCachedScreenAdjusting = not InPlugin->IsScreenAdjusting();
}

ui::EventConditionPosition::~EventConditionPosition()
{
}

ui::EventConditionResult ui::EventConditionPosition::Update()
{
	bool bScreenAdjusting = Plugin->IsScreenAdjusting();

	if (bScreenAdjusting == bCachedScreenAdjusting)
	{
		return ui::EventConditionResult_None;
	}

	bCachedScreenAdjusting = bScreenAdjusting;

	if (bScreenAdjusting)
	{
		return ui::EventConditionResult_PosScreenOut;
	}
	else
	{
		return ui::EventConditionResult_PosScreenIn;
	}
}
