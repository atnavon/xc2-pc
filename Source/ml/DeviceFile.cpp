#include "DeviceFile.h"

#include "ArchiveBinary.h"
#include "ArchiveManifest.h"
#include "IDeviceFileEvent.h"
#include "WorkCpu.h"
#include "WorkSystem.h"
#include "WorkUtil.h"

#include "mm/AutoFreePtr.h"
#include "mm/IAllocator.h"
#include "mm/Path.h"
#include "mm/PlatformWindows.h"
#include "mm/Thread.h"
#include "mm/Threading.h"
#include "mm/Vector.h"

#include <ktmw32.h>
#include <zlib-ng.h>

static_assert(sizeof(ml::DeviceFileHandle::Overlapped) == sizeof(::OVERLAPPED));

static constexpr const char* PathPrefixes[] =
{
	"rom:",
	"save:",
	"screenshot:",
	"user:",
};

static mm::Str256 NormalizePlatformPath(const char* InPath)
{
	mm::Str256 OutPath = InPath;

	OutPath.Replace('/', '\\');

	while (OutPath.EndsWith('\\'))
	{
		OutPath.Remove(OutPath.GetLength() - 1, 1);
	}

	return OutPath;
}

static ml::DeviceFilePathType GamePathToPlatformPath(mm::Str256& InOutPath)
{
	for (uint32 i = 0; i < ml::DeviceFilePathType_COUNT; ++i)
	{
		if (InOutPath.StartsWith(PathPrefixes[i]))
		{
			InOutPath.Remove(0, mm::String::Length(PathPrefixes[i]));

			return (ml::DeviceFilePathType)i;
		}
	}

	mm::Path::Normalize(InOutPath);

	return ml::DeviceFilePathType_Rom;
}

void ml::DeviceFile::Setup(const ml::DeviceFileSetupParams& InParams)
{
	MM_ASSERT(not IsInitialized());
	MM_ASSERT(InParams.ThreadCount <= JOB_THREAD_MAX);

	SetupParams = InParams;
	RootPaths[ml::DeviceFilePathType_Rom] = NormalizePlatformPath(SetupParams.RootPath);
	RootPaths[ml::DeviceFilePathType_Save] = NormalizePlatformPath(SetupParams.SavePath);
	RootPaths[ml::DeviceFilePathType_Screenshot] = NormalizePlatformPath(SetupParams.ScreenshotPath);
	RootPaths[ml::DeviceFilePathType_User] = NormalizePlatformPath(SetupParams.UserPath);
}

bool ml::DeviceFile::IsInitialized()
{
	if (not This)
	{
		return false;
	}

	return This->IsRunning();
}

bool ml::DeviceFile::CheckSync(const char* InPath, uint64* OutSize)
{
	if (not This)
	{
		return false;
	}

	return This->CheckSyncImpl(InPath, OutSize);
}

bool ml::DeviceFile::ReadSync(const char* InPath, const ml::DeviceFileReadParams& InParams, void** OutReadBuffer, uint64* OutReadSize)
{
	if (not This)
	{
		return false;
	}

	return This->ReadSyncImpl(InPath, InParams, OutReadBuffer, OutReadSize);
}

bool ml::DeviceFile::WriteSync(const char* InPath, const ml::DeviceFileWriteParams& InParams, uint64* OutWriteSize)
{
	if (not This)
	{
		return false;
	}

	return This->WriteSyncImpl(InPath, InParams, OutWriteSize);
}

ml::DeviceFileHandle* ml::DeviceFile::OpenReadSync(const char* InPath)
{
	if (not This)
	{
		return nullptr;
	}

	return This->OpenReadSyncImpl(InPath);
}

ml::DeviceFileHandle* ml::DeviceFile::OpenWriteSync(const char* InPath)
{
	if (not This)
	{
		return nullptr;
	}

	return This->OpenWriteSyncImpl(InPath);
}

bool ml::DeviceFile::ReadSync(ml::DeviceFileHandle* InFileHandle, const ml::DeviceFileReadParams& InParams)
{
	if (not This)
	{
		return false;
	}

	return This->ReadSyncImpl(InFileHandle, InParams);
}

bool ml::DeviceFile::WriteSync(ml::DeviceFileHandle* InFileHandle, const ml::DeviceFileWriteParams& InParams)
{
	if (not This)
	{
		return false;
	}

	return This->WriteSyncImpl(InFileHandle, InParams);
}

bool ml::DeviceFile::CloseSync(ml::DeviceFileHandle* InFileHandle)
{
	if (not This)
	{
		return false;
	}

	return This->CloseSyncImpl(InFileHandle);
}

ml::DeviceFileHandle* ml::DeviceFile::CheckAsync(const char* InPath, ml::IDeviceFileEvent* InEvent, uint32 InPriority)
{
	if (not This)
	{
		return nullptr;
	}

	return This->CheckAsyncImpl(InPath, InEvent, InPriority);
}

ml::DeviceFileHandle* ml::DeviceFile::ReadAsync(const char* InPath, const ml::DeviceFileReadParams& InParams, ml::IDeviceFileEvent* InEvent, uint32 InPriority)
{
	if (not This)
	{
		return nullptr;
	}

	return This->ReadAsyncImpl(InPath, InParams, InEvent, InPriority);
}

ml::DeviceFileHandle* ml::DeviceFile::WriteAsync(const char* InPath, const ml::DeviceFileWriteParams& InParams, ml::IDeviceFileEvent* InEvent, uint32 InPriority)
{
	if (not This)
	{
		return nullptr;
	}

	return This->WriteAsyncImpl(InPath, InParams, InEvent, InPriority);
}

ml::DeviceFileHandle* ml::DeviceFile::OpenReadAsync(const char* InPath)
{
	if (not This)
	{
		return nullptr;
	}

	return This->OpenReadAsyncImpl(InPath);
}

ml::DeviceFileHandle* ml::DeviceFile::OpenWriteAsync(const char* InPath)
{
	if (not This)
	{
		return nullptr;
	}

	return This->OpenWriteAsyncImpl(InPath);
}

bool ml::DeviceFile::ReadAsync(ml::DeviceFileHandle* InFileHandle, const ml::DeviceFileReadParams& InParams, ml::IDeviceFileEvent* InEvent, uint32 InPriority)
{
	if (not This)
	{
		return false;
	}

	return This->ReadAsyncImpl(InFileHandle, InParams, InEvent, InPriority);
}

bool ml::DeviceFile::WriteAsync(ml::DeviceFileHandle* InFileHandle, const ml::DeviceFileWriteParams& InParams, ml::IDeviceFileEvent* InEvent, uint32 InPriority)
{
	if (not This)
	{
		return false;
	}

	return This->WriteAsyncImpl(InFileHandle, InParams, InEvent, InPriority);
}

bool ml::DeviceFile::CancelAsync(ml::DeviceFileHandle* InFileHandle)
{
	if (not This)
	{
		return false;
	}

	return This->CancelAsyncImpl(InFileHandle);
}

bool ml::DeviceFile::CloseAsync(ml::DeviceFileHandle* InFileHandle)
{
	if (not This)
	{
		return false;
	}

	return This->CloseAsyncImpl(InFileHandle);
}

bool ml::DeviceFile::IsBusyAsync(ml::DeviceFileHandle* InFileHandle)
{
	if (not InFileHandle)
	{
		return false;
	}

	return InFileHandle->bBusy;
}

bool ml::DeviceFile::GetRealFile(mm::Str256& InOutPath)
{
	if (not This)
	{
		return false;
	}

	return This->GetRealFileImpl(InOutPath);
}

void ml::DeviceFile::EnumFiles(const char* InPath, const ml::DeviceFileEnumParams& InParams, mm::Vector<mm::Str256>& OutFiles)
{
	if (not This)
	{
		return;
	}

	return This->EnumFilesImpl(InPath, InParams, OutFiles);
}

void ml::DeviceFile::FlushSave()
{
	if (not This)
	{
		return;
	}

	MM_SCOPED_LOCK(This->SaveTransactionLock);

	for (::HANDLE SaveTransaction : This->SaveTransactions)
	{
		::CommitTransaction(SaveTransaction);
	}

	This->SaveTransactions.Clear();
}

ml::DeviceFile::DeviceFile(const char* InName, ml::WorkObj* InParent)
	: ml::WorkObj(InName, InParent, 4)
{
	MemHandle = mm::CreateMemSection(ml::Mem_System, 0x50000, 128, "FileDevMem", mm::MemSectionFlag_Multithread);

	ZlibArenaBuffer = mm::Malloc(MM_TAG_ALLOC(ml::Mem_System), ZLIB_ARENA_BUFFER_SIZE * SetupParams.ThreadCount);
	ZlibReadBuffer = mm::Malloc(MM_TAG_ALLOC(ml::Mem_System), ZLIB_READ_BUFFER_SIZE * SetupParams.ThreadCount);

	if (SetupParams.ArchiveManifestFileName and SetupParams.ArchiveDataFileName)
	{
		ArchiveMemHandle = mm::CreateMemSection(ml::Mem_System, 0xA00000, 128, "FileArcMem", mm::MemSectionFlag_Multithread);

		ml::DeviceFileReadParams ReadParams;

		ReadParams.MemHandle = ArchiveMemHandle;

		void* ArchiveManifestData;
		uint64 ArchiveManifestSize;

		if (ReadSyncImpl(SetupParams.ArchiveManifestFileName, ReadParams, &ArchiveManifestData, &ArchiveManifestSize))
		{
			ArchiveManifest = mm::New<ml::ArchiveManifest>(MM_TAG_ALLOC(ArchiveMemHandle), ArchiveMemHandle, ArchiveManifestData);

			mm::Str256 FilePath = RootPaths[ml::DeviceFilePathType_Rom];

			FilePath.Append('/');
			FilePath.Append(SetupParams.ArchiveDataFileName);

			ArchiveSyncPlatformHandle = ::CreateFileA(FilePath, GENERIC_READ, FILE_SHARE_READ, nullptr, OPEN_EXISTING, FILE_ATTRIBUTE_NORMAL, nullptr);
			MM_ASSERT(ArchiveSyncPlatformHandle != INVALID_HANDLE_VALUE);

			ArchiveAsyncPlatformHandle = ::CreateFileA(FilePath, GENERIC_READ, FILE_SHARE_READ, nullptr, OPEN_EXISTING, FILE_ATTRIBUTE_NORMAL | FILE_FLAG_OVERLAPPED, nullptr);
			MM_ASSERT(ArchiveAsyncPlatformHandle != INVALID_HANDLE_VALUE);
		}
		else
		{
			mm::DeleteMemSection(ArchiveMemHandle);

			ArchiveMemHandle = mm::MemHandle();
		}
	}

	mm::Mem::Set(AsyncIoEventHandles, INVALID_HANDLE_VALUE);

	for (uint32 i = 0; i < SetupParams.ThreadCount; ++i)
	{
		JobThreads[i] = mm::Thread::Create(ml::WorkUtil::GetWorkMem(), mm::Str32::Format("DevFileThread(%d)", i), false, mm::ThreadCallback(this, &ml::DeviceFile::JobThreadEntry), 0x10000, ml::WorkCpu::GetWorkCpu(), mm::ThreadPriority_Low);
		AsyncIoEventHandles[i] = ::CreateEventA(nullptr, true, false, nullptr);
	}

	for (uint32 i = 0; i < SetupParams.ThreadCount; ++i)
	{
		JobThreads[i]->Resume();
	}
}

ml::DeviceFile::~DeviceFile()
{
	bShuttingDown = true;
	JobSemaphore.Notify(SetupParams.ThreadCount);

	for (uint32 i = 0; i < SetupParams.ThreadCount; ++i)
	{
		JobThreads[i]->Join();
		JobThreads[i]->Release();

		::CloseHandle(AsyncIoEventHandles[i]);
	}

	for (ml::DeviceFileJob* Job : PendingJobs)
	{
		CloseImpl(*Job->FileHandle);
		CleanupImpl(*Job->FileHandle);
	}

	for (ml::DeviceFileJob* Job : CompletedJobs)
	{
		CloseImpl(*Job->FileHandle);
		CleanupImpl(*Job->FileHandle);
	}

	for (::HANDLE SaveTransaction : SaveTransactions)
	{
		::CloseHandle(SaveTransaction);
	}

	if (ArchiveManifest)
	{
		mm::Delete(ArchiveMemHandle, ArchiveManifest);

		::CloseHandle(ArchiveSyncPlatformHandle);
		::CloseHandle(ArchiveAsyncPlatformHandle);

		mm::DeleteMemSection(ArchiveMemHandle);
	}

	mm::Free(ml::Mem_System, ZlibReadBuffer);
	mm::Free(ml::Mem_System, ZlibArenaBuffer);
	mm::DeleteMemSection(MemHandle);

	MM_ASSERT(FileHandlePool.GetSize() == 0);
}

void ml::DeviceFile::Tail()
{
	mm::InlineVector<ml::DeviceFileJob*, 640> FrameCompletedJobs;

	CompletedJobsLock.Enter();

	FrameCompletedJobs.Resize(CompletedJobs.GetSize());

	mm::Mem::CopyN(FrameCompletedJobs.GetData(), CompletedJobs.GetData(), CompletedJobs.GetSize());

	CompletedJobs.Clear();

	CompletedJobsLock.Leave();

	for (uint32 i = 0; i < FrameCompletedJobs.GetSize(); ++i)
	{
		ml::DeviceFileJob* Job = FrameCompletedJobs[i];
		ml::DeviceFileHandle* FileHandle = Job->FileHandle;

		if (ml::IDeviceFileEvent* Event = Job->Event)
		{
			FileHandle->bEvent = true;

			if (not FileHandle->bCancel)
			{
				ml::DeviceFileEventInfo EventInfo;

				if (Job->Type == ml::DeviceFileJobType_Read)
				{
					if (FileHandle->bSuccess)
					{
						EventInfo.Result = ml::DeviceFileResult_ReadSuccess;
					}
					else
					{
						EventInfo.Result = ml::DeviceFileResult_ReadFail;
					}

					EventInfo.Buffer = FileHandle->ReadBuffer;
					EventInfo.Size = FileHandle->ReadOrWriteSize;
					EventInfo.MemHandle = Job->ReadParams.MemHandle;
				}
				else if (Job->Type == ml::DeviceFileJobType_Write)
				{
					if (FileHandle->bSuccess)
					{
						EventInfo.Result = ml::DeviceFileResult_WriteSuccess;
					}
					else
					{
						EventInfo.Result = ml::DeviceFileResult_WriteFail;
					}

					EventInfo.Size = FileHandle->ReadOrWriteSize;
				}
				else if (Job->Type == ml::DeviceFileJobType_Check)
				{
					if (FileHandle->bSuccess)
					{
						EventInfo.Result = ml::DeviceFileResult_CheckSuccess;
					}
					else
					{
						EventInfo.Result = ml::DeviceFileResult_CheckFail;
					}

					EventInfo.Size = FileHandle->FileSize;
				}

				EventInfo.FileHandle = FileHandle;

				Event->IDeviceFileEvent_OnFileEvent(EventInfo);
			}

			FileHandle->bEvent = false;
		}

		if (FileHandle->bRelease)
		{
			CloseImpl(*FileHandle);
		}

		CleanupImpl(*FileHandle);

		mm::Delete(MemHandle, Job);
	}
}

bool ml::DeviceFile::StandbyLogout()
{
	if (not Children.IsEmpty())
	{
		return false;
	}

	if (ml::WorkSystem::GetPtr())
	{
		return false;
	}

	return ml::WorkObj::StandbyLogout();
}

void ml::DeviceFile::PlatformEnumFilesImpl(mm::Str256& InPlatformPath, mm::Str256& InGamePath, bool bInRecursive, mm::Vector<mm::Str256>& OutFiles)
{
	uint32 PlatformPathLength = InPlatformPath.GetLength();
	uint32 GamePathLength = InGamePath.GetLength();

	InPlatformPath.Append('\\');
	InPlatformPath.Append('*');

	::WIN32_FIND_DATA data;
	::HANDLE hFind = ::FindFirstFileA(InPlatformPath, &data);

	if (hFind != INVALID_HANDLE_VALUE)
	{
		do
		{
			if ((data.cFileName[0] == '.' and data.cFileName[1] == '\0') or (data.cFileName[0] == '.' and data.cFileName[1] == '.' and data.cFileName[2] == '\0'))
			{
			}
			else
			{
				InGamePath.SetLength(GamePathLength);
				InGamePath.Append(data.cFileName);

				if (data.dwFileAttributes & FILE_ATTRIBUTE_DIRECTORY)
				{
					if (bInRecursive)
					{
						InPlatformPath.SetLength(PlatformPathLength);
						InPlatformPath.Append(data.cFileName);
						InGamePath.Append('/');

						PlatformEnumFilesImpl(InPlatformPath, InGamePath, bInRecursive, OutFiles);
					}
				}
				else if (not OutFiles.Contains(InGamePath))
				{
					OutFiles.Add(InGamePath);
				}
			}
		}
		while (::FindNextFileA(hFind, &data));

		::FindClose(hFind);
	}

	InPlatformPath.SetLength(PlatformPathLength);
	InGamePath.SetLength(GamePathLength);
}

bool ml::DeviceFile::PlatformReadImpl(ml::DeviceFileHandle& InFileHandle, uint64 InOffset, uint64 InSize, void* InBuffer, bool bInAsync)
{
	::LARGE_INTEGER ReadOffset;

	ReadOffset.QuadPart = InOffset;

	::OVERLAPPED* Overlapped = mm::PtrCast<::OVERLAPPED>(InFileHandle.Overlapped);

	mm::Mem::ZeroN(Overlapped, 1);

	Overlapped->Offset = ReadOffset.LowPart;
	Overlapped->OffsetHigh = ReadOffset.HighPart;

	if (bInAsync)
	{
		Overlapped->hEvent = AsyncIoEventHandles[ThreadIndex - 1];

		InFileHandle.bPlatformIO = true;
	}

	::DWORD BytesRead;
	::BOOL ReadResult = ::ReadFile(InFileHandle.Handle, InBuffer, InSize, bInAsync ? nullptr : &BytesRead, Overlapped);

	if (bInAsync)
	{
		bool bPending = ::GetLastError() == ERROR_IO_PENDING;

		if (ReadResult or bPending)
		{
			if (bPending)
			{
				::WaitForSingleObject(Overlapped->hEvent, INFINITE);
			}

			InFileHandle.bPlatformIO = false;

			if (InFileHandle.bCancel)
			{
				return false;
			}

			if (not ::GetOverlappedResult(InFileHandle.Handle, Overlapped, &BytesRead, false))
			{
				mm::Log::Error("DeviceFile", "GetOverlappedResult failed for %s", InFileHandle.Path);

				return false;
			}
		}
		else
		{
			InFileHandle.bPlatformIO = false;

			mm::Log::Error("DeviceFile", "ReadFile failed for %s", InFileHandle.Path);

			return false;
		}
	}
	else
	{
		if (not ReadResult)
		{
			mm::Log::Error("DeviceFile", "ReadFile failed for %s", InFileHandle.Path);

			return false;
		}
	}

	if (BytesRead != InSize)
	{
		mm::Log::Error("DeviceFile", "Incorrect amount of bytes read for %s", InFileHandle.Path);

		return false;
	}

	InFileHandle.ReadOrWriteSize = BytesRead;

	return true;
}

bool ml::DeviceFile::PlatformWriteImpl(ml::DeviceFileHandle& InFileHandle, uint64 InOffset, uint64 InSize, const void* InBuffer, bool bInAsync)
{
	::LARGE_INTEGER WriteOffset;

	WriteOffset.QuadPart = InOffset;

	::OVERLAPPED* Overlapped = mm::PtrCast<::OVERLAPPED>(InFileHandle.Overlapped);

	mm::Mem::ZeroN(Overlapped, 1);

	Overlapped->Offset = WriteOffset.LowPart;
	Overlapped->OffsetHigh = WriteOffset.HighPart;

	if (bInAsync)
	{
		Overlapped->hEvent = AsyncIoEventHandles[ThreadIndex - 1];

		InFileHandle.bPlatformIO = true;
	}

	::DWORD BytesWritten;
	::BOOL WriteResult = ::WriteFile(InFileHandle.Handle, InBuffer, InSize, bInAsync ? nullptr : &BytesWritten, Overlapped);

	if (bInAsync)
	{
		bool bPending = ::GetLastError() == ERROR_IO_PENDING;

		if (WriteResult or bPending)
		{
			if (bPending)
			{
				::WaitForSingleObject(Overlapped->hEvent, INFINITE);
			}

			InFileHandle.bPlatformIO = false;

			if (InFileHandle.bCancel)
			{
				return false;
			}

			if (not ::GetOverlappedResult(InFileHandle.Handle, Overlapped, &BytesWritten, false))
			{
				mm::Log::Error("DeviceFile", "GetOverlappedResult failed for %s", InFileHandle.Path);

				return false;
			}
		}
		else
		{
			InFileHandle.bPlatformIO = false;

			mm::Log::Error("DeviceFile", "WriteFile failed for %s", InFileHandle.Path);

			return false;
		}
	}
	else
	{
		if (not WriteResult)
		{
			mm::Log::Error("DeviceFile", "WriteFile failed for %s", InFileHandle.Path);

			return false;
		}
	}

	if (BytesWritten != InSize)
	{
		mm::Log::Error("DeviceFile", "Incorrect amount of bytes written for %s", InFileHandle.Path);

		return false;
	}

	InFileHandle.FileSize = mm::Math::Max(InFileHandle.FileSize, InOffset + BytesWritten);
	InFileHandle.ReadOrWriteSize = BytesWritten;

	return true;
}

bool ml::DeviceFile::OpenReadImpl(ml::DeviceFileHandle& InFileHandle, bool bInAsync, uint64* OutFileSize, mm::Str256* OutPlatformPath)
{
	ml::DeviceFilePathType PathType = GamePathToPlatformPath(InFileHandle.Path);

	mm::Str256 PlatformPath = mm::Str256::Concat(RootPaths[PathType], NormalizePlatformPath(InFileHandle.Path));
	bool bLooseFile = ::GetFileAttributesA(PlatformPath) != INVALID_FILE_ATTRIBUTES;

	ml::ArchiveFile ArchiveFile;

	if (PathType == ml::DeviceFilePathType_Rom and not bLooseFile and ArchiveManifest and ArchiveManifest->GetFileInfo(ArchiveFile, InFileHandle.Path))
	{
		if (bInAsync)
		{
			InFileHandle.Handle = ArchiveAsyncPlatformHandle;
		}
		else
		{
			InFileHandle.Handle = ArchiveSyncPlatformHandle;
		}

		InFileHandle.FileOffset = ArchiveFile.Offset;
		InFileHandle.bOpen = true;
		InFileHandle.bArchive = true;

		if (OutFileSize)
		{
			if (ArchiveFile.UncompressedSize)
			{
				*OutFileSize = ArchiveFile.UncompressedSize;
			}
			else
			{
				*OutFileSize = ArchiveFile.Size;
			}
		}

		if (OutPlatformPath)
		{
			*OutPlatformPath = "";
		}
	}
	else
	{
		::DWORD FlagsAndAttributes = FILE_ATTRIBUTE_NORMAL;

		if (bInAsync)
		{
			FlagsAndAttributes |= FILE_FLAG_OVERLAPPED;
		}

		::HANDLE PlatformHandle = ::CreateFileA(PlatformPath, GENERIC_READ, FILE_SHARE_READ, nullptr, OPEN_EXISTING, FlagsAndAttributes, nullptr);

		if (PlatformHandle == INVALID_HANDLE_VALUE)
		{
			return false;
		}

		InFileHandle.Handle = PlatformHandle;
		InFileHandle.FileOffset = 0;
		InFileHandle.bOpen = true;

		if (OutFileSize)
		{
			::LARGE_INTEGER PlatformFileSize;

			if (not ::GetFileSizeEx(PlatformHandle, &PlatformFileSize))
			{
				mm::Log::Error("DeviceFile", "Failed to get file size for %s", InFileHandle.Path);

				::CloseHandle(PlatformHandle);

				return false;
			}

			*OutFileSize = PlatformFileSize.QuadPart;
		}

		if (OutPlatformPath)
		{
			*OutPlatformPath = PlatformPath;
		}
	}

	return true;
}

bool ml::DeviceFile::OpenWriteImpl(ml::DeviceFileHandle& InFileHandle, bool bInAsync, uint64* OutFileSize)
{
	ml::DeviceFilePathType PathType = GamePathToPlatformPath(InFileHandle.Path);

	if (PathType == ml::DeviceFilePathType_Rom)
	{
		return false;
	}

	::DWORD FlagsAndAttributes = FILE_ATTRIBUTE_NORMAL;

	if (bInAsync)
	{
		FlagsAndAttributes |= FILE_FLAG_OVERLAPPED;
	}

	mm::Str256 PlatformPath = RootPaths[PathType];
	mm::Str256 PlatformRelativePath = NormalizePlatformPath(InFileHandle.Path);

	for (uint32 i = 0; i < PlatformRelativePath.GetLength(); ++i)
	{
		PlatformPath.Append(PlatformRelativePath[i]);

		if (PlatformRelativePath[i] == '\\')
		{
			if (not ::CreateDirectoryA(PlatformPath, nullptr))
			{
				if (::GetLastError() != ERROR_ALREADY_EXISTS)
				{
					mm::Log::Error("DeviceFile", "Failed to create directory for %s", InFileHandle.Path);

					return false;
				}
			}
		}
	}

	::HANDLE TransactionHandle = INVALID_HANDLE_VALUE;
	::HANDLE PlatformHandle = INVALID_HANDLE_VALUE;

	if (PathType == ml::DeviceFilePathType_Save)
	{
		TransactionHandle = ::CreateTransaction(nullptr, 0, 0, 0, 0, 0, nullptr);
		PlatformHandle = ::CreateFileTransactedA(PlatformPath, GENERIC_WRITE, FILE_SHARE_WRITE, nullptr, CREATE_ALWAYS, FlagsAndAttributes, nullptr, TransactionHandle, 0, nullptr);
	}
	else
	{
		PlatformHandle = ::CreateFileA(PlatformPath, GENERIC_WRITE, FILE_SHARE_WRITE, nullptr, CREATE_ALWAYS, FlagsAndAttributes, nullptr);
	}

	if (PlatformHandle == INVALID_HANDLE_VALUE)
	{
		if (TransactionHandle != INVALID_HANDLE_VALUE)
		{
			::CloseHandle(TransactionHandle);
		}

		return false;
	}

	InFileHandle.Handle = PlatformHandle;
	InFileHandle.FileOffset = 0;
	InFileHandle.bOpen = true;
	InFileHandle.bWrite = true;

	if (OutFileSize)
	{
		::LARGE_INTEGER PlatformFileSize;

		if (not ::GetFileSizeEx(PlatformHandle, &PlatformFileSize))
		{
			mm::Log::Error("DeviceFile", "Failed to get file size for %s", InFileHandle.Path);

			::CloseHandle(PlatformHandle);

			if (TransactionHandle != INVALID_HANDLE_VALUE)
			{
				::CloseHandle(TransactionHandle);
			}

			return false;
		}

		*OutFileSize = PlatformFileSize.QuadPart;
	}

	if (TransactionHandle != INVALID_HANDLE_VALUE)
	{
		MM_SCOPED_LOCK(SaveTransactionLock);

		SaveTransactions.Add(TransactionHandle);
	}

	return true;
}

bool ml::DeviceFile::CloseImpl(ml::DeviceFileHandle& InFileHandle)
{
	if (not InFileHandle.bOpen)
	{
		return false;
	}

	if (not InFileHandle.bArchive)
	{
		::CloseHandle(InFileHandle.Handle);
	}

	InFileHandle.Handle = nullptr;
	InFileHandle.bOpen = false;

	return true;
}

struct ZlibArenaInfo
{
	void* Buffer;
	uint32 Size;
};

static void* ZlibAlloc(void* InUserData, uint32 InCount, uint32 InSize)
{
	ZlibArenaInfo* ArenaInfo = mm::Cast<ZlibArenaInfo>(InUserData);

	uint32 AllocSize = InCount * InSize;
	uint32 ArenaOffset = mm::Math::AlignUp(ArenaInfo->Size, 4);

	MM_ASSERT(ArenaOffset + AllocSize < ml::DeviceFile::ZLIB_ARENA_BUFFER_SIZE);

	ArenaInfo->Size = ArenaOffset + AllocSize;

	return mm::Mem::Offset(ArenaInfo->Buffer, ArenaOffset);
}

static void ZlibFree(void* InUserData, void* InAddress)
{
}

bool ml::DeviceFile::ReadImpl(ml::DeviceFileHandle& InFileHandle, const ml::DeviceFileReadParams& InParams, bool bInAsync)
{
	uint64 ReadOffset = InFileHandle.FileOffset + InParams.ReadOffset;
	uint64 ReadSize = InParams.ReadSize;

	ml::bin::CompressedBlock BinCompressedBlock = {};

	if (InParams.ReadOffset < InFileHandle.FileSize and (InFileHandle.FileSize - InParams.ReadOffset) > sizeof(ml::bin::CompressedBlock))
	{
		if (not PlatformReadImpl(InFileHandle, ReadOffset, sizeof(ml::bin::CompressedBlock), &BinCompressedBlock, bInAsync))
		{
			return false;
		}
	}

	if (BinCompressedBlock.Magic == ml::bin::COMPRESSED_BLOCK_MAGIC)
	{
		if (ReadSize == 0)
		{
			ReadSize = BinCompressedBlock.UncompressedSize;
		}
		else
		{
			MM_ASSERT(ReadSize <= BinCompressedBlock.UncompressedSize);
		}
	}
	else
	{
		if (ReadSize == 0)
		{
			ReadSize = InFileHandle.FileSize - InParams.ReadOffset;
		}
	}

	if (InParams.Buffer)
	{
		InFileHandle.ReadBuffer = InParams.Buffer;

		if (ReadSize > InParams.BufferSize)
		{
			mm::Log::Error("DeviceFile", "Read buffer overflow for %s", InFileHandle.Path);

			ReadSize = InParams.BufferSize;
		}
	}
	else if (InParams.MemHandle)
	{
		InFileHandle.ReadMemHandle = InParams.MemHandle;
		InFileHandle.ReadBuffer = mm::Malloc(MM_TAG_ALLOC(InParams.MemHandle, InFileHandle.Path), ReadSize);
	}
	else
	{
		mm::Log::Error("DeviceFile", "Invalid buffer for %s", InFileHandle.Path);

		return false;
	}

	if (BinCompressedBlock.Magic == ml::bin::COMPRESSED_BLOCK_MAGIC)
	{
		mm::AutoFreePtr<void> SyncBuffer;
		void* ArenaBuffer = nullptr;
		void* TempBuffer = nullptr;

		if (bInAsync)
		{
			ArenaBuffer = mm::Mem::Stride(ZlibArenaBuffer, ZLIB_ARENA_BUFFER_SIZE, ThreadIndex - 1);
			TempBuffer = mm::Mem::Stride(ZlibReadBuffer, ZLIB_READ_BUFFER_SIZE, ThreadIndex - 1);
		}
		else
		{
			uint32 TempBufferSize = mm::Math::Min(BinCompressedBlock.CompressedSize, ZLIB_READ_BUFFER_SIZE);

			SyncBuffer = mm::AutoFreePtr(ml::Mem_System, mm::Malloc(MM_TAG_ALLOC(ml::Mem_System), ZLIB_ARENA_BUFFER_SIZE + TempBufferSize));
			ArenaBuffer = SyncBuffer;
			TempBuffer = mm::Mem::Offset(SyncBuffer.Get(), ZLIB_ARENA_BUFFER_SIZE);
		}

		ZlibArenaInfo ZlibArenaInfo;

		ZlibArenaInfo.Buffer = ArenaBuffer;
		ZlibArenaInfo.Size = 0;

		::zng_stream ZlibStream = {};
		ZlibStream.zalloc = ZlibAlloc;
		ZlibStream.zfree = ZlibFree;
		ZlibStream.opaque = &ZlibArenaInfo;

		if (zng_inflateInit(&ZlibStream) != Z_OK)
		{
			mm::Log::Error("DeviceFile", "inflateInit failed for %s", InFileHandle.Path);

			return false;
		}

		ZlibStream.avail_out = ReadSize;
		ZlibStream.next_out = mm::Cast<uint8>(InFileHandle.ReadBuffer);

		bool bEnd = false;

		do
		{
			uint32 BlockSize = mm::Math::Min(BinCompressedBlock.CompressedSize - (uint32)ZlibStream.total_in, ZLIB_READ_BUFFER_SIZE);

			if (not PlatformReadImpl(InFileHandle, ReadOffset + sizeof(ml::bin::CompressedBlock) + ZlibStream.total_in, BlockSize, TempBuffer, bInAsync))
			{
				::zng_inflateEnd(&ZlibStream);

				return false;
			}

			ZlibStream.next_in = mm::Cast<uint8>(TempBuffer);
			ZlibStream.avail_in = BlockSize;

			do
			{
				int32 InflateResult = ::zng_inflate(&ZlibStream, Z_NO_FLUSH);

				if (InFileHandle.bCancel)
				{
					::zng_inflateEnd(&ZlibStream);

					return false;
				}

				if (InflateResult == Z_STREAM_END or ZlibStream.avail_out == 0)
				{
					bEnd = true;

					break;
				}
				else if (InflateResult != Z_OK)
				{
					mm::Log::Error("DeviceFile", "inflate failed for %s", InFileHandle.Path);

					::zng_inflateEnd(&ZlibStream);

					return false;
				}
			}
			while (ZlibStream.avail_in > 0);
		}
		while (not bEnd);

		::zng_inflateEnd(&ZlibStream);

		InFileHandle.bSuccess = true;
		InFileHandle.ReadOrWriteSize = ZlibStream.total_out;
	}
	else
	{
		if (not PlatformReadImpl(InFileHandle, ReadOffset, ReadSize, InFileHandle.ReadBuffer, bInAsync))
		{
			return false;
		}

		InFileHandle.bSuccess = true;
	}

	return true;
}

bool ml::DeviceFile::WriteImpl(ml::DeviceFileHandle& InFileHandle, const ml::DeviceFileWriteParams& InParams, bool bInAsync)
{
	uint64 WriteOffset = InFileHandle.FileOffset + InParams.WriteOffset;
	uint64 WriteSize = InParams.WriteSize;

	if (not PlatformWriteImpl(InFileHandle, WriteOffset, WriteSize, InParams.Buffer, bInAsync))
	{
		return false;
	}

	InFileHandle.bSuccess = true;

	return true;
}

bool ml::DeviceFile::CleanupImpl(ml::DeviceFileHandle& InFileHandle)
{
	if (InFileHandle.ReadBuffer)
	{
		if (InFileHandle.ReadMemHandle)
		{
			mm::Free(InFileHandle.ReadMemHandle, InFileHandle.ReadBuffer);

			InFileHandle.ReadMemHandle = mm::MemHandle();
		}

		InFileHandle.ReadBuffer = nullptr;
	}

	InFileHandle.bSuccess = false;
	InFileHandle.ReadOrWriteSize = 0;
	InFileHandle.bBusy = false;

	if (InFileHandle.bRelease)
	{
		InFileHandle.bRelease = false;
		InFileHandle.bWrite = false;
		InFileHandle.bArchive = false;
		InFileHandle.Path.Clear();
		InFileHandle.FileSize = 0;
		InFileHandle.FileOffset = 0;

		ReleaseFileHandle(&InFileHandle);
	}

	return true;
}

bool ml::DeviceFile::CheckSyncImpl(const char* InPath, uint64* OutSize)
{
	if (not InPath)
	{
		return false;
	}

	ml::DeviceFileHandle TempHandle;

	TempHandle.bBusy = true;
	TempHandle.Path = InPath;

	if (not OpenReadImpl(TempHandle, false, OutSize, nullptr))
	{
		return false;
	}

	CloseImpl(TempHandle);
	CleanupImpl(TempHandle);

	return true;
}

bool ml::DeviceFile::GetRealFileImpl(mm::Str256& InOutPath)
{
	ml::DeviceFileHandle TempHandle;

	TempHandle.bBusy = true;
	TempHandle.Path = InOutPath;

	if (not OpenReadImpl(TempHandle, false, nullptr, &InOutPath))
	{
		return false;
	}

	CloseImpl(TempHandle);
	CleanupImpl(TempHandle);

	return true;
}

void ml::DeviceFile::EnumFilesImpl(const char* InPath, const ml::DeviceFileEnumParams& InParams, mm::Vector<mm::Str256>& OutFiles)
{
	mm::Str256 Path = InPath;
	ml::DeviceFilePathType PathType = GamePathToPlatformPath(Path);

	if (not Path.EndsWith('/'))
	{
		Path.Append('/');
	}

	if (PathType == ml::DeviceFilePathType_Rom and ArchiveManifest)
	{
		ArchiveManifest->EnumFiles(OutFiles, Path, InParams.bRecursive);
	}

	mm::Str256 PlatformPath = mm::Str256::Concat(RootPaths[PathType], NormalizePlatformPath(Path));

	PlatformEnumFilesImpl(PlatformPath, Path, InParams.bRecursive, OutFiles);

	if (InParams.bPrefix)
	{
		for (mm::Str256& File : OutFiles)
		{
			File.Insert(0, PathPrefixes[PathType]);
		}
	}
}

bool ml::DeviceFile::ReadSyncImpl(const char* InPath, const ml::DeviceFileReadParams& InParams, void** OutReadBuffer, uint64* OutReadSize)
{
	if (not InPath)
	{
		return false;
	}

	ml::DeviceFileHandle TempHandle;
	void* ReadBuffer = nullptr;
	uint64 ReadSize = 0;

	TempHandle.bBusy = true;
	TempHandle.Path = InPath;

	if (OpenReadImpl(TempHandle, false, &TempHandle.FileSize, nullptr))
	{
		if (ReadImpl(TempHandle, InParams, false))
		{
			mm::Swap(ReadBuffer, TempHandle.ReadBuffer);
			mm::Swap(ReadSize, TempHandle.ReadOrWriteSize);
		}

		CloseImpl(TempHandle);
		CleanupImpl(TempHandle);
	}

	if (ReadBuffer)
	{
		if (OutReadBuffer)
		{
			*OutReadBuffer = ReadBuffer;
		}

		if (OutReadSize)
		{
			*OutReadSize = ReadSize;
		}
	}

	return ReadBuffer != nullptr;
}

bool ml::DeviceFile::WriteSyncImpl(const char* InPath, const ml::DeviceFileWriteParams& InParams, uint64* OutWriteSize)
{
	if (not InPath)
	{
		return false;
	}

	ml::DeviceFileHandle TempHandle;
	uint64 WriteSize = 0;
	bool bResult = false;

	TempHandle.bBusy = true;
	TempHandle.Path = InPath;

	if (OpenWriteImpl(TempHandle, false, &TempHandle.FileSize))
	{
		bResult = WriteImpl(TempHandle, InParams, false);

		if (bResult)
		{
			mm::Swap(WriteSize, TempHandle.ReadOrWriteSize);
		}

		CloseImpl(TempHandle);
		CleanupImpl(TempHandle);
	}

	if (OutWriteSize)
	{
		*OutWriteSize = WriteSize;
	}

	return bResult;
}

ml::DeviceFileHandle* ml::DeviceFile::OpenReadSyncImpl(const char* InPath)
{
	ml::DeviceFileHandle* FileHandle = AllocFileHandle();

	if (not FileHandle)
	{
		return nullptr;
	}

	FileHandle->Path = InPath;

	if (not OpenReadImpl(*FileHandle, false, &FileHandle->FileSize, nullptr))
	{
		ReleaseFileHandle(FileHandle);

		return nullptr;
	}

	return FileHandle;
}

ml::DeviceFileHandle* ml::DeviceFile::OpenWriteSyncImpl(const char* InPath)
{
	ml::DeviceFileHandle* FileHandle = AllocFileHandle();

	if (not FileHandle)
	{
		return nullptr;
	}

	FileHandle->Path = InPath;

	if (not OpenWriteImpl(*FileHandle, false, &FileHandle->FileSize))
	{
		ReleaseFileHandle(FileHandle);

		return nullptr;
	}

	return FileHandle;
}

bool ml::DeviceFile::ReadSyncImpl(ml::DeviceFileHandle* InFileHandle, const ml::DeviceFileReadParams& InParams)
{
	MM_ASSERT(InFileHandle);

	if (not InFileHandle->bOpen)
	{
		mm::Log::Error("DeviceFile", "Attempting to use closed handle %p", InFileHandle);

		return false;
	}

	if (InFileHandle->bWrite)
	{
		mm::Log::Error("DeviceFile", "Attempting to use write handle %p", InFileHandle);

		return false;
	}

	return ReadImpl(*InFileHandle, InParams, false);
}

bool ml::DeviceFile::WriteSyncImpl(ml::DeviceFileHandle* InFileHandle, const ml::DeviceFileWriteParams& InParams)
{
	MM_ASSERT(InFileHandle);

	if (not InFileHandle->bOpen)
	{
		mm::Log::Error("DeviceFile", "Attempting to use closed handle %p", InFileHandle);

		return false;
	}

	if (not InFileHandle->bWrite)
	{
		mm::Log::Error("DeviceFile", "Attempting to use read handle %p", InFileHandle);

		return false;
	}

	return WriteImpl(*InFileHandle, InParams, false);
}

bool ml::DeviceFile::CloseSyncImpl(ml::DeviceFileHandle* InFileHandle)
{
	MM_ASSERT(InFileHandle);

	CloseImpl(*InFileHandle);
	CleanupImpl(*InFileHandle);

	return true;
}

ml::DeviceFileHandle* ml::DeviceFile::CheckAsyncImpl(const char* InPath, ml::IDeviceFileEvent* InEvent, uint32 InPriority)
{
	ml::DeviceFileHandle* FileHandle = AllocFileHandle();

	if (not FileHandle)
	{
		return nullptr;
	}

	FileHandle->bBusy = true;
	FileHandle->bRelease = true;
	FileHandle->Path = InPath;

	ml::DeviceFileJob* Job = mm::New<ml::DeviceFileJob>(MM_TAG_ALLOC(MemHandle));

	Job->Type = ml::DeviceFileJobType_Check;
	Job->Priority = InPriority;
	Job->FileHandle = FileHandle;
	Job->Event = InEvent;

	AddPendingJob(Job);

	return FileHandle;
}

ml::DeviceFileHandle* ml::DeviceFile::ReadAsyncImpl(const char* InPath, const ml::DeviceFileReadParams& InParams, ml::IDeviceFileEvent* InEvent, uint32 InPriority)
{
	ml::DeviceFileHandle* FileHandle = AllocFileHandle();

	if (not FileHandle)
	{
		return nullptr;
	}

	FileHandle->bBusy = true;
	FileHandle->bRelease = true;
	FileHandle->Path = InPath;

	ml::DeviceFileJob* Job = mm::New<ml::DeviceFileJob>(MM_TAG_ALLOC(MemHandle));

	Job->Type = ml::DeviceFileJobType_Read;
	Job->Priority = InPriority;
	Job->FileHandle = FileHandle;
	Job->Event = InEvent;
	Job->ReadParams = InParams;

	AddPendingJob(Job);

	return FileHandle;
}

ml::DeviceFileHandle* ml::DeviceFile::WriteAsyncImpl(const char* InPath, const ml::DeviceFileWriteParams& InParams, ml::IDeviceFileEvent* InEvent, uint32 InPriority)
{
	ml::DeviceFileHandle* FileHandle = AllocFileHandle();

	if (not FileHandle)
	{
		return nullptr;
	}

	FileHandle->bBusy = true;
	FileHandle->bRelease = true;
	FileHandle->Path = InPath;

	ml::DeviceFileJob* Job = mm::New<ml::DeviceFileJob>(MM_TAG_ALLOC(MemHandle));

	Job->Type = ml::DeviceFileJobType_Write;
	Job->Priority = InPriority;
	Job->FileHandle = FileHandle;
	Job->Event = InEvent;
	Job->WriteParams = InParams;

	AddPendingJob(Job);

	return FileHandle;
}

ml::DeviceFileHandle* ml::DeviceFile::OpenReadAsyncImpl(const char* InPath)
{
	ml::DeviceFileHandle* FileHandle = AllocFileHandle();

	if (not FileHandle)
	{
		return nullptr;
	}

	FileHandle->Path = InPath;

	if (not OpenReadImpl(*FileHandle, true, &FileHandle->FileSize, nullptr))
	{
		ReleaseFileHandle(FileHandle);

		return nullptr;
	}

	return FileHandle;
}

ml::DeviceFileHandle* ml::DeviceFile::OpenWriteAsyncImpl(const char* InPath)
{
	ml::DeviceFileHandle* FileHandle = AllocFileHandle();

	if (not FileHandle)
	{
		return nullptr;
	}

	FileHandle->Path = InPath;

	if (not OpenWriteImpl(*FileHandle, true, &FileHandle->FileSize))
	{
		ReleaseFileHandle(FileHandle);

		return nullptr;
	}

	return FileHandle;
}

bool ml::DeviceFile::ReadAsyncImpl(ml::DeviceFileHandle* InFileHandle, const ml::DeviceFileReadParams& InParams, ml::IDeviceFileEvent* InEvent, uint32 InPriority)
{
	MM_ASSERT(InFileHandle);

	if (not InFileHandle->bOpen)
	{
		mm::Log::Error("DeviceFile", "Attempting to use closed handle %p", InFileHandle);

		return false;
	}

	if (InFileHandle->bWrite)
	{
		mm::Log::Error("DeviceFile", "Attempting to use write handle %p", InFileHandle);

		return false;
	}

	if (InFileHandle->bRelease)
	{
		mm::Log::Error("DeviceFile", "Attempting to use release handle %p", InFileHandle);

		return false;
	}

	if (InFileHandle->bBusy.Exchange(true))
	{
		mm::Log::Error("DeviceFile", "Attempting to use busy handle %p", InFileHandle);

		return false;
	}

	ml::DeviceFileJob* Job = mm::New<ml::DeviceFileJob>(MM_TAG_ALLOC(MemHandle));

	Job->Type = ml::DeviceFileJobType_Read;
	Job->Priority = InPriority;
	Job->FileHandle = InFileHandle;
	Job->Event = InEvent;
	Job->ReadParams = InParams;

	AddPendingJob(Job);

	return true;
}

bool ml::DeviceFile::WriteAsyncImpl(ml::DeviceFileHandle* InFileHandle, const ml::DeviceFileWriteParams& InParams, ml::IDeviceFileEvent* InEvent, uint32 InPriority)
{
	MM_ASSERT(InFileHandle);

	if (not InFileHandle->bOpen)
	{
		mm::Log::Error("DeviceFile", "Attempting to use closed handle %p", InFileHandle);

		return false;
	}

	if (not InFileHandle->bWrite)
	{
		mm::Log::Error("DeviceFile", "Attempting to use read handle %p", InFileHandle);

		return false;
	}

	if (InFileHandle->bRelease)
	{
		mm::Log::Error("DeviceFile", "Attempting to use release handle %p", InFileHandle);

		return false;
	}

	if (InFileHandle->bBusy.Exchange(true))
	{
		mm::Log::Error("DeviceFile", "Attempting to use busy handle %p", InFileHandle);

		return false;
	}

	ml::DeviceFileJob* Job = mm::New<ml::DeviceFileJob>(MM_TAG_ALLOC(MemHandle));

	Job->Type = ml::DeviceFileJobType_Write;
	Job->Priority = InPriority;
	Job->FileHandle = InFileHandle;
	Job->Event = InEvent;
	Job->WriteParams = InParams;

	AddPendingJob(Job);

	return true;
}

bool ml::DeviceFile::CancelAsyncImpl(ml::DeviceFileHandle* InFileHandle)
{
	MM_ASSERT(InFileHandle);

	if (not InFileHandle->bBusy)
	{
		return false;
	}

	InFileHandle->bCancel = true;

	if (InFileHandle->bPlatformIO)
	{
		::CancelIoEx(InFileHandle->Handle, mm::PtrCast<OVERLAPPED>(InFileHandle->Overlapped));
	}

	while (InFileHandle->bEvent)
	{
		mm::Threading::Spin();
	}

	return true;
}

bool ml::DeviceFile::CloseAsyncImpl(ml::DeviceFileHandle* InFileHandle)
{
	MM_ASSERT(InFileHandle);

	if (InFileHandle->bRelease)
	{
		return false;
	}

	InFileHandle->bRelease = true;

	if (not CancelAsyncImpl(InFileHandle))
	{
		CloseImpl(*InFileHandle);
		CleanupImpl(*InFileHandle);
	}

	return true;
}

void ml::DeviceFile::JobThreadEntry()
{
	ThreadIndex = ThreadCount.Increment();

	while (not bShuttingDown)
	{
		JobSemaphore.Wait();

		if (bShuttingDown)
		{
			break;
		}

		ml::DeviceFileJob* Job = GetPendingJob();

		if (Job)
		{
			ProcessJob(*Job);

			CompletedJobsLock.Enter();
			CompletedJobs.Add(Job);
			CompletedJobsLock.Leave();
		}
	}

	ThreadCount.Decrement();
}

void ml::DeviceFile::AddPendingJob(ml::DeviceFileJob* InJob)
{
	PendingJobsLock.Enter();

	PendingJobs.InsertWhere([InJob](const ml::DeviceFileJob* IterJob)
	{
		return InJob->Priority >= IterJob->Priority;
	}, InJob);

	PendingJobsLock.Leave();

	JobSemaphore.Notify();
}

ml::DeviceFileJob* ml::DeviceFile::GetPendingJob()
{
	MM_SCOPED_LOCK(PendingJobsLock);

	ml::DeviceFileJob* Job = nullptr;

	if (PendingJobs.GetSize() > 0)
	{
		PendingJobs.Remove(PendingJobs.Front(), &Job);
	}

	return Job;
}

void ml::DeviceFile::ProcessJob(ml::DeviceFileJob& InJob)
{
	ml::DeviceFileHandle* FileHandle = InJob.FileHandle;

	if (not FileHandle->bCancel)
	{
		if (not FileHandle->bOpen)
		{
			if (InJob.Type == ml::DeviceFileJobType_Write)
			{
				if (not OpenWriteImpl(*FileHandle, true, &FileHandle->FileSize))
				{
					return;
				}
			}
			else if (InJob.Type == ml::DeviceFileJobType_Read)
			{
				if (not OpenReadImpl(*FileHandle, true, &FileHandle->FileSize, nullptr))
				{
					return;
				}
			}
			else if (InJob.Type == ml::DeviceFileJobType_Check)
			{
				if (not OpenReadImpl(*FileHandle, true, &FileHandle->FileSize, nullptr))
				{
					return;
				}

				FileHandle->bSuccess = true;
			}
		}
	}

	if (not FileHandle->bCancel)
	{
		if (InJob.Type == ml::DeviceFileJobType_Read)
		{
			ReadImpl(*FileHandle, InJob.ReadParams, true);
		}
		else if (InJob.Type == ml::DeviceFileJobType_Write)
		{
			WriteImpl(*FileHandle, InJob.WriteParams, true);
		}
	}

	if (FileHandle->bRelease)
	{
		CloseImpl(*FileHandle);
	}
}

ml::DeviceFileHandle* ml::DeviceFile::AllocFileHandle()
{
	MM_SCOPED_LOCK(FileHandleLock);

	return FileHandlePool.Allocate();
}

void ml::DeviceFile::ReleaseFileHandle(ml::DeviceFileHandle* InFileHandle)
{
	MM_SCOPED_LOCK(FileHandleLock);

	FileHandlePool.Free(InFileHandle);
}
