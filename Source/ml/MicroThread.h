#pragma once

#include "ml.h"

#include "mm/Function.h"
#include "mm/InlineList.h"
#include "mm/InlineString.h"
#include "mm/InlineVector.h"
#include "mm/Lock.h"
#include "mm/PtrSingleton.h"

MM_NAMESPACE(ml)

constexpr uint32 MICROTHREAD_GROUP_MAX = 16;
constexpr uint32 MICROTHREAD_THREAD_MAX = 64;

using MicroThreadCallback = mm::Delegate<void()>;

struct MicroThreadThread
{
	ml::MICROTHREAD Handle;
	::HANDLE FiberHandle = (::HANDLE)UINT64_MAX;
	uint64 SleepClock = 0;
	uint32 SleepTime = 0;
	bool bSleepTimeInTicks = false;
	bool bExiting = false;
	ml::MicroThreadCallback Callback = nullptr;
	mm::Str64 Name;
#ifdef __SANITIZE_ADDRESS__
	void* AsanFakeStack = nullptr;
	const void* AsanStackBottom = nullptr;
	uint64 AsanStackSize = 0;
#endif
};

struct MicroThreadGroup
{
	ml::MICROGROUP Handle;
	::HANDLE FiberHandle = (::HANDLE)UINT64_MAX;
	uint32 ThreadCount = 0;
	ml::MicroThreadThread* CurrentThread = nullptr;
	ml::MicroThreadThread* Threads[ml::MICROTHREAD_THREAD_MAX] = {};
	mm::InlineList<ml::MicroThreadThread*, ml::MICROTHREAD_THREAD_MAX> ActiveThreads;
#ifdef __SANITIZE_ADDRESS__
	void* AsanFakeStack = nullptr;
	const void* AsanStackBottom = nullptr;
	uint64 AsanStackSize = 0;
#endif
};

class MicroThread : public mm::PtrSingleton<ml::MicroThread>
{
public:
	static void Create();
	static void Destroy();
	static void Tail();
	static ml::MICROGROUP CreateGroup();
	static void ReleaseGroup(ml::MICROGROUP InGroup);
	static void UpdateGroup(ml::MICROGROUP InGroup);
	static ml::MICROTHREAD CreateThread(ml::MICROGROUP InGroup, const ml::MicroThreadCallback& InCallback, const char* InName);
	static void ReleaseThread(ml::MICROTHREAD InThread);
	static void SleepMsec(uint32 InTime);
	static void SleepTicks(uint32 InTicks);
	static void Yield();
	static bool IsCurrent();

	MicroThread();
	virtual ~MicroThread() override;
	void TailImpl();
	ml::MICROGROUP CreateGroupImpl();
	void ReleaseGroupImpl(ml::MICROGROUP InGroup);
	void UpdateGroupImpl(ml::MICROGROUP InGroup);
	ml::MICROTHREAD CreateThreadImpl(ml::MICROGROUP InGroup, const ml::MicroThreadCallback& InCallback, const char* InName);
	void ReleaseThreadImpl(ml::MICROTHREAD InThread);
	void SleepImpl(uint32 InTime, bool bInSleepTimeInTicks);
	bool IsThreadAwake(ml::MicroThreadThread* InThread) const;

private:
	mm::Lock Lock;
	uint32 GroupCount = 0;
	uint16 ThreadUniqueIdCounter = 0;
	ml::MicroThreadGroup* CurrentGroup = nullptr;
	ml::MicroThreadGroup* Groups[ml::MICROTHREAD_GROUP_MAX] = {};
	mm::InlineVector<ml::MicroThreadThread*, ml::MICROTHREAD_THREAD_MAX> PendingThreads;
	::HANDLE MainFiberHandles[ml::CPU_MAX] = {};
};

MM_NAMESPACE_END()
