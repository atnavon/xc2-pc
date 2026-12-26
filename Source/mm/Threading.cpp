#include "Threading.h"

#include "PlatformWindows.h"
#include "Thread.h"

#include <timeapi.h>

static thread_local mm::CPU ThreadCpu;

void mm::Threading::Initialize()
{
	::timeBeginPeriod(1);

	SetThreadCpu(GetCpu(0));
}

mm::THREADID mm::Threading::GetCurrentThreadId()
{
	mm::THREADID ThreadId;

	ThreadId.Value = ::GetCurrentThreadId();

	return ThreadId;
}

mm::CPU mm::Threading::GetCurrentCpu()
{
	return ThreadCpu;
}

mm::CPU mm::Threading::GetCpu(uint32 InIndex)
{
	mm::CPU Cpu;

	Cpu.Value = InIndex + 1;

	return Cpu;
}

uint32 mm::Threading::GetCpuIndex(mm::CPU InCpu)
{
	return InCpu.Value - 1;
}

void mm::Threading::Yield()
{
	::SwitchToThread();
}

void mm::Threading::Spin()
{
	::_mm_pause();
}

void mm::Threading::Sleep(uint32 InTimeMsec)
{
	::Sleep(InTimeMsec);
}

void mm::Threading::SetThreadCpu(mm::CPU InCpu)
{
	_MM_SET_FLUSH_ZERO_MODE(_MM_FLUSH_ZERO_ON);
	_MM_SET_DENORMALS_ZERO_MODE(_MM_DENORMALS_ZERO_ON);

	ThreadCpu = InCpu;
}

void mm::Threading::SetPriority(mm::THREADID InThread, mm::ThreadPriority InPriority)
{
	::HANDLE Handle;
	bool bClose = false;

	if (::GetCurrentThreadId() == InThread.Value)
	{
		Handle = ::GetCurrentThread();
	}
	else
	{
		Handle = ::OpenThread(THREAD_ALL_ACCESS, false, InThread.Value);
		bClose = true;
	}

	::DWORD PlatformPriority;

	switch (InPriority)
	{
		case mm::ThreadPriority_Lowest:
			PlatformPriority = THREAD_PRIORITY_LOWEST;
			break;
		case mm::ThreadPriority_Low:
			PlatformPriority = THREAD_PRIORITY_BELOW_NORMAL;
			break;
		case mm::ThreadPriority_Normal:
			PlatformPriority = THREAD_PRIORITY_NORMAL;
			break;
		case mm::ThreadPriority_High:
			PlatformPriority = THREAD_PRIORITY_ABOVE_NORMAL;
			break;
		case mm::ThreadPriority_Highest:
			PlatformPriority = THREAD_PRIORITY_HIGHEST;
			break;
		default:
			PlatformPriority = THREAD_PRIORITY_NORMAL;
			break;
	}

	::SetThreadPriority(Handle, PlatformPriority);

	if (bClose)
	{
		::CloseHandle(Handle);
	}
}
