#pragma once

#include "ml.h"

#include "WorkObj.h"

#include "mm/Atomic.h"
#include "mm/InlineList.h"
#include "mm/InlinePool.h"
#include "mm/InlineVector.h"
#include "mm/Lock.h"
#include "mm/PtrSingleton.h"
#include "mm/Semaphore.h"

MM_NAMESPACE(ml)

struct DeviceFileSetupParams
{
	const char* RootPath;
	const char* SavePath;
	const char* ScreenshotPath;
	const char* UserPath;
	const char* ArchiveManifestFileName;
	const char* ArchiveDataFileName;
	uint32 ThreadCount;
};

struct DeviceFileEnumParams
{
	bool bRecursive = false;
	bool bPrefix = false;
};

struct DeviceFileReadParams
{
	mm::MemHandle MemHandle;
	void* Buffer = nullptr;
	uint64 BufferSize = 0;
	uint64 ReadOffset = 0;
	uint64 ReadSize = 0;
};

struct DeviceFileWriteParams
{
	const void* Buffer = nullptr;
	uint64 WriteOffset = 0;
	uint64 WriteSize = 0;
};

struct DeviceFileHandle
{
	mm::Atomic<bool> bBusy;
	mm::Atomic<bool> bCancel;
	mm::Atomic<bool> bPlatformIO;
	mm::Atomic<bool> bEvent;
	bool bOpen = false;
	bool bWrite = false;
	bool bArchive = false;
	bool bSuccess = false;
	bool bRelease = false;
	mm::Str256 Path;
	uint64 FileSize = 0;
	uint64 FileOffset = 0;
	void* ReadBuffer = nullptr;
	mm::MemHandle ReadMemHandle;
	uint64 ReadOrWriteSize = 0;
	::HANDLE Handle = (::HANDLE)UINT64_MAX;
	uint8 Overlapped[32];
};

enum DeviceFileJobType : uint32
{
	DeviceFileJobType_Read,
	DeviceFileJobType_Write,
	DeviceFileJobType_Check,
};

enum DeviceFilePathType : uint32
{
	DeviceFilePathType_Rom,
	DeviceFilePathType_Save,
	DeviceFilePathType_Screenshot,
	DeviceFilePathType_User,
	DeviceFilePathType_COUNT,
};

struct DeviceFileJob
{
	ml::DeviceFileJobType Type;
	uint32 Priority;
	ml::DeviceFileHandle* FileHandle;
	ml::IDeviceFileEvent* Event;
	ml::DeviceFileReadParams ReadParams;
	ml::DeviceFileWriteParams WriteParams;
};

class DeviceFile : public ml::WorkObj, public mm::PtrSingleton<ml::DeviceFile>
{
public:
	static constexpr uint32 JOB_THREAD_MAX = 8;
	static constexpr uint32 ZLIB_ARENA_BUFFER_SIZE = 0x10000;
	static constexpr uint32 ZLIB_READ_BUFFER_SIZE = 0x80000;

	static void Setup(const ml::DeviceFileSetupParams& InParams);
	static bool IsInitialized();
	static bool CheckSync(const char* InPath, uint64* OutSize = nullptr);
	static bool ReadSync(const char* InPath, const ml::DeviceFileReadParams& InParams, void** OutReadBuffer, uint64* OutReadSize = nullptr);
	static bool WriteSync(const char* InPath, const ml::DeviceFileWriteParams& InParams, uint64* OutWriteSize = nullptr);
	static ml::DeviceFileHandle* OpenReadSync(const char* InPath);
	static ml::DeviceFileHandle* OpenWriteSync(const char* InPath);
	static bool ReadSync(ml::DeviceFileHandle* InFileHandle, const ml::DeviceFileReadParams& InParams);
	static bool WriteSync(ml::DeviceFileHandle* InFileHandle, const ml::DeviceFileWriteParams& InParams);
	static bool CloseSync(ml::DeviceFileHandle* InFileHandle);
	static ml::DeviceFileHandle* CheckAsync(const char* InPath, ml::IDeviceFileEvent* InEvent, uint32 InPriority = ml::FILE_PRIO_DEFAULT);
	static ml::DeviceFileHandle* ReadAsync(const char* InPath, const ml::DeviceFileReadParams& InParams, ml::IDeviceFileEvent* InEvent, uint32 InPriority = ml::FILE_PRIO_DEFAULT);
	static ml::DeviceFileHandle* WriteAsync(const char* InPath, const ml::DeviceFileWriteParams& InParams, ml::IDeviceFileEvent* InEvent, uint32 InPriority = ml::FILE_PRIO_DEFAULT);
	static ml::DeviceFileHandle* OpenReadAsync(const char* InPath);
	static ml::DeviceFileHandle* OpenWriteAsync(const char* InPath);
	static bool ReadAsync(ml::DeviceFileHandle* InFileHandle, const ml::DeviceFileReadParams& InParams, ml::IDeviceFileEvent* InEvent, uint32 InPriority = ml::FILE_PRIO_DEFAULT);
	static bool WriteAsync(ml::DeviceFileHandle* InFileHandle, const ml::DeviceFileWriteParams& InParams, ml::IDeviceFileEvent* InEvent, uint32 InPriority = ml::FILE_PRIO_DEFAULT);
	static bool CancelAsync(ml::DeviceFileHandle* InFileHandle);
	static bool CloseAsync(ml::DeviceFileHandle* InFileHandle);
	static bool IsBusyAsync(ml::DeviceFileHandle* InFileHandle);
	static bool GetRealFile(mm::Str256& InOutPath);
	static void EnumFiles(const char* InPath, const ml::DeviceFileEnumParams& InParams, mm::Vector<mm::Str256>& OutFiles);
	static void FlushSave();

	explicit DeviceFile(const char* InName, ml::WorkObj* InParent);
	virtual ~DeviceFile() override;
	virtual void Tail() override;
	virtual bool StandbyLogout() override;
	void PlatformEnumFilesImpl(mm::Str256& InPlatformPath, mm::Str256& InGamePath, bool bInRecursive, mm::Vector<mm::Str256>& OutFiles);
	bool PlatformReadImpl(ml::DeviceFileHandle& InFileHandle, uint64 InOffset, uint64 InSize, void* InBuffer, bool bInAsync);
	bool PlatformWriteImpl(ml::DeviceFileHandle& InFileHandle, uint64 InOffset, uint64 InSize, const void* InBuffer, bool bInAsync);
	bool OpenReadImpl(ml::DeviceFileHandle& InFileHandle, bool bInAsync, uint64* OutFileSize, mm::Str256* OutPlatformPath);
	bool OpenWriteImpl(ml::DeviceFileHandle& InFileHandle, bool bInAsync, uint64* OutFileSize);
	bool CloseImpl(ml::DeviceFileHandle& InFileHandle);
	bool ReadImpl(ml::DeviceFileHandle& InFileHandle, const ml::DeviceFileReadParams& InParams, bool bInAsync);
	bool WriteImpl(ml::DeviceFileHandle& InFileHandle, const ml::DeviceFileWriteParams& InParams, bool bInAsync);
	bool CleanupImpl(ml::DeviceFileHandle& InFileHandle);
	bool CheckSyncImpl(const char* InPath, uint64* OutSize);
	bool GetRealFileImpl(mm::Str256& InOutPath);
	void EnumFilesImpl(const char* InPath, const ml::DeviceFileEnumParams& InParams, mm::Vector<mm::Str256>& OutFiles);
	bool ReadSyncImpl(const char* InPath, const ml::DeviceFileReadParams& InParams, void** OutReadBuffer, uint64* OutReadSize);
	bool WriteSyncImpl(const char* InPath, const ml::DeviceFileWriteParams& InParams, uint64* OutWriteSize);
	ml::DeviceFileHandle* OpenReadSyncImpl(const char* InPath);
	ml::DeviceFileHandle* OpenWriteSyncImpl(const char* InPath);
	bool ReadSyncImpl(ml::DeviceFileHandle* InFileHandle, const ml::DeviceFileReadParams& InParams);
	bool WriteSyncImpl(ml::DeviceFileHandle* InFileHandle, const ml::DeviceFileWriteParams& InParams);
	bool CloseSyncImpl(ml::DeviceFileHandle* InFileHandle);
	ml::DeviceFileHandle* CheckAsyncImpl(const char* InPath, ml::IDeviceFileEvent* InEvent, uint32 InPriority);
	ml::DeviceFileHandle* ReadAsyncImpl(const char* InPath, const ml::DeviceFileReadParams& InParams, ml::IDeviceFileEvent* InEvent, uint32 InPriority);
	ml::DeviceFileHandle* WriteAsyncImpl(const char* InPath, const ml::DeviceFileWriteParams& InParams, ml::IDeviceFileEvent* InEvent, uint32 InPriority);
	ml::DeviceFileHandle* OpenReadAsyncImpl(const char* InPath);
	ml::DeviceFileHandle* OpenWriteAsyncImpl(const char* InPath);
	bool ReadAsyncImpl(ml::DeviceFileHandle* InFileHandle, const ml::DeviceFileReadParams& InParams, ml::IDeviceFileEvent* InEvent, uint32 InPriority);
	bool WriteAsyncImpl(ml::DeviceFileHandle* InFileHandle, const ml::DeviceFileWriteParams& InParams, ml::IDeviceFileEvent* InEvent, uint32 InPriority);
	bool CancelAsyncImpl(ml::DeviceFileHandle* InFileHandle);
	bool CloseAsyncImpl(ml::DeviceFileHandle* InFileHandle);
	void JobThreadEntry();
	void AddPendingJob(ml::DeviceFileJob* InJob);
	ml::DeviceFileJob* GetPendingJob();
	void ProcessJob(ml::DeviceFileJob& InJob);
	ml::DeviceFileHandle* AllocFileHandle();
	void ReleaseFileHandle(ml::DeviceFileHandle* InFileHandle);

private:
	static inline ml::DeviceFileSetupParams SetupParams;
	static inline mm::Str256 RootPaths[ml::DeviceFilePathType_COUNT];
	static inline thread_local uint32 ThreadIndex;
	static inline void* ZlibArenaBuffer = nullptr;
	static inline void* ZlibReadBuffer = nullptr;

	mm::Semaphore JobSemaphore;
	mm::Lock PendingJobsLock;
	mm::Lock CompletedJobsLock;
	mm::Lock FileHandleLock;
	mm::Lock SaveTransactionLock;
	mm::MemHandle MemHandle;
	mm::MemHandle ArchiveMemHandle;
	ml::ArchiveManifest* ArchiveManifest = nullptr;
	::HANDLE ArchiveSyncPlatformHandle = (::HANDLE)UINT64_MAX;
	::HANDLE ArchiveAsyncPlatformHandle = (::HANDLE)UINT64_MAX;
	::HANDLE AsyncIoEventHandles[JOB_THREAD_MAX] = {};
	mm::InlineVector<::HANDLE, 16> SaveTransactions;
	mm::Thread* JobThreads[JOB_THREAD_MAX];
	mm::Atomic<uint32> ThreadCount;
	mm::Atomic<bool> bShuttingDown;
	mm::InlineList<ml::DeviceFileJob*, 640> PendingJobs;
	mm::InlineVector<ml::DeviceFileJob*, 640> CompletedJobs;
	mm::InlinePool<ml::DeviceFileHandle, 640, 0> FileHandlePool;
};

MM_NAMESPACE_END()
