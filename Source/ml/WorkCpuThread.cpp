#include "WorkCpuThread.h"

#include "WorkControl.h"
#include "WorkCpu.h"
#include "WorkUtil.h"

#include "mm/Thread.h"
#include "mm/Threading.h"

ml::WorkCpuThread* ml::WorkCpuThread::Create(mm::CPU InCpu, ml::WorkObj* InParent)
{
	ml::WorkCpuThread* Thread = ml::WorkUtil::CreateWork<ml::WorkCpuThread>(mm::Str16::Format("CPU(%d)", InCpu), InParent);

	Thread->Setup(InCpu);

	return Thread;
}

ml::WorkCpuThread::WorkCpuThread(const char* InName, ml::WorkObj* InParent)
	: ml::WorkObj(InName, InParent, 0)
{
}

bool ml::WorkCpuThread::StandbyLogin()
{
	if (Thread)
	{
		Thread->Resume();
	}

	return ml::WorkObj::StandbyLogin();
}

bool ml::WorkCpuThread::StandbyLogout()
{
	if (not Children.IsEmpty())
	{
		return false;
	}

	if (ml::WorkControl::GetPtr())
	{
		return false;
	}

	if (not bShuttingDown)
	{
		bShuttingDown = true;

		if (Thread)
		{
			Thread->SetSignalEvent(true);
		}
	}

	if (Thread)
	{
		if (not Thread->IsEnded())
		{
			return false;
		}

		mm::SafeRelease(Thread);
	}

	ml::WorkCpu::RemoveCpuThread(Cpu);

	return ml::WorkObj::StandbyLogout();
}

void ml::WorkCpuThread::Setup(mm::CPU InCpu)
{
	Cpu = InCpu;

	if (InCpu == ml::WorkCpu::GetMainCpu())
	{
		ThreadId = mm::Threading::GetCurrentThreadId();
	}
	else
	{
		Thread = mm::Thread::Create(ml::WorkUtil::GetWorkMem(), Name, false, mm::ThreadCallback(this, &ml::WorkCpuThread::ProcessJobs), 0x40000, InCpu, mm::ThreadPriority_Normal);
		ThreadId = Thread->GetId();
	}
}

mm::CPU ml::WorkCpuThread::GetCpu() const
{
	return Cpu;
}

mm::THREADID ml::WorkCpuThread::GetThreadId() const
{
	return ThreadId;
}

void ml::WorkCpuThread::BeginWorkFrame()
{
	JobTimeSec = 0;
	UpdateStartClock = mm::Time::GetNowTicks();
	LastJobEndClock = UpdateStartClock;
}

void ml::WorkCpuThread::EndWorkFrame()
{
	if (Cpu == ml::WorkCpu::GetMainCpu())
	{
		JobCostTimeSec = mm::Time::TicksToSec(LastJobEndClock - UpdateStartClock);
	}
	else
	{
		JobCostTimeSec = JobTimeSec;
	}
}

bool ml::WorkCpuThread::AddJobList(const mm::FixedList<ml::WorkCpuJob*>& InJobs)
{
	MM_SCOPED_LOCK(JobLock);

	for (ml::WorkCpuJob* Job : InJobs)
	{
		JobList.Add(Job);

		if (not Job->RequestedCpu)
		{
			TransferableJobCount++;
		}
	}

	return not InJobs.IsEmpty();
}

int32 ml::WorkCpuThread::GetJobCount() const
{
	MM_SCOPED_LOCK(JobLock);

	return JobList.GetSize();
}

int32 ml::WorkCpuThread::GetTransferableJobCount() const
{
	return TransferableJobCount;
}

ml::WorkCpuJob* ml::WorkCpuThread::TransferJob(ml::WorkCpuThread* InReceiver)
{
	MM_SCOPED_LOCK(JobLock);

	for (auto Iter = JobList.Iter(); Iter; ++Iter)
	{
		ml::WorkCpuJob* Job = *Iter;

		if (not Job->RequestedCpu)
		{
			InReceiver->SetCurrentJob(Job);
			Iter.RemoveCurrent();
			--TransferableJobCount;

			return Job;
		}
	}

	return nullptr;
}

bool ml::WorkCpuThread::IsBusyJob(ml::CPUGROUP InGroup)
{
	MM_SCOPED_LOCK(JobLock);

	if (not InGroup)
	{
		if (CurrentJob)
		{
			return true;
		}

		if (not JobList.IsEmpty())
		{
			return true;
		}
	}
	else
	{
		if (CurrentJob and CurrentJob->Group == InGroup)
		{
			return true;
		}

		for (ml::WorkCpuJob* Job : JobList)
		{
			if (Job->Group == InGroup)
			{
				return true;
			}
		}
	}

	return false;
}

void ml::WorkCpuThread::ProcessJobs()
{
	while (not bShuttingDown)
	{
		do
		{
			if (not TryProcessPendingJob())
			{
				break;
			}
		}
		while (not bProcessSingleJob);

		if (Cpu == ml::WorkCpu::GetMainCpu())
		{
			break;
		}
		else
		{
			WaitEvent();
		}
	}
}

bool ml::WorkCpuThread::TryProcessPendingJob()
{
	ml::WorkCpuJob* Job;

	if (not TryStartPendingJob(Job) and not ml::WorkCpu::TryTransferJob(Job, this))
	{
		return false;
	}

	uint64 StartClock = mm::Time::GetNowTicks();

	Job->AssignedCpu = Cpu;
	Job->Result = Job->Callback(Job->CallbackParam1, Job->CallbackParam2);

	AddJobTime(mm::Time::GetElapsedSec(StartClock));
	SetCurrentJob(nullptr);

	return true;
}

bool ml::WorkCpuThread::TryStartPendingJob(ml::WorkCpuJob*& OutJob)
{
	OutJob = nullptr;

	MM_SCOPED_LOCK(JobLock);

	if (JobList.IsEmpty())
	{
		return false;
	}

	auto IterJob = JobList.Front();

	CurrentJob = *IterJob;
	OutJob = CurrentJob;
	IterJob.RemoveCurrent();

	if (not OutJob->RequestedCpu)
	{
		--TransferableJobCount;
	}

	return true;
}

void ml::WorkCpuThread::SetCurrentJob(ml::WorkCpuJob* InJob)
{
	MM_SCOPED_LOCK(JobLock);

	CurrentJob = InJob;
}

void ml::WorkCpuThread::AddJobTime(float InTimeSec)
{
	JobTimeSec += InTimeSec;
	LastJobEndClock = mm::Time::GetNowTicks();
}

void ml::WorkCpuThread::UpdateNow(bool bInSingleJob)
{
	bProcessSingleJob = bInSingleJob;

	ProcessJobs();

	bProcessSingleJob = false;
}

void ml::WorkCpuThread::SetEvent(bool bInSignal)
{
	if (Thread)
	{
		Thread->SetSignalEvent(bInSignal);
	}
}

void ml::WorkCpuThread::WaitEvent()
{
	if (Thread)
	{
		Thread->WaitSignalEvent();
	}
}
