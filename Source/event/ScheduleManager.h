#pragma once

#include "event.h"

#include "IManager.h"

#include "mm/InlineVector.h"
#include "mm/Singleton.h"

MM_NAMESPACE(event)

enum ScheduleManagerFlag : uint8
{
	ScheduleManagerFlag_Enter,
	ScheduleManagerFlag_Idle,
	ScheduleManagerFlag_Leave,
	ScheduleManagerFlag_COUNT,
};

MM_ENUM_BITMAP(ScheduleManagerFlag, ScheduleManagerFlags);

class ScheduleManager : public event::IManager, public mm::Singleton<event::ScheduleManager>
{
public:
	ScheduleManager();
	virtual ~ScheduleManager() override;
	virtual void IManager_OnMessage(event::MessageType InType) override;
	void Update();
	void Init();
	void Destroy();
	void Push(GfObjHandle InGameObjHandle, uint32 InTurnType);
	void Play(event::ScheduleOrder InOrder, GfObjHandle InGameObjHandle);
	void SetUse(event::ScheduleUseFlag InFlag, bool bInEnable, GfObjHandle InGameObjHandle);
	event::Scheduler* FindScheduler(GfObjHandle InGameObjHandle) const;
	bool IsPlay(event::ScheduleOrder InOrder, GfObjHandle InGameObjHandle) const;

private:
	event::ScheduleManagerFlags Flags;
	mm::InlineVector<event::Scheduler*, 16> Schedulers;
};

MM_NAMESPACE_END()
