#include "ObjEventListener.h"

#include "Obj.h"
#include "Util.h"

ui::ObjEventListener::ObjEventListener(mm::MemHandle InMemHandle)
	: mm::RefObj(InMemHandle)
{
}

void ui::ObjEventListener::ReceiveEvent(const ui::ObjEvent& InEvent, ui::ObjHandle InObjHandle)
{
	switch (InEvent.Type)
	{
		case ui::ObjEvent_Terminate::EventType:
		{
			ui::Util::GetObj(InObjHandle)->SetTerm();

			break;
		}
	}
}
