#include "Thread.h"

#include "PlatformWindows.h"
#include "Threading.h"

mm::Thread* mm::Thread::Create(mm::MemHandle InMemHandle, const char* InName, bool bInAutoStart, const mm::ThreadCallback& InCallback, uint32 InStackSize, mm::CPU InCpu, mm::ThreadPriority InPriority)
{
	return mm::New<mm::Thread>(MM_TAG_ALLOC(InMemHandle), InMemHandle, InName, bInAutoStart, InCallback, InStackSize, InCpu, InPriority);
}

void mm::Thread::ThreadEntry(void* InParam)
{
	mm::Thread* Thread = mm::Cast<mm::Thread>(InParam);

	mm::Threading::SetThreadCpu(Thread->Cpu);

	Thread->State = mm::ThreadState_Started;
	Thread->Callback();
	Thread->State = mm::ThreadState_Ended;
}

static ::DWORD PlatformThreadEntry(void* InParam)
{
	mm::Thread::ThreadEntry(InParam);

	return 0;
}

mm::Thread::Thread(mm::MemHandle InMemHandle, const char* InName, bool bInAutoStart, const mm::ThreadCallback& InCallback, uint32 InStackSize, mm::CPU InCpu, mm::ThreadPriority InPriority)
	: mm::RefObj(InMemHandle)
{
	Cpu = InCpu;
	Callback = InCallback;

	if (not InStackSize)
	{
		InStackSize = 0x28000;
	}

	::DWORD PlatformThreadId;

	Handle = ::CreateThread(nullptr, InStackSize, PlatformThreadEntry, this, CREATE_SUSPENDED, &PlatformThreadId);

	ThreadId.Value = PlatformThreadId;
	Priority = InPriority;

	mm::Threading::SetPriority(ThreadId, InPriority);

	if (InName)
	{
		Name = InName;
	}
	else
	{
		Name = mm::Str16::Format("%p", Handle);
	}

	::WCHAR NameWide[65];

	::MultiByteToWideChar(CP_ACP, 0, Name, Name.GetLength() + 1, NameWide, mm::CountOf(NameWide));
	::SetThreadDescription(Handle, NameWide);

	if (bInAutoStart)
	{
		Resume();
	}
}

mm::Thread::~Thread()
{
	::CloseHandle(Handle);
}

mm::THREADID mm::Thread::GetId() const
{
	return ThreadId;
}

void mm::Thread::Resume()
{
	::ResumeThread(Handle);
}

void mm::Thread::Join()
{
	::WaitForSingleObject(Handle, INFINITE);
}

bool mm::Thread::IsEnded() const
{
	if (not ThreadId)
	{
		return true;
	}
	else
	{
		return State == mm::ThreadState_Ended;
	}
}

void mm::Thread::SetSignalEvent(bool bInSignal)
{
	SignalEvent.SetSignaled(bInSignal);
}

void mm::Thread::WaitSignalEvent()
{
	SignalEvent.WaitSignal();
}
