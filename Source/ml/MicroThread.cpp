#include "MicroThread.h"

#include "WorkUtil.h"

#include "mm/PlatformWindows.h"
#include "mm/Threading.h"

#ifdef __SANITIZE_ADDRESS__
#include <sanitizer/asan_interface.h>
#include <sanitizer/common_interface_defs.h>
#endif

void MicroThreadEntry(void* InParam)
{
	ml::MicroThreadThread* Thread = mm::Cast<ml::MicroThreadThread>(InParam);

#ifdef __SANITIZE_ADDRESS__
	__sanitizer_finish_switch_fiber(nullptr, nullptr, nullptr);

	uint64 LimitLow = 0;
	uint64 LimitHigh = 0;

	::GetCurrentThreadStackLimits(&LimitLow, &LimitHigh);

	Thread->AsanStackBottom = mm::BitCast<const void*>(LimitLow);
	Thread->AsanStackSize = LimitHigh - LimitLow;

	void* FakeStack = nullptr;

	__sanitizer_start_switch_fiber(&FakeStack, Thread->AsanStackBottom, Thread->AsanStackSize);
	__sanitizer_finish_switch_fiber(FakeStack, nullptr, nullptr);
#endif

	Thread->Callback();
	Thread->bExiting = true;

	ml::MicroThread::Yield();
}

void ml::MicroThread::Create()
{
	if (not This)
	{
		mm::New<ml::MicroThread>(MM_TAG_ALLOC(ml::Mem_System));
	}
}

void ml::MicroThread::Destroy()
{
	if (This)
	{
		mm::Delete(ml::Mem_System, This);
	}
}

void ml::MicroThread::Tail()
{
	return This->TailImpl();
}

ml::MICROGROUP ml::MicroThread::CreateGroup()
{
	return This->CreateGroupImpl();
}

void ml::MicroThread::ReleaseGroup(ml::MICROGROUP InGroup)
{
	return This->ReleaseGroupImpl(InGroup);
}

void ml::MicroThread::UpdateGroup(ml::MICROGROUP InGroup)
{
	return This->UpdateGroupImpl(InGroup);
}

ml::MICROTHREAD ml::MicroThread::CreateThread(ml::MICROGROUP InGroup, const ml::MicroThreadCallback& InCallback, const char* InName)
{
	return This->CreateThreadImpl(InGroup, InCallback, InName);
}

void ml::MicroThread::ReleaseThread(ml::MICROTHREAD InThread)
{
	return This->ReleaseThreadImpl(InThread);
}

void ml::MicroThread::SleepMsec(uint32 InTime)
{
	return This->SleepImpl(InTime, false);
}

void ml::MicroThread::SleepTicks(uint32 InTicks)
{
	return This->SleepImpl(InTicks, true);
}

void ml::MicroThread::Yield()
{
	return This->SleepImpl(0, true);
}

bool ml::MicroThread::IsCurrent()
{
	return This->CurrentGroup != nullptr;
}

ml::MicroThread::MicroThread()
{
	mm::Mem::Set(MainFiberHandles, INVALID_HANDLE_VALUE);
}

ml::MicroThread::~MicroThread()
{
	while (not PendingThreads.IsEmpty())
	{
		ReleaseThread(PendingThreads[0]->Handle);
	}

	for (uint32 i = 0; i < ml::MICROTHREAD_GROUP_MAX; ++i)
	{
		if (Groups[i])
		{
			ml::MICROGROUP Handle;

			Handle.Value = i;

			ReleaseGroup(Handle);
		}
	}
}

void ml::MicroThread::TailImpl()
{
	for (ml::MicroThreadThread* Thread : PendingThreads)
	{
		ml::MicroThreadGroup* Group = Groups[Thread->Handle.GroupIndex];

		Group->Threads[Thread->Handle.ThreadIndex] = Thread;
		Group->ActiveThreads.Add(Thread);
	}

	PendingThreads.Clear();
}

ml::MICROGROUP ml::MicroThread::CreateGroupImpl()
{
	MM_SCOPED_LOCK(Lock);

	uint32 GroupIndex = 0;

	for (; GroupIndex < ml::MICROTHREAD_GROUP_MAX; ++GroupIndex)
	{
		if (not Groups[GroupIndex])
		{
			break;
		}
	}

	MM_ASSERT(GroupIndex < ml::MICROTHREAD_GROUP_MAX);

	uint32 CpuIndex = mm::Threading::GetCpuIndex(mm::Threading::GetCurrentCpu());

	MM_ASSERT(CpuIndex < ml::CPU_MAX);

	if (MainFiberHandles[CpuIndex] == INVALID_HANDLE_VALUE)
	{
		MainFiberHandles[CpuIndex] = ::ConvertThreadToFiberEx(nullptr, FIBER_FLAG_FLOAT_SWITCH);
	}

	ml::MICROGROUP Handle;

	Handle.Value = GroupIndex;

	ml::MicroThreadGroup* Group = mm::New<ml::MicroThreadGroup>(MM_TAG_ALLOC(ml::WorkUtil::GetWorkMem()));

	Group->Handle = Handle;
	Group->FiberHandle = MainFiberHandles[CpuIndex];

	Groups[GroupIndex] = Group;
	GroupCount++;

	return Group->Handle;
}

void ml::MicroThread::ReleaseGroupImpl(ml::MICROGROUP InGroup)
{
	if (not InGroup)
	{
		return;
	}

	MM_SCOPED_LOCK(Lock);

	ml::MicroThreadGroup* Group = Groups[InGroup.Value];

	MM_ASSERT(CurrentGroup != Group);

	for (uint32 i = 0; i < ml::MICROTHREAD_THREAD_MAX; ++i)
	{
		if (Group->Threads[i])
		{
			ReleaseThread(Group->Threads[i]->Handle);
		}
	}

	for (auto Iter = PendingThreads.Iter(); Iter; ++Iter)
	{
		ml::MicroThreadThread* Thread = *Iter;

		if (Thread->Handle.GroupIndex == InGroup.Value)
		{
#ifdef __SANITIZE_ADDRESS__
			if (Thread->AsanStackBottom)
			{
				__asan_unpoison_memory_region(Thread->AsanStackBottom, Thread->AsanStackSize);
			}
#endif

			::DeleteFiber(Thread->FiberHandle);

			mm::Delete(ml::WorkUtil::GetWorkMem(), Thread);

			Iter.RemoveCurrent();
		}
	}

	mm::SafeDelete(ml::WorkUtil::GetWorkMem(), Groups[InGroup.Value]);

	--GroupCount;
}

void ml::MicroThread::UpdateGroupImpl(ml::MICROGROUP InGroup)
{
	if (not InGroup)
	{
		return;
	}

	Lock.Enter();

	ml::MicroThreadGroup* Group = Groups[InGroup.Value];

	CurrentGroup = Group;

	for (auto Iter = Group->ActiveThreads.Iter(); Iter; ++Iter)
	{
		ml::MicroThreadThread* Thread = *Iter;

		if (Thread->bExiting)
		{
			Iter.RemoveCurrent();

			ReleaseThread(Thread->Handle);
		}
	}

	CurrentGroup->CurrentThread = nullptr;

	auto IterThread = CurrentGroup->ActiveThreads.Iter();

	while (IterThread)
	{
		ml::MicroThreadThread* Thread = *IterThread;

		if (IsThreadAwake(Thread))
		{
			Thread->SleepTime = 0;
			Thread->SleepClock = 0;

			CurrentGroup->CurrentThread = Thread;

			break;
		}

		++IterThread;
	}

	Lock.Leave();

	if (CurrentGroup->CurrentThread)
	{
#ifdef __SANITIZE_ADDRESS__
		uint64 LimitLow = 0;
		uint64 LimitHigh = 0;

		::GetCurrentThreadStackLimits(&LimitLow, &LimitHigh);

		Group->AsanStackBottom = mm::BitCast<const void*>(LimitLow);
		Group->AsanStackSize = LimitHigh - LimitLow;

		__sanitizer_start_switch_fiber(&Group->AsanFakeStack, CurrentGroup->CurrentThread->AsanStackBottom, CurrentGroup->CurrentThread->AsanStackSize);
#endif

		::SwitchToFiber(CurrentGroup->CurrentThread->FiberHandle);

#ifdef __SANITIZE_ADDRESS__
		__sanitizer_finish_switch_fiber(Group->AsanFakeStack, nullptr, nullptr);
#endif
	}

	for (ml::MicroThreadThread* Thread : Group->ActiveThreads)
	{
		if (Thread->SleepTime and Thread->bSleepTimeInTicks)
		{
			--Thread->SleepTime;
		}
	}

	CurrentGroup = nullptr;
}

ml::MICROTHREAD ml::MicroThread::CreateThreadImpl(ml::MICROGROUP InGroup, const ml::MicroThreadCallback& InCallback, const char* InName)
{
	if (not InGroup)
	{
		return ml::MICROTHREAD();
	}

	MM_SCOPED_LOCK(Lock);

	ml::MicroThreadGroup* Group = Groups[InGroup.Value];

	uint16 ThreadIndex = 0;

	for (; ThreadIndex < ml::MICROTHREAD_THREAD_MAX; ++ThreadIndex)
	{
		if (not Group->Threads[ThreadIndex])
		{
			bool bIsPending = false;

			for (ml::MicroThreadThread* Thread : PendingThreads)
			{
				if (Thread->Handle.GroupIndex == InGroup.Value and Thread->Handle.ThreadIndex == ThreadIndex)
				{
					bIsPending = true;

					break;
				}
			}

			if (not bIsPending)
			{
				break;
			}
		}
	}

	MM_ASSERT(ThreadIndex < ml::MICROTHREAD_THREAD_MAX);

	ml::MICROTHREAD Handle;

	Handle.GroupIndex = InGroup.Value;
	Handle.ThreadIndex = ThreadIndex;
	Handle.UniqueId = ThreadUniqueIdCounter++;

	ml::MicroThreadThread* Thread = mm::New<ml::MicroThreadThread>(MM_TAG_ALLOC(ml::WorkUtil::GetWorkMem()));

	Thread->Handle = Handle;
	Thread->Callback = InCallback;
	Thread->Name = InName;
	Thread->FiberHandle = ::CreateFiber(0x10000, MicroThreadEntry, Thread);

	PendingThreads.Add(Thread);

	Group->ThreadCount++;

	return Thread->Handle;
}

void ml::MicroThread::ReleaseThreadImpl(ml::MICROTHREAD InThread)
{
	if (not InThread)
	{
		return;
	}

	MM_SCOPED_LOCK(Lock);

	ml::MicroThreadGroup* Group = Groups[InThread.GroupIndex];
	ml::MicroThreadThread* Thread = Group->Threads[InThread.ThreadIndex];

	MM_ASSERT(not CurrentGroup or CurrentGroup->CurrentThread != Thread);

	if (Thread)
	{
		if (Thread->Handle != InThread)
		{
			return;
		}

		Group->Threads[InThread.ThreadIndex] = nullptr;
		Group->ActiveThreads.Remove(Thread);
	}
	else
	{
		auto IterPendingThread = PendingThreads.FindWhere([InThread](const ml::MicroThreadThread* ThreadIter)
		{
			return ThreadIter->Handle == InThread;
		});

		if (IterPendingThread)
		{
			Thread = *IterPendingThread;
			IterPendingThread.RemoveCurrent();
		}
	}

	if (Thread)
	{
#ifdef __SANITIZE_ADDRESS__
		if (Thread->AsanStackBottom)
		{
			__asan_unpoison_memory_region(Thread->AsanStackBottom, Thread->AsanStackSize);
		}
#endif

		::DeleteFiber(Thread->FiberHandle);

		mm::Delete(ml::WorkUtil::GetWorkMem(), Thread);

		--Group->ThreadCount;
	}
}

void ml::MicroThread::SleepImpl(uint32 InTime, bool bInSleepTimeInTicks)
{
	MM_ASSERT(CurrentGroup);
	MM_ASSERT(CurrentGroup->CurrentThread);

	CurrentGroup->CurrentThread->SleepTime = InTime;
	CurrentGroup->CurrentThread->bSleepTimeInTicks = bInSleepTimeInTicks;

	if (not bInSleepTimeInTicks and InTime != 0)
	{
		CurrentGroup->CurrentThread->SleepClock = mm::Time::GetNowTicks();
	}

	ml::MicroThreadThread* Self = CurrentGroup->CurrentThread;

#ifdef __SANITIZE_ADDRESS__
	void** FakeStackSave = Self->bExiting ? nullptr : &Self->AsanFakeStack;
#endif

	auto IterThread = CurrentGroup->ActiveThreads.Find(CurrentGroup->CurrentThread);

	MM_ASSERT(IterThread);

	++IterThread;

	while (IterThread)
	{
		ml::MicroThreadThread* Thread = *IterThread;

		if (IsThreadAwake(Thread))
		{
			CurrentGroup->CurrentThread = Thread;

#ifdef __SANITIZE_ADDRESS__
			__sanitizer_start_switch_fiber(FakeStackSave, Thread->AsanStackBottom, Thread->AsanStackSize);
#endif

			::SwitchToFiber(Thread->FiberHandle);

#ifdef __SANITIZE_ADDRESS__
			__sanitizer_finish_switch_fiber(Self->AsanFakeStack, nullptr, nullptr);
#endif

			return;
		}

		++IterThread;
	}

	CurrentGroup->CurrentThread = nullptr;

#ifdef __SANITIZE_ADDRESS__
	__sanitizer_start_switch_fiber(FakeStackSave, CurrentGroup->AsanStackBottom, CurrentGroup->AsanStackSize);
#endif

	::SwitchToFiber(CurrentGroup->FiberHandle);

#ifdef __SANITIZE_ADDRESS__
	__sanitizer_finish_switch_fiber(Self->AsanFakeStack, nullptr, nullptr);
#endif
}

bool ml::MicroThread::IsThreadAwake(ml::MicroThreadThread* InThread) const
{
	if (InThread->SleepTime == 0)
	{
		return true;
	}

	if (not InThread->bSleepTimeInTicks)
	{
		return mm::Time::GetElapsedMsec(InThread->SleepClock) >= InThread->SleepTime;
	}

	return false;
}
