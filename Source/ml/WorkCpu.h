#pragma once

#include "ml.h"

#include "IWorkBackground.h"
#include "WorkCpuThread.h"
#include "WorkObj.h"

#include "mm/FixedList.h"
#include "mm/FixedPool.h"
#include "mm/InlineList.h"
#include "mm/InlineVector.h"
#include "mm/Lock.h"
#include "mm/PtrSingleton.h"

MM_NAMESPACE(ml)

struct WorkCpuGroup
{
	ml::CPUGROUP Handle;
	mm::FixedList<ml::WorkCpuJob*>* JobLists[ml::CPU_MAX];
	uint32 RoundRobinThreadIndex;
};

struct WorkCpuGroupAutoExec
{
	ml::CPUGROUP Group;
	uint32 Priority;
};

class WorkCpu : public ml::WorkObj, public mm::PtrSingleton<ml::WorkCpu>
{
public:
	static void Create(ml::WorkObj* InParent);
	static bool IsInitialized();
	static void SetRenderOnSubCpu(bool bInEnable);
	static void RunBeginFrame();
	static void RunBeginRender();
	static void RunBeginUpdate();
	static void RunEndUpdate();
	static void RunEndRender();
	static void RunEndFrame();
	static uint64 GetFrameCount();
	static uint64 GetFrameStartClock();
	static float GetFrameElapsedTime();
	static mm::CPU GetCurrentCpu();
	static mm::CPU GetMainCpu();
	static mm::CPU GetRenderCpu();
	static mm::CPU GetWorkCpu();
	static ml::CPUGROUP CreateGroup(uint32 InMaxJobs);
	static void ReleaseGroup(ml::CPUGROUP InGroup);
	static bool AddAutoExecGroup(ml::CPUGROUP InGroup, uint32 InPriority);
	static bool RemoveAutoExecGroup(ml::CPUGROUP InGroup);
	static bool AddJob(ml::CPUGROUP InGroup, const ml::WorkCpuJobCallback& InCallback, uint32 InPriority, void* InCallbackParam1, void* InCallbackParam2, mm::CPU InCpu = mm::CPU());
	static bool IsBusyJob(ml::CPUGROUP InGroup);
	static void WakeUp(ml::CPUGROUP InGroup);
	static void Sync(ml::CPUGROUP InGroup, mm::CPU InCpu = mm::CPU(), uint32 InSleepTime = UINT32_MAX);
	static void SwapBank();
	static uint32 RunSingle(mm::CPU InCpu, const ml::WorkCpuJobCallback& InCallback, void* InCallbackParam1, void* InCallbackParam2, uint32 InSleepTime = UINT32_MAX);
	static uint32 GetResult(ml::CPUGROUP InGroup);
	static bool TryTransferJob(ml::WorkCpuJob*& OutJob, ml::WorkCpuThread* InReceiverThread);
	static void AddThreadValue(ml::IThreadValue* InValue);
	static void RemoveThreadValue(ml::IThreadValue* InValue);
	static void RemoveCpuThread(mm::CPU InCpu);
	static uint32 RenderJobEntry(void* InParam1, void* InParam2);
	static uint32 SwapJobEntry(void* InParam1, void* InParam2);
	static void AddCallback(ml::IWorkCpuCallback* InCallback);
	static void RemoveCallback(ml::IWorkCpuCallback* InCallback);
	static void AddBackgroundListener(ml::IWorkBackground* InListener);
	static void RemoveBackgroundListener(ml::IWorkBackground* InListener);
	static void SetBackground(bool bInBackground);

	explicit WorkCpu(const char* InName, ml::WorkObj* InParent);
	virtual void Tail() override;
	virtual bool StandbyLogin() override;
	virtual bool StandbyLogout() override;
	ml::WorkCpuGroup* GetGroup(ml::CPUGROUP InGroup);
	ml::WorkCpuJob* AllocJob();
	void FreeJob(ml::WorkCpuJob* InJob);

private:
	static inline bool bBackground = false;
	static inline bool bRenderOnSubCpu = false;

	mm::MemHandle CpuMemHandle;
	uint32 ThreadCount = 0;
	ml::WorkCpuThread* Threads[ml::CPU_MAX] = {};
	ml::CPUGROUP RenderCpuGroup;
	ml::CPUGROUP SwapCpuGroup;
	mm::Lock GroupListLock;
	mm::InlineList<ml::WorkCpuGroup, 128> GroupList;
	uint32 GroupHandleCounter = 0;
	uint32 GroupRoundRobinThreadIndex = 0;
	mm::Lock GroupAutoExecListLock;
	mm::InlineList<ml::WorkCpuGroupAutoExec, 32> GroupAutoExecList;
	mm::Lock JobPoolLock;
	mm::FixedPool<ml::WorkCpuJob> JobPool;
	uint32 TransferedJobCount[2] = {};
	mm::Lock JobTransferLock;
	mm::Lock SwapLock;
	uint8 Bank = 0;
	mm::FixedList<ml::IThreadValue*> ThreadValues[ml::CPU_MAX];
	uint64 FrameCount = 0;
	uint64 FrameStartClock = 0;
	float FrameElapsedTime = ml::FrameToTime(1.0f);
	uint64 TailStartClock = 0;
	uint64 TailEndClock = 0;
	uint64 SyncClock = 0;
	float RenderTimeSec = 0;
	float TailTimeSec = 0;
	float FrameWithoutSyncTimeSec = 0;
	float FrameWithSyncTimeSec = 0;
	mm::InlineVector<ml::IWorkCpuCallback*, 4> Callbacks;
	mm::InlineVector<ml::IWorkBackground*, 32> BackgroundListeners;
	mm::Lock BackgroundListenerLock;
};

MM_NAMESPACE_END()
