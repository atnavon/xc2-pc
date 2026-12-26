#include "ControlObj.h"

#include "ControlManager.h"
#include "EventManager.h"
#include "Util.h"

ui::ControlObj::ControlObj(ui::ObjHandle InObjHandle)
	: mm::RefObj(ui::Mem_Proc)
{
	ObjHandle = InObjHandle;

	ui::ControlManager::Get().AddObj(this);
}

ui::ControlObj::~ControlObj()
{
}

void ui::ControlObj::SetupEventHandling(ui::ObjHandle InEventObjHandle, uint16 InControlId)
{
	EventObjHandle = InEventObjHandle;
	EventControlId = InControlId;
}

void ui::ControlObj::SendEvent(const ui::ObjEvent& InEvent)
{
	if (ui::EventManager* EventManager = ui::EventManager::GetPtr())
	{
		EventManager->PushObjEvent(InEvent, EventObjHandle);
	}
}

uint16 ui::ControlObj::GetEventControlId() const
{
	return EventControlId;
}

bool ui::ControlObj::IsTerm() const
{
	return GetRefCount() == 1 or not ui::Util::IsValidObj(ObjHandle);
}
