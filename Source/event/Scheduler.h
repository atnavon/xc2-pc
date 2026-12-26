#pragma once

#include "event.h"

#include "CharaCommon.h"
#include "SchedulerItem.h"

#include "mm/Function.h"

MM_NAMESPACE(event)

enum ScheduleOrder : uint32
{
	ScheduleOrder_Enter,
	ScheduleOrder_Idle,
	ScheduleOrder_Leave,
	ScheduleOrder_COUNT,
};

enum ScheduleUseFlag : uint8
{
	ScheduleUseFlag_Turn,
	ScheduleUseFlag_TurnReset,
	ScheduleUseFlag_Look,
	ScheduleUseFlag_LookReset,
	ScheduleUseFlag_ItemFade,
	ScheduleUseFlag_ItemFadeReset,
	ScheduleUseFlag_COUNT,
};

MM_ENUM_BITMAP(ScheduleUseFlag, ScheduleUseFlags);

enum SchedulerFlag : uint8
{
	SchedulerFlag_Look,
	SchedulerFlag_COUNT,
};

MM_ENUM_BITMAP(SchedulerFlag, SchedulerFlags);

class Scheduler : public mm::NoCopy
{
public:
	explicit Scheduler(GfObjHandle InGameObjHandle, uint32 InTurnType);
	explicit Scheduler(event::Scheduler* InScheduler, uint32 InTurnType);
	~Scheduler();
	void Setup();
	void Update();
	void Play(event::ScheduleOrder InOrder);
	void SetUse(event::ScheduleUseFlag InFlag, bool bInEnable);
	void SeqStandby(GfObj* InGameObj);
	void SeqFieldToEvent(GfObj* InGameObj);
	void SeqMotionEnd(GfObj* InGameObj);
	void SeqMotionEndLoop(GfObj* InGameObj);
	void SeqTurn(GfObj* InGameObj);
	void SeqTurnLoop(GfObj* InGameObj);
	void SeqEventToIdle(GfObj* InGameObj);
	void SeqLook(GfObj* InGameObj);
	void SeqEventToField(GfObj* InGameObj);
	void SeqReturn(GfObj* InGameObj);
	void SeqReturnLoop(GfObj* InGameObj);
	void SeqMotion(GfObj* InGameObj);
	void SeqMotionLoop(GfObj* InGameObj);
	void SeqItem(GfObj* InGameObj);
	void SeqItemLoop(GfObj* InGameObj);
	float CalcTurnRotation(GfObj* InGameObj, GfObj* InTargetGameObj);
	void LookTo(bool bInEnable, GfObj* InGameObj, GfObj* InTargetGameObj, event::CharaAimType InAimType);
	GfObjHandle GetGameObjHandle() const;
	bool IsDestroy() const;
	bool IsPlay(event::ScheduleOrder InOrder) const;

private:
	event::SchedulerFlags Flags;
	event::ScheduleUseFlags UseFlags;
	GfObjHandle GameObjHandle;
	uint32 GameObjId = 0;
	uint32 TurnType = 0;
	float MotionLoopRemaining = 0.0f;
	event::CharaAimType AimType = event::CharaAimType_Normal;
	mm::MemberFunction<void (event::Scheduler::*)(GfObj*)> UpdateFuncs[event::ScheduleOrder_COUNT];
	event::SchedulerItem Item;
};

MM_NAMESPACE_END()
