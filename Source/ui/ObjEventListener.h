#pragma once

#include "ui.h"

#include "mm/RefObj.h"

MM_NAMESPACE(ui)

UI_EVENT(ObjEvent_Initialize, 1);
UI_EVENT(ObjEvent_Terminate, 2);
UI_EVENT2(ObjEvent_ControlEnd, 3, int32, Param, ui::ObjHandle, ObjHandle);
UI_EVENT1(ObjEvent_InputConfirm, 4, int32, SelectIndex);
UI_EVENT1(ObjEvent_InputCancel, 5, int32, SelectIndex);
UI_EVENT3(ObjEvent_InputSelect, 6, int32, PrevIndex, int32, Index, bool, bForward);
UI_EVENT2(ObjEvent_InputButton, 7, int32, SelectIndex, ui::InputButtonType, Button);
UI_EVENT2(ObjEvent_InputAction, 8, int32, SelectIndex, ui::InputActionType, Action);
UI_EVENT1(ObjEvent_InputLimit, 9, ui::InputLimitType, LimitType);
UI_EVENT3(ObjEvent_InputPointer, 10, mm::Vec2i16, Position, bool, bSnap, float, RegionScale);
UI_EVENT2(ObjEvent_Timer, 11, uint16, Tag, uint32, RepeatCount);
UI_EVENT1(ObjEvent_AnimationEnd, 12, int32, Param);
UI_EVENT4(ObjEvent_Condition, 13, ui::EventConditionResult, Result, uint32, Id, uint32, Index, int32, Value);

struct ObjEvent : ui::EventBase
{
	uint8 Buffer[40];

	ObjEvent()
	{
	}

	template <C_Derived<ui::EventBase> TType>
	ObjEvent(const TType& InEvent)
	{
		static_assert(sizeof(TType) <= sizeof(ui::ObjEvent));

		mm::Mem::Copy(this, &InEvent, mm::Math::Min(sizeof(TType), sizeof(ui::ObjEvent)));
	}

	template <C_Derived<ui::EventBase> TType>
	const TType& As() const
	{
		static_assert(sizeof(TType) <= sizeof(ui::ObjEvent));
		MM_ASSERT(Type == TType::EventType);

		return *mm::PtrCast<TType>(this);
	}
};

class ObjEventListener : public mm::RefObj
{
public:
	explicit ObjEventListener(mm::MemHandle InMemHandle);
	virtual void ReceiveEvent(const ui::ObjEvent& InEvent, ui::ObjHandle InObjHandle);
};

MM_NAMESPACE_END()
