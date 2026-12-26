#include "WorkCpu.h"

#include "DeviceGraphics.h"
#include "IThreadValue.h"
#include "IWorkCpuCallback.h"
#include "WorkControl.h"
#include "WorkCpuThread.h"
#include "WorkUtil.h"

#include "mm/InlineBitmap.h"
#include "mm/Threading.h"

void ml::WorkCpu::Create(ml::WorkObj* InParent)
{
	ml::WorkUtil::CreateWork<ml::WorkCpu>("WorkCpu", InParent);
}

bool ml::WorkCpu::IsInitialized()
{
	if (not This)
	{
		return false;
	}

	for (uint32 i = 0; i < This->ThreadCount; ++i)
	{
		if (not This->Threads[i]->IsRunning())
		{
			return false;
		}
	}

	return true;
}

void ml::WorkCpu::SetRenderOnSubCpu(bool bInEnable)
{
	MM_ASSERT(not This);

	bRenderOnSubCpu = bInEnable;
}

void ml::WorkCpu::RunBeginFrame()
{
	if (not This)
	{
		return;
	}

	This->TransferedJobCount[This->Bank] = 0;

	uint64 PrevFrameStartClock = This->FrameStartClock;

	This->FrameStartClock = mm::Time::GetNowTicks();

	if (PrevFrameStartClock != 0)
	{
		This->FrameElapsedTime = mm::Math::Min((float)mm::Time::TicksToSec(This->FrameStartClock - PrevFrameStartClock), ml::FrameToTime(3.0f));
	}

	for (uint32 i = 0; i < This->ThreadCount; ++i)
	{
		if (ml::WorkCpuThread* Thread = This->Threads[i])
		{
			Thread->BeginWorkFrame();
		}
	}

	for (ml::IWorkCpuCallback* Callback : This->Callbacks)
	{
		Callback->IWorkCpuCallback_BeginFrame();
	}
}

void ml::WorkCpu::RunBeginRender()
{
	if (not This)
	{
		return;
	}

	if (This->RenderCpuGroup)
	{
		WakeUp(This->RenderCpuGroup);
	}
}

void ml::WorkCpu::RunBeginUpdate()
{
	if (not This)
	{
		return;
	}

	for (const ml::WorkCpuGroupAutoExec& GroupAutoExec : This->GroupAutoExecList)
	{
		WakeUp(GroupAutoExec.Group);
	}
}

void ml::WorkCpu::RunEndUpdate()
{
	if (not This)
	{
		return;
	}

	if (not ml::WorkRootState::IsThreadedRender())
	{
		if (This->RenderCpuGroup)
		{
			Sync(This->RenderCpuGroup, mm::CPU(), 0);
		}

		SwapBank();
	}
}

void ml::WorkCpu::RunEndRender()
{
	if (not This)
	{
		return;
	}

	if (This->RenderCpuGroup)
	{
		Sync(This->RenderCpuGroup);
	}

	for (const ml::WorkCpuGroupAutoExec& GroupAutoExec : This->GroupAutoExecList)
	{
		Sync(GroupAutoExec.Group);
	}

	while (true)
	{
		mm::InlineBitmap<ml::CPU_MAX> JobBitmap;

		for (uint32 i = 0; i < This->ThreadCount; ++i)
		{
			if (ml::WorkCpuThread* Thread = This->Threads[i])
			{
				if (Thread->GetJobCount() > 0)
				{
					JobBitmap.Set(i);
				}
			}
		}

		if (not JobBitmap.TestAny())
		{
			break;
		}

		if (JobBitmap.Test(0))
		{
			This->Threads[0]->UpdateNow(true);
		}

		for (uint32 i = 1; i < This->ThreadCount; ++i)
		{
			if (JobBitmap.Test(i))
			{
				This->Threads[i]->SetEvent(true);
			}
		}
	}

	This->TailStartClock = mm::Time::GetNowTicks();
}

void ml::WorkCpu::RunEndFrame()
{
	if (not This)
	{
		return;
	}

	This->TailEndClock = mm::Time::GetNowTicks();
	This->TailTimeSec = mm::Time::GetElapsedSec(This->TailStartClock);
	This->FrameWithoutSyncTimeSec = mm::Time::GetElapsedSec(This->FrameStartClock);

	for (uint32 i = 0; i < This->ThreadCount; ++i)
	{
		if (ml::WorkCpuThread* Thread = This->Threads[i])
		{
			Thread->EndWorkFrame();
		}
	}

	for (ml::IWorkCpuCallback* Callback : This->Callbacks)
	{
		Callback->IWorkCpuCallback_EndFrame();
	}

	if (ml::WorkRootState::IsThreadedRender())
	{
		SwapBank();
	}

	ml::DeviceGraphics::RenderSync();

	This->SyncClock = mm::Time::GetNowTicks();
	This->FrameWithSyncTimeSec = mm::Time::GetElapsedSec(This->FrameStartClock);

	This->FrameCount++;
}

uint64 ml::WorkCpu::GetFrameCount()
{
	return This->FrameCount;
}

uint64 ml::WorkCpu::GetFrameStartClock()
{
	return This->FrameStartClock;
}

float ml::WorkCpu::GetFrameElapsedTime()
{
	return This->FrameElapsedTime;
}

mm::CPU ml::WorkCpu::GetCurrentCpu()
{
	if (not This)
	{
		return mm::CPU();
	}

	mm::THREADID CurrentThreadId = mm::Threading::GetCurrentThreadId();

	for (uint32 i = 0; i < This->ThreadCount; ++i)
	{
		if (This->Threads[i]->GetThreadId() == CurrentThreadId)
		{
			return This->Threads[i]->GetCpu();
		}
	}

	return mm::Threading::GetCurrentCpu();
}

mm::CPU ml::WorkCpu::GetMainCpu()
{
	return mm::Threading::GetCpu(0);
}

mm::CPU ml::WorkCpu::GetRenderCpu()
{
	if (not bRenderOnSubCpu)
	{
		return GetMainCpu();
	}

	if (This->ThreadCount >= 3)
	{
		return mm::Threading::GetCpu(2);
	}
	else if (This->ThreadCount >= 2)
	{
		return mm::Threading::GetCpu(1);
	}
	else
	{
		return mm::Threading::GetCpu(0);
	}
}

mm::CPU ml::WorkCpu::GetWorkCpu()
{
	if (bRenderOnSubCpu)
	{
		if (This->ThreadCount >= 3)
		{
			return mm::Threading::GetCpu(1);
		}
		else
		{
			return mm::Threading::GetCpu(0);
		}
	}
	else
	{
		if (This->ThreadCount >= 2)
		{
			return mm::Threading::GetCpu(1);
		}
		else
		{
			return mm::Threading::GetCpu(0);
		}
	}
}

ml::CPUGROUP ml::WorkCpu::CreateGroup(uint32 InMaxJobs)
{
	if (not This)
	{
		return ml::CPUGROUP();
	}

	MM_SCOPED_LOCK(This->GroupListLock);

	ml::WorkCpuGroup& Group = This->GroupList.Add();

	This->GroupHandleCounter++;

	Group.Handle.Value = This->GroupHandleCounter;
	Group.RoundRobinThreadIndex = This->GroupRoundRobinThreadIndex++;

	if (This->GroupRoundRobinThreadIndex >= This->ThreadCount)
	{
		This->GroupRoundRobinThreadIndex = 1;
	}

	for (uint32 i = 0; i < This->ThreadCount; ++i)
	{
		Group.JobLists[i] = mm::New<mm::FixedList<ml::WorkCpuJob*>>(MM_TAG_ALLOC(This->CpuMemHandle));
		Group.JobLists[i]->Initialize(This->CpuMemHandle, InMaxJobs);
	}

	return Group.Handle;
}

void ml::WorkCpu::ReleaseGroup(ml::CPUGROUP InGroup)
{
	if (not This)
	{
		return;
	}

	Sync(InGroup);

	MM_SCOPED_LOCK(This->GroupListLock);

	auto IterGroup = This->GroupList.FindWhere([InGroup](const ml::WorkCpuGroup& GroupIter)
	{
		return GroupIter.Handle == InGroup;
	});

	const ml::WorkCpuGroup& Group = *IterGroup;

	for (uint32 i = 0; i < This->ThreadCount; ++i)
	{
		for (ml::WorkCpuJob* Job : *Group.JobLists[i])
		{
			This->FreeJob(Job);
		}

		mm::Delete(This->CpuMemHandle, Group.JobLists[i]);
	}

	This->GroupList.Remove(IterGroup);
}

bool ml::WorkCpu::AddAutoExecGroup(ml::CPUGROUP InGroup, uint32 InPriority)
{
	if (not This)
	{
		return false;
	}

	MM_SCOPED_LOCK(This->GroupAutoExecListLock);

	ml::WorkCpuGroupAutoExec& AutoExec = This->GroupAutoExecList.InsertWhere([InPriority](const ml::WorkCpuGroupAutoExec& IterAutoExecGroup)
	{
		return InPriority >= IterAutoExecGroup.Priority;
	});

	AutoExec.Group = InGroup;
	AutoExec.Priority = InPriority;

	return true;
}

bool ml::WorkCpu::RemoveAutoExecGroup(ml::CPUGROUP InGroup)
{
	if (not This)
	{
		return false;
	}

	return This->GroupAutoExecList.RemoveWhere([InGroup](const ml::WorkCpuGroupAutoExec& IterAutoExecGroup)
	{
		return IterAutoExecGroup.Group == InGroup;
	});
}

bool ml::WorkCpu::AddJob(ml::CPUGROUP InGroup, const ml::WorkCpuJobCallback& InCallback, uint32 InPriority, void* InCallbackParam1, void* InCallbackParam2, mm::CPU InCpu)
{
	if (not This)
	{
		return false;
	}

	MM_SCOPED_LOCK(This->GroupListLock);

	ml::WorkCpuJob* Job = This->AllocJob();

	Job->Group = InGroup;
	Job->Priority = InPriority;
	Job->Callback = InCallback;
	Job->CallbackParam1 = InCallbackParam1;
	Job->CallbackParam2 = InCallbackParam2;
	Job->RequestedCpu = InCpu;
	Job->AssignedCpu = InCpu;

	ml::WorkCpuGroup* Group = This->GetGroup(InGroup);
	int32 JobListIndex = 0;

	if (not InCpu)
	{
		JobListIndex = Group->RoundRobinThreadIndex++ % This->ThreadCount;
	}
	else
	{
		JobListIndex = mm::Threading::GetCpuIndex(InCpu);
	}

	Group->JobLists[JobListIndex]->InsertWhere([JobPriority = InPriority](const ml::WorkCpuJob* IterJob)
	{
		return JobPriority >= IterJob->Priority;
	}, Job);

	return true;
}

bool ml::WorkCpu::IsBusyJob(ml::CPUGROUP InGroup)
{
	if (not This)
	{
		return false;
	}

	for (uint32 i = 0; i < This->ThreadCount; ++i)
	{
		if (This->Threads[i] and This->Threads[i]->IsBusyJob(InGroup))
		{
			return true;
		}
	}

	return false;
}

void ml::WorkCpu::WakeUp(ml::CPUGROUP InGroup)
{
	MM_ASSERT(InGroup);

	if (not This)
	{
		return;
	}

	mm::InlineBitmap<ml::CPU_MAX> JobAddedBitmap;

	This->GroupListLock.Enter();

	for (const ml::WorkCpuGroup& Group : This->GroupList)
	{
		if (Group.Handle == InGroup)
		{
			for (uint32 i = 0; i < This->ThreadCount; ++i)
			{
				if (This->Threads[i]->AddJobList(*Group.JobLists[i]))
				{
					JobAddedBitmap.Set(i);
				}
			}
		}
	}

	This->GroupListLock.Leave();

	for (uint32 i = 1; i < This->ThreadCount; ++i)
	{
		if (JobAddedBitmap.Test(i))
		{
			This->Threads[i]->SetEvent(true);
		}
	}
}

void ml::WorkCpu::Sync(ml::CPUGROUP InGroup, mm::CPU InCpu, uint32 InSleepTime)
{
	if (not This)
	{
		return;
	}

	mm::CPU CurrentCpu = GetCurrentCpu();

	while (true)
	{
		if (not IsBusyJob(InGroup))
		{
			return;
		}

		if (CurrentCpu)
		{
			if (CurrentCpu == GetMainCpu() and (CurrentCpu == InCpu or not InCpu))
			{
				This->Threads[0]->UpdateNow(true);
			}

			for (uint32 i = 1; i < This->ThreadCount; ++i)
			{
				if (This->Threads[i]->IsBusyJob(ml::CPUGROUP()))
				{
					This->Threads[i]->SetEvent(true);
				}
			}
		}

		if (InSleepTime == UINT32_MAX)
		{
			mm::Threading::Yield();
		}
		else
		{
			mm::Threading::Sleep(InSleepTime);
		}
	}
}

void ml::WorkCpu::SwapBank()
{
	if (not This)
	{
		return;
	}

	MM_SCOPED_LOCK(This->SwapLock);

	This->Bank = 1 - This->Bank;

	if (This->SwapCpuGroup)
	{
		WakeUp(This->SwapCpuGroup);
		Sync(This->SwapCpuGroup);
	}
}

uint32 ml::WorkCpu::RunSingle(mm::CPU InCpu, const ml::WorkCpuJobCallback& InCallback, void* InCallbackParam1, void* InCallbackParam2, uint32 InSleepTime)
{
	if (not This)
	{
		return 0;
	}

	mm::CPU CurrentCpu = GetCurrentCpu();

	if (CurrentCpu == InCpu)
	{
		return InCallback(InCallbackParam1, InCallbackParam2);
	}

	ml::CPUGROUP TempGroup = CreateGroup(1);

	AddJob(TempGroup, InCallback, 0, InCallbackParam1, InCallbackParam2, InCpu);
	WakeUp(TempGroup);
	Sync(TempGroup, InCpu, InSleepTime);

	uint32 Result = GetResult(TempGroup);

	ReleaseGroup(TempGroup);

	return Result;
}

uint32 ml::WorkCpu::GetResult(ml::CPUGROUP InGroup)
{
	if (not This)
	{
		return 0;
	}

	MM_SCOPED_LOCK(This->GroupListLock);

	ml::WorkCpuGroup* Group = This->GetGroup(InGroup);

	for (uint32 i = 0; i < This->ThreadCount; ++i)
	{
		for (ml::WorkCpuJob* Job : *Group->JobLists[i])
		{
			if (Job->Group == InGroup)
			{
				return Job->Result;
			}
		}
	}

	return 0;
}

bool ml::WorkCpu::TryTransferJob(ml::WorkCpuJob*& OutJob, ml::WorkCpuThread* InReceiverThread)
{
	if (not This)
	{
		return false;
	}

	MM_SCOPED_LOCK(This->JobTransferLock);

	mm::InlineVector<ml::WorkCpuThread*, ml::CPU_MAX> DonorThreads;
	mm::InlineVector<uint32, ml::CPU_MAX> DonorTransferableCounts;

	for (uint32 i = 0; i < This->ThreadCount; ++i)
	{
		ml::WorkCpuThread* CandidateThread = This->Threads[i];

		if (CandidateThread != InReceiverThread)
		{
			uint32 TransferableCount = CandidateThread->GetTransferableJobCount();

			if (TransferableCount > 0)
			{
				uint32 InsertIndex = 0;

				for (; InsertIndex < DonorTransferableCounts.GetSize(); ++InsertIndex)
				{
					if (DonorTransferableCounts[InsertIndex] < TransferableCount)
					{
						break;
					}
				}

				DonorThreads.InsertAt(InsertIndex, CandidateThread);
				DonorTransferableCounts.InsertAt(InsertIndex, TransferableCount);
			}
		}
	}

	for (ml::WorkCpuThread* DonorThread : DonorThreads)
	{
		OutJob = DonorThread->TransferJob(InReceiverThread);

		if (OutJob)
		{
			This->TransferedJobCount[This->Bank]++;

			return true;
		}
	}

	return false;
}

void ml::WorkCpu::AddThreadValue(ml::IThreadValue* InValue)
{
	if (not This)
	{
		return;
	}

	MM_SCOPED_LOCK(This->SwapLock);

	InValue->IThreadValue_Swap();

	uint32 BestCount = UINT_MAX;
	uint32 BestIndex = NO_INDEX;

	for (uint32 i = 0; i < This->ThreadCount; ++i)
	{
		uint32 Count = This->ThreadValues[i].GetSize();

		if (Count < BestCount)
		{
			BestCount = Count;
			BestIndex = i;
		}
	}

	InValue->IThreadValue_SetCpuBank(BestIndex);

	This->ThreadValues[BestIndex].Add(InValue);
}

void ml::WorkCpu::RemoveThreadValue(ml::IThreadValue* InValue)
{
	if (not This)
	{
		return;
	}

	MM_SCOPED_LOCK(This->SwapLock);

	uint8 Index = InValue->IThreadValue_GetCpuBank();

	This->ThreadValues[Index].Remove(InValue);
}

void ml::WorkCpu::RemoveCpuThread(mm::CPU InCpu)
{
	if (not This)
	{
		return;
	}

	This->Threads[mm::Threading::GetCpuIndex(InCpu)] = nullptr;
}

uint32 ml::WorkCpu::RenderJobEntry(void* InParam1, void* InParam2)
{
	ml::WorkCpu* Inst = mm::Cast<ml::WorkCpu>(InParam1);

	uint64 RenderStartClock = mm::Time::GetNowTicks();

	ml::WorkRootState::RenderWork();

	Inst->RenderTimeSec = mm::Time::GetElapsedSec(RenderStartClock);

	return 0;
}

uint32 ml::WorkCpu::SwapJobEntry(void* InParam1, void* InParam2)
{
	ml::WorkCpu* Inst = mm::Cast<ml::WorkCpu>(InParam1);
	int32 Index = mm::BitCast<int32>(InParam2);

	for (ml::IThreadValue* ThreadValue : Inst->ThreadValues[Index])
	{
		ThreadValue->IThreadValue_Swap();
	}

	return 0;
}

void ml::WorkCpu::AddCallback(ml::IWorkCpuCallback* InCallback)
{
	if (not This)
	{
		return;
	}

	This->Callbacks.Add(InCallback);
}

void ml::WorkCpu::RemoveCallback(ml::IWorkCpuCallback* InCallback)
{
	if (not This)
	{
		return;
	}

	This->Callbacks.Remove(InCallback);
}

void ml::WorkCpu::AddBackgroundListener(ml::IWorkBackground* InListener)
{
	if (not This)
	{
		return;
	}

	MM_SCOPED_LOCK(This->BackgroundListenerLock);

	This->BackgroundListeners.Add(InListener);
}

void ml::WorkCpu::RemoveBackgroundListener(ml::IWorkBackground* InListener)
{
	if (not This)
	{
		return;
	}

	MM_SCOPED_LOCK(This->BackgroundListenerLock);

	This->BackgroundListeners.Remove(InListener);
}

void ml::WorkCpu::SetBackground(bool bInBackground)
{
	if (bBackground == bInBackground)
	{
		return;
	}

	bBackground = bInBackground;

	if (not This)
	{
		return;
	}

	MM_SCOPED_LOCK(This->BackgroundListenerLock);

	for (ml::IWorkBackground* Listener : This->BackgroundListeners)
	{
		Listener->IWorkBackground_SetBackground(bInBackground);
	}
}

ml::WorkCpu::WorkCpu(const char* InName, ml::WorkObj* InParent)
	: ml::WorkObj(InName, InParent, 16)
{
	mm::Threading::SetThreadCpu(GetMainCpu());
}

void ml::WorkCpu::Tail()
{
	MM_SCOPED_LOCK(GroupListLock);

	for (const ml::WorkCpuGroup& Group : GroupList)
	{
		for (uint32 i = 0; i < ThreadCount; ++i)
		{
			mm::CPU ThreadCpu = mm::Threading::GetCpu(i);

			for (auto Iter = Group.JobLists[i]->Iter(); Iter; ++Iter)
			{
				ml::WorkCpuJob* Job = *Iter;

				if (Job->AssignedCpu and Job->AssignedCpu != ThreadCpu)
				{
					Group.JobLists[mm::Threading::GetCpuIndex(Job->AssignedCpu)]->Add(Job);
					Iter.RemoveCurrent();
				}
			}
		}
	}
}

bool ml::WorkCpu::StandbyLogin()
{
	ThreadCount = ml::CPU_MAX;
	CpuMemHandle = mm::CreateMemSection(ml::Mem_System, ThreadCount * 0x14000, "WorkCpu", mm::MemSectionFlag_Multithread);

	JobPool.Initialize(CpuMemHandle, 1024);

	for (uint32 i = 0; i < ThreadCount; ++i)
	{
		mm::CPU ThreadCpu = mm::Threading::GetCpu(i);

		ThreadValues[i].Initialize(CpuMemHandle, 1356);
		Threads[i] = ml::WorkCpuThread::Create(ThreadCpu, this);
	}

	RenderCpuGroup = CreateGroup(1);

	AddJob(RenderCpuGroup, RenderJobEntry, 0, this, nullptr, GetRenderCpu());

	SwapCpuGroup = CreateGroup(ThreadCount);

	for (uint32 i = 0; i < ThreadCount; ++i)
	{
		AddJob(SwapCpuGroup, SwapJobEntry, 0, this, mm::BitCast<void*>(i));
	}

	return ml::WorkObj::StandbyLogin();
}

bool ml::WorkCpu::StandbyLogout()
{
	if (RenderCpuGroup)
	{
		ReleaseGroup(RenderCpuGroup);

		RenderCpuGroup = ml::CPUGROUP();
	}

	if (SwapCpuGroup)
	{
		ReleaseGroup(SwapCpuGroup);

		SwapCpuGroup = ml::CPUGROUP();
	}

	if (not Children.IsEmpty())
	{
		return false;
	}

	if (ml::WorkControl::GetPtr())
	{
		return false;
	}

	bool bThreadValuesLeft = false;

	for (uint32 i = 0; i < ThreadCount; ++i)
	{
		if (not ThreadValues[i].IsEmpty())
		{
			bThreadValuesLeft = true;

			break;
		}
	}

	if (bThreadValuesLeft or IsBusyJob(ml::CPUGROUP()) or GroupList.GetSize() > 0)
	{
		return false;
	}

	JobPool.Finalize();
	GroupAutoExecList.Clear();

	for (uint32 i = 0; i < ThreadCount; ++i)
	{
		ThreadValues[i].Finalize();
	}

	GroupList.Clear();

	mm::SafeDeleteMemSection(CpuMemHandle);

	return true;
}

ml::WorkCpuGroup* ml::WorkCpu::GetGroup(ml::CPUGROUP InGroup)
{
	MM_ASSERT(GroupListLock.IsEnter());

	ml::WorkCpuGroup* Group = GroupList.TryFindWhere([InGroup](const ml::WorkCpuGroup& GroupIter)
	{
		return GroupIter.Handle == InGroup;
	});

	return Group;
}

ml::WorkCpuJob* ml::WorkCpu::AllocJob()
{
	MM_SCOPED_LOCK(JobPoolLock);

	return JobPool.Allocate();
}

void ml::WorkCpu::FreeJob(ml::WorkCpuJob* InJob)
{
	MM_SCOPED_LOCK(JobPoolLock);

	JobPool.Free(InJob);
}
