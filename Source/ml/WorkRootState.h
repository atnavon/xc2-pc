#pragma once

#include "ml.h"

#include "mm/Bitmap.h"
#include "mm/Counter.h"
#include "mm/FixedList.h"
#include "mm/InlineVector.h"
#include "mm/Lock.h"

MM_NAMESPACE(ml)

struct WorkPending
{
	ml::WID WID;
	ml::WID ParentWID;
	bool bTopPriority;
};

struct WorkPendingParentChange
{
	ml::WorkObj* Work;
	ml::WorkObj* NewParent;
};

struct WorkRootParam
{
	const char* ApplicationName = "";
	uint64 SystemMemorySize;
	uint64 DebugMemorySize;
	uint64 GraphicsMemorySize;
	uint64 TempMemorySize;
};

class WorkRootState
{
public:
	static void Run(const ml::WorkRootParam& InParam);
	static void InitializeMemory();
	static void FinalizeMemory();
	static void Initialize();
	static void Finalize();
	static void SetThreadedRender(bool bInEnable);
	static bool IsThreadedRender();
	static bool RunSingle();
	static void StandbyWork();
	static void StandbyWork(ml::WorkObj* InWork);
	static void UpdateWork();
	static void UpdateWork(ml::WorkObj* InWork);
	static void TailWork();
	static void TailWork(ml::WorkObj* InWork);
	static void EndFrameWork();
	static void EndFrameWork(ml::WorkObj* InWork);
	static void RenderWork();
	static void RenderWork(ml::WorkObj* InWork);
	static ml::WID AllocWID(ml::WorkObj* InWork);
	static void FreeWID(ml::WID InWID);
	static void AddWork(ml::WorkObj* InWork, ml::WorkObj* InParent, bool bInTopPriority);
	static ml::WorkObj* GetWork(ml::WID InWID);
	static bool ChangeParent(ml::WorkObj* InWork, ml::WorkObj* InParent);
	static void ProcessPendingWork();
	static void ProcessPendingParentChanges();
	static void ShutdownAll();
	static void ShutdownApp();

	MM_FORCEINLINE static mm::MemHandle GetWorkMem()
	{
		return WorkMemHandle;
	}

	MM_FORCEINLINE static ml::WorkRootParam& GetParam()
	{
		return Param;
	}

private:
	static inline ml::WorkRootParam Param;

	static inline void* MemoryBuffer = nullptr;

	static inline mm::Lock WIDLock;
	static inline void* WIDBuffer;
	static inline mm::Bitmap32 WIDBitmap;
	static inline ml::WorkObj** WIDObjects;
	static inline mm::FixedCounter<uint16, 0, UINT16_MAX - 1> WIDCounter;

	static inline mm::Lock PendingWorkLock;
	static inline mm::InlineVector<ml::WorkPending, 128 * 3> PendingWorkList;

	static inline ml::WorkObj* RootWork;

	static inline mm::MemHandle WorkMemHandle;

	static inline mm::FixedList<ml::WorkPendingParentChange> PendingParentChanges;

	static inline bool bThreadedRender = false;
};

MM_NAMESPACE_END()
