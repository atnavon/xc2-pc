#pragma once

#include "ml.h"

#include "mm/FixedList.h"
#include "mm/InlineQueue.h"
#include "mm/InlineString.h"

MM_NAMESPACE(ml)

enum WorkStandbyState : uint32
{
	WorkStandbyState_Init,
	WorkStandbyState_Login,
	WorkStandbyState_Run,
	WorkStandbyState_Logout,
	WorkStandbyState_Shutdown,
	WorkStandbyState_Destruct,
};

enum WorkFlag : uint8
{
	WorkFlag_ShuttingDown,
	WorkFlag_TimeoutExempt,
	WorkFlag_HasException,
	WorkFlag_NoUpdateWhenPaused,
	WorkFlag_Paused,
	WorkFlag_SystemPauseExempt,
	WorkFlag_SystemPaused,
	WorkFlag_UpdateWhenShuttingDown,
	WorkFlag_COUNT,
};

MM_ENUM_BITMAP(WorkFlag, WorkFlags);

enum WorkEventType : uint32
{
	WorkEventType_Shutdown,
	WorkEventType_SetTimeoutExempt,
	WorkEventType_RaiseException,
	WorkEventType_SetNoUpdateWhenPaused,
	WorkEventType_Pause,
	WorkEventType_Unpause,
	WorkEventType_SystemPause,
	WorkEventType_SystemUnpause,
	WorkEventType_SetSystemPauseExempt,
};

struct WorkEvent
{
	ml::WorkEventType Type;
	ml::WID WID;
	mm::Str16 Reason;

	WorkEvent()
	{
	}

	WorkEvent(ml::WorkEventType InType)
		: Type(InType)
	{
	}
};

class WorkObj : public mm::NoCopy
{
public:
	explicit WorkObj(const char* InName, ml::WorkObj* InParent, uint32 InChildCount = 0);
	virtual ~WorkObj();
	virtual void Standby();
	virtual void Update();
	virtual void Render();
	virtual void RenderAfter();
	virtual void Tail();
	virtual void EndFrame();
	virtual bool StandbyInit();
	virtual bool StandbyLogin();
	virtual bool StandbyRun();
	virtual bool StandbyLogout();
	virtual bool StandbyShutdown();
	virtual bool StandbyDestruct();
	virtual bool StandbyExceptionRetry(ml::WID InExceptionWID);
	virtual void OnPauseTrigger(bool bInPause, const char* InReason);
	ml::WorkStandbyState GetStandbyState() const;
	ml::WID GetWID() const;
	const char* GetName() const;
	bool HasException() const;
	bool IsShuttingDown() const;
	bool IsRunning() const;
	bool ShouldUpdate() const;
	void ResetTimeout();
	ml::WorkObj* GetParent() const;
	mm::FixedList<ml::WorkObj*>& GetChildren();
	const mm::FixedList<ml::WorkObj*>& GetChildren() const;
	void AddChild(ml::WorkObj* InChild, bool bInTopPriority = false);
	void RemoveChild(ml::WorkObj* InChild);
	void SetEvent(ml::WorkEvent InEvent, bool bSetSelf = true, bool bSetChildren = true);

protected:
	mm::Str64 Name;
	ml::WorkStandbyState StandbyState = ml::WorkStandbyState_Init;
	ml::WID WID;
	mm::MemHandle MemHandle;
	ml::WorkObj* Parent = nullptr;
	mm::FixedList<ml::WorkObj*> Children;
	ml::WorkFlags WorkFlags;
	mm::InlineQueue<ml::WorkEvent, 8> Events;
	ml::WID ExceptionWID;
	uint64 TimeoutClock = 0;
	uint32 Priority = 0;
	bool bShutdownRequested = false;
};

MM_NAMESPACE_END()
