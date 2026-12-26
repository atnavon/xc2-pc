#pragma once

#include "mm.h"

#include "AutoResetEvent.h"
#include "SpinLock.h"
#include "Thread.h"

MM_NAMESPACE(mm)

struct ThreadPoolParams
{
	uint32 CpuBitmap = 0x7;
	mm::ThreadPriority ThreadPriority = mm::ThreadPriority_Normal;
	uint32 BatchSize = 1;
};

enum ThreadPoolState : uint32
{
	ThreadPoolState_None,
	ThreadPoolState_Start,
	ThreadPoolState_Stop,
};

class ThreadPool : public mm::NoCopy
{
public:
	explicit ThreadPool(const mm::ThreadPoolParams& InParams, mm::MemHandle InMemHandle);
	virtual ~ThreadPool();
	void Initialize(const mm::ThreadPoolParams& InParams, mm::MemHandle InMemHandle);
	void Finalize();
	void ProcessAllJobs(mm::JobQueue* InJobQueue);
	void WaitForCompletion();
	void ThreadEntry();

private:
	static constexpr uint32 THREAD_MAX = 3;
	static constexpr uint32 BATCH_MAX = 8;

	volatile mm::ThreadPoolState State = mm::ThreadPoolState_None;
	uint32 BatchSize = 1;
	mm::SpinLock JobLock;
	mm::JobQueue* JobQueue = nullptr;
	mm::Thread* Threads[THREAD_MAX] = {};
	mm::AutoResetEvent WaitEvent[THREAD_MAX];
	mm::AutoResetEvent ReadyEvent[THREAD_MAX];
};

MM_NAMESPACE_END()
