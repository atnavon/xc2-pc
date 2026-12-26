#pragma once

#include "ui.h"

#include "fw/PointerMap.h"

#include "mm/IntrusiveList.h"
#include "mm/PtrSingleton.h"

MM_NAMESPACE(ui)

class TimerManager : public mm::PtrSingleton<ui::TimerManager>
{
public:
	TimerManager();
	virtual ~TimerManager() override;
	void Update(float InDeltaTime);
	ui::TimerHandle RegisterTimer(ui::ObjHandle InObjHandle, uint16 InTag, uint64 InDuration, bool bInRepeat);
	void ReleaseTimer(ui::TimerHandle InTimerHandle);
	void SetTimerRepeat(ui::TimerHandle InTimerHandle, bool bInRepeat);
	void SetTimerSpeed(ui::TimerHandle InTimerHandle, float InSpeed);
	void SuspendTimer(ui::TimerHandle InTimerHandle);
	void ResumeTimer(ui::TimerHandle InTimerHandle);
	void Suspend();
	void Resume();
	bool IsValidTimer(ui::TimerHandle InTimerHandle) const;
	ui::Timer* GetTimer(ui::TimerHandle InTimerHandle) const;
	ui::TimerInfo* GetTimerInfo(ui::TimerHandle InTimerHandle) const;
	ui::TimerHandle GetTimerHandle(ui::ObjHandle InObjHandle) const;

private:
	mm::IntrusiveList<ui::TimerInfo> TimerInfos;
	fw::PointerMap PointerMap;
	bool bSuspend = false;
};

struct TimerInfo
{
	MM_INTRUSIVE_LIST_OBJ(ui::TimerInfo);
	ui::TimerHandle TimerHandle;
	ui::ObjHandle ObjHandle;
	uint16 Tag = 0;
	uint16 RepeatCount = 0;
	bool bSuspend = false;
	bool bRepeat = false;
};

MM_NAMESPACE_END()
