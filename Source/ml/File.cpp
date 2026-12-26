#include "File.h"

#include "DeviceFile.h"

#include "mm/IAllocator.h"

ml::File::File(mm::MemHandle InMemHandle)
	: mm::RefObj(InMemHandle)
{
}

ml::File::~File()
{
	Reset();
}

void ml::File::IDeviceFileEvent_OnFileEvent(const ml::DeviceFileEventInfo& InInfo)
{
	MM_ASSERT(FileHandle == InInfo.FileHandle);

	if (InInfo.Result == ml::DeviceFileResult_ReadSuccess)
	{
		InInfo.FileHandle->ReadBuffer = nullptr;

		Data = InInfo.Buffer;
		Size = InInfo.Size;
		State = ml::FileState_ReadSuccess;
	}
	else
	{
		State = ml::FileState_ReadFail;
	}

	FileHandle = nullptr;
}

void ml::File::Reset(bool bInKeepData)
{
	if (FileHandle)
	{
		ml::DeviceFile::CancelAsync(FileHandle);

		FileHandle = nullptr;
	}

	if (Data and not bInKeepData)
	{
		mm::Free(MemHandle, Data);
	}

	State = ml::FileState_None;
	MemHandle = nullptr;
	Data = nullptr;
	Size = 0;
}

bool ml::File::ReadAsync(mm::MemHandle InMemHandle, const char* InPath, uint32 InPriority)
{
	Reset();

	Path = InPath;
	MemHandle = InMemHandle;

	ml::DeviceFileReadParams ReadParams;

	ReadParams.MemHandle = InMemHandle;

	FileHandle = ml::DeviceFile::ReadAsync(InPath, ReadParams, this, InPriority);

	if (FileHandle)
	{
		State = ml::FileState_Reading;
	}
	else
	{
		State = ml::FileState_ReadFail;
	}

	return FileHandle != nullptr;
}

bool ml::File::ReadSync(mm::MemHandle InMemHandle, const char* InPath)
{
	Reset();

	Path = InPath;
	MemHandle = InMemHandle;

	ml::DeviceFileReadParams ReadParams;

	ReadParams.MemHandle = InMemHandle;

	if (ml::DeviceFile::ReadSync(InPath, ReadParams, &Data, &Size))
	{
		State = ml::FileState_ReadSuccess;
	}
	else
	{
		State = ml::FileState_ReadFail;
	}

	return Data != nullptr;
}

void* ml::File::GetData() const
{
	return Data;
}

uint64 ml::File::GetSize() const
{
	return Size;
}

const char* ml::File::GetPath() const
{
	return Path;
}

bool ml::File::IsReadSuccess() const
{
	return State == ml::FileState_ReadSuccess;
}

bool ml::File::IsReadFail() const
{
	return State == ml::FileState_ReadFail;
}

bool ml::File::IsRead() const
{
	return FileHandle != nullptr;
}
