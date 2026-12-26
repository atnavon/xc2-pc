#pragma once

#include "ml.h"

#include "WorkObj.h"

#include "mm/Function.h"
#include "mm/InlineList.h"
#include "mm/Lock.h"

MM_NAMESPACE(ml)

using WorkCpuJobCallback = mm::Delegate<uint32(void*, void*)>;

struct WorkCpuJob
{
	ml::CPUGROUP Group;
	uint32 Priority;
	ml::WorkCpuJobCallback Callback;
	void* CallbackParam1;
	void* CallbackParam2;
	uint32 Result;
	mm::CPU RequestedCpu;
	mm::CPU AssignedCpu;
};

class WorkCpuThread : public ml::WorkObj
{
public:
	static ml::WorkCpuThread* Create(mm::CPU InCpu, ml::WorkObj* InParent);

	explicit WorkCpuThread(const char* InName, ml::WorkObj* InParent);
	virtual bool StandbyLogin() override;
	virtual bool StandbyLogout() override;
	void Setup(mm::CPU InCpu);
	mm::CPU GetCpu() const;
	mm::THREADID GetThreadId() const;
	void BeginWorkFrame();
	void EndWorkFrame();
	bool AddJobList(const mm::FixedList<ml::WorkCpuJob*>& InJobs);
	int32 GetJobCount() const;
	int32 GetTransferableJobCount() const;
	ml::WorkCpuJob* TransferJob(ml::WorkCpuThread* InReceiver);
	bool IsBusyJob(ml::CPUGROUP InGroup);
	void ProcessJobs();
	bool TryProcessPendingJob();
	bool TryStartPendingJob(ml::WorkCpuJob*& OutJob);
	void SetCurrentJob(ml::WorkCpuJob* InJob);
	void AddJobTime(float InTimeSec);
	void UpdateNow(bool bInSingleJob);
	void SetEvent(bool bInSignal);
	void WaitEvent();

private:
	mm::CPU Cpu;
	mm::THREADID ThreadId;
	mm::Thread* Thread = nullptr;

	mutable mm::Lock JobLock;
	mm::InlineList<ml::WorkCpuJob*, 64> JobList;
	ml::WorkCpuJob* CurrentJob = nullptr;
	uint32 TransferableJobCount = 0;

	float JobCostTimeSec = 0;
	float JobTimeSec = 0;
	uint64 UpdateStartClock = 0;
	uint64 LastJobEndClock = 0;

	bool bShuttingDown = false;
	bool bProcessSingleJob = false;
};

MM_NAMESPACE_END()
