#pragma once

#include "ui.h"

MM_NAMESPACE(ui)

UI_EVENT1(GameEvent_LayerTerm, 4, uint16, LayerId);
UI_EVENT2(GameEvent_RootLayoutInit, 5, ui::GroupType, GroupType, uint16, LayerId);
UI_EVENT(GameEvent_RootLayoutTerm, 6);

struct GameEvent : ui::EventBase
{
	int32 Params[4];

	GameEvent()
	{
	}

	template <C_Derived<ui::EventBase> TType>
	GameEvent(const TType& InEvent)
	{
		static_assert(sizeof(TType) <= sizeof(ui::GameEvent));

		mm::Mem::Copy(this, &InEvent, mm::Math::Min(sizeof(TType), sizeof(ui::GameEvent)));
	}

	template <C_Derived<ui::EventBase> TType>
	const TType& As() const
	{
		static_assert(sizeof(TType) <= sizeof(ui::GameEvent));
		MM_ASSERT(Type == TType::EventType);

		return *mm::PtrCast<TType>(this);
	}
};

class IGameEventListener
{
public:
	virtual ~IGameEventListener() = default;

	virtual void IGameEventListener_ReceiveEvent(const ui::GameEvent& InEvent, ui::ObjHandle InObjHandle)
	{
	}
};

MM_NAMESPACE_END()
