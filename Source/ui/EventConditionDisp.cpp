#include "EventConditionDisp.h"

#include "ObjPluginDisp.h"

ui::EventConditionDisp* ui::EventConditionDisp::Create(uint32 InId, uint32 InIndex, ui::ObjPluginDisp* InPlugin)
{
	return mm::New<ui::EventConditionDisp>(MM_TAG_ALLOC(ui::Mem_Proc), ui::Mem_Proc, InId, InIndex, InPlugin);
}

ui::EventConditionDisp::EventConditionDisp(mm::MemHandle InMemHandle, uint32 InId, uint32 InIndex, ui::ObjPluginDisp* InPlugin)
	: ui::EventCondition(InMemHandle, InId, InIndex)
{
	Plugin = InPlugin;
	bCachedDisp = not InPlugin->IsDisp();
}

ui::EventConditionDisp::~EventConditionDisp()
{
}

ui::EventConditionResult ui::EventConditionDisp::Update()
{
	bool bDisp = Plugin->IsDisp();

	if (bDisp == bCachedDisp)
	{
		return ui::EventConditionResult_None;
	}

	bCachedDisp = bDisp;

	if (bDisp)
	{
		return ui::EventConditionResult_DispOn;
	}
	else
	{
		return ui::EventConditionResult_DispOff;
	}
}
