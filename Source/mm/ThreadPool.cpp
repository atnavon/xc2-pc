#include "ThreadPool.h"

#include "JobQueue.h"
#include "Threading.h"

mm::ThreadPool::ThreadPool(const mm::ThreadPoolParams& InParams, mm::MemHandle InMemHandle)
{
	Initialize(InParams, InMemHandle);
}

mm::ThreadPool::~ThreadPool()
{
	Finalize();
}

void mm::ThreadPool::Initialize(const mm::ThreadPoolParams& InParams, mm::MemHandle InMemHandle)
{
	BatchSize = mm::Math::Min(InParams.BatchSize, BATCH_MAX);

	for (uint32 i = 0; i < THREAD_MAX; ++i)
	{
		if (mm::Bit::Test(InParams.CpuBitmap, i))
		{
			Threads[i] = mm::Thread::Create(InMemHandle, mm::Str32::Format("WorkerThread%d", i), true, mm::ThreadCallback(this, &mm::ThreadPool::ThreadEntry), 0x40000, mm::Threading::GetCpu(i), InParams.ThreadPriority);
		}
	}

	for (uint32 i = 0; i < THREAD_MAX; ++i)
	{
		if (Threads[i])
		{
			ReadyEvent[i].WaitSignal();
		}
	}

	State = mm::ThreadPoolState_Start;
}

void mm::ThreadPool::Finalize()
{
	State = mm::ThreadPoolState_Stop;

	for (uint32 i = 0; i < THREAD_MAX; ++i)
	{
		WaitEvent[i].SetSignaled(true);
	}

	for (uint32 i = 0; i < THREAD_MAX; ++i)
	{
		if (Threads[i])
		{
			while (not Threads[i]->IsEnded())
			{
				mm::Threading::Sleep(0);
			}

			mm::SafeRelease(Threads[i]);
		}
	}
}

void mm::ThreadPool::ProcessAllJobs(mm::JobQueue* InJobQueue)
{
	MM_ASSERT(not JobQueue);

	JobQueue = InJobQueue;
	WaitEvent[1].SetSignaled(true);
	WaitEvent[2].SetSignaled(true);
	WaitEvent[0].SetSignaled(true);
}

void mm::ThreadPool::WaitForCompletion()
{
	if (not JobQueue)
	{
		return;
	}

	for (uint32 i = 0; i < THREAD_MAX; ++i)
	{
		if (Threads[i])
		{
			ReadyEvent[i].WaitSignal();
		}
	}

	JobQueue = nullptr;
}

void mm::ThreadPool::ThreadEntry()
{
	uint32 CpuIndex = mm::Threading::GetCpuIndex(mm::Threading::GetCurrentCpu());
	mm::JobEntry JobEntries[BATCH_MAX];

	ReadyEvent[CpuIndex].SetSignaled(true);

	while (State == mm::ThreadPoolState_None)
	{
		mm::Threading::Sleep(0);
	}

	WaitEvent[CpuIndex].WaitSignal();

	while (State != mm::ThreadPoolState_Stop)
	{
		if (JobQueue)
		{
			while (JobQueue->HasJobs())
			{
				JobLock.Enter();

				uint32 BatchCount = mm::Math::Min(JobQueue->GetJobCount(), BatchSize);

				for (uint32 i = 0; i < BatchCount; ++i)
				{
					JobEntries[i] = JobQueue->TakeJob();
				}

				JobLock.Leave();

				for (uint32 i = 0; i < BatchCount; ++i)
				{
					JobQueue->ProcessJob(JobEntries[i]);
				}
			}
		}

		ReadyEvent[CpuIndex].SetSignaled(true);
		WaitEvent[CpuIndex].WaitSignal();
	}
}
