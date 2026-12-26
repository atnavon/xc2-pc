#pragma once

#include "ui.h"

#include "IGameEventListener.h"
#include "ObjEventListener.h"

#include "mm/InlineVector.h"
#include "mm/IntrusiveList.h"
#include "mm/PtrSingleton.h"

MM_NAMESPACE(ui)

struct QueuedGameEvent
{
	ui::ObjHandle ObjHandle;
	float DelayTime;
	ui::GameEvent Event;
};

struct ObjEventInfo
{
	ui::ObjHandle ObjHandle;
	float DelayTime;
	ui::ObjEvent Event;
};

class EventManager : public mm::PtrSingleton<ui::EventManager>
{
public:
	EventManager();
	virtual ~EventManager() override;
	void Update(float InDeltaTime);
	void SetGameEventListener(ui::IGameEventListener* InListener);
	void AddObjListener(ui::ObjHandle InObjHandle, ui::ObjEventListener* InListener);
	void RemoveObjListeners(ui::ObjHandle InObjHandle);
	void PushGameEvent(const ui::GameEvent& InEvent, ui::ObjHandle InObjHandle, float InDelayTime = 0.0f);
	void PushObjEvent(const ui::ObjEvent& InEvent, ui::ObjHandle InObjHandle, float InDelayTime = 0.0f);
	void AddCondition(ui::ObjHandle InObjHandle, ui::EventCondition* InCondition);

private:
	ui::IGameEventListener* GameListener = nullptr;
	mm::IntrusiveList<ui::EventObjInfo> ObjInfos;
	mm::InlineVector<ui::QueuedGameEvent, 256> GameEvents;
	mm::InlineVector<ui::ObjEventInfo, 256> ObjEvents;
};

struct EventObjInfo
{
	MM_INTRUSIVE_LIST_OBJ(ui::EventObjInfo);
	ui::ObjHandle ObjHandle;
	mm::Ref<ui::ObjEventListener> Listener;
	mm::IntrusiveList<ui::EventCondition> Conditions;
};

MM_NAMESPACE_END()
