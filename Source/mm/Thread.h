#pragma once

#include "mm.h"

#include "AutoResetEvent.h"
#include "Function.h"
#include "InlineString.h"
#include "RefObj.h"

MM_NAMESPACE(mm)

using ThreadCallback = mm::Delegate<void()>;

enum ThreadState : uint32
{
	ThreadState_NotStarted,
	ThreadState_Started,
	ThreadState_Ended,
};

enum ThreadPriority : uint8
{
	ThreadPriority_Lowest,
	ThreadPriority_Low,
	ThreadPriority_Normal,
	ThreadPriority_High,
	ThreadPriority_Highest,
};

class Thread : public mm::RefObj
{
public:
	static mm::Thread* Create(mm::MemHandle InMemHandle, const char* InName, bool bInAutoStart, const mm::ThreadCallback& InCallback, uint32 InStackSize, mm::CPU InCpu, mm::ThreadPriority InPriority);
	static void ThreadEntry(void* InParam);

	explicit Thread(mm::MemHandle InMemHandle, const char* InName, bool bInAutoStart, const mm::ThreadCallback& InCallback, uint32 InStackSize, mm::CPU InCpu, mm::ThreadPriority InPriority);
	virtual ~Thread() override;
	mm::THREADID GetId() const;
	void Resume();
	void Join();
	bool IsEnded() const;
	void SetSignalEvent(bool bInSignal);
	void WaitSignalEvent();

private:
	::HANDLE Handle;
	mm::CPU Cpu;
	mm::THREADID ThreadId;
	mm::ThreadPriority Priority;
	mm::ThreadState State = mm::ThreadState_NotStarted;
	mm::ThreadCallback Callback;
	mm::AutoResetEvent SignalEvent;
	mm::Str32 Name;
};

MM_NAMESPACE_END()
