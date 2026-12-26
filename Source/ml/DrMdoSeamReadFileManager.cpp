#include "DrMdoSeamReadFileManager.h"

#include "DeviceFile.h"
#include "DrManager.h"

ml::DrMdoSeamReadFileManager::DrMdoSeamReadFileManager()
{
	Flags.Set(ml::DrMdoSeamReadFileManagerFlag_OpenMode);
}

ml::DrMdoSeamReadFileManager::~DrMdoSeamReadFileManager()
{
	Finalize();
}

void ml::DrMdoSeamReadFileManager::IDeviceFileEvent_OnFileEvent(const ml::DeviceFileEventInfo& InInfo)
{
	if (InInfo.Result != ml::DeviceFileResult_ReadSuccess)
	{
		return;
	}

	int32 FileHandleIndex = NO_INDEX;

	for (uint32 i = 0; i < ml::SEAM_READ_MAX; ++i)
	{
		if (FileHandles[i] == InInfo.FileHandle)
		{
			FileHandleIndex = i;

			break;
		}
	}

	if (FileHandleIndex == NO_INDEX)
	{
		return;
	}

	CompletedFileHandles.Set(FileHandleIndex);

	if (Flags.Test(ml::DrMdoSeamReadFileManagerFlag_ReadMode))
	{
		FileHandles[FileHandleIndex] = nullptr;
	}
}

void ml::DrMdoSeamReadFileManager::Initialize(const char* InStreamingFilePath, bool bInPersistentFileHandles)
{
	StreamingFilePath = InStreamingFilePath;
	Flags.Set(ml::DrMdoSeamReadFileManagerFlag_OpenMode, bInPersistentFileHandles);
	Flags.Set(ml::DrMdoSeamReadFileManagerFlag_ReadMode, not bInPersistentFileHandles);
}

void ml::DrMdoSeamReadFileManager::Finalize()
{
	ActiveFileHandles.Clear();
	CompletedFileHandles.Clear();

	if (Flags.Test(ml::DrMdoSeamReadFileManagerFlag_OpenInit))
	{
		for (uint32 i = 0; i < ml::SEAM_READ_MAX; ++i)
		{
			if (FileHandles[i])
			{
				ml::DeviceFile::CloseAsync(FileHandles[i]);

				FileHandles[i] = nullptr;
			}
		}

		Flags.Clear(ml::DrMdoSeamReadFileManagerFlag_OpenInit);
	}
	else if (Flags.Test(ml::DrMdoSeamReadFileManagerFlag_ReadInit))
	{
		for (uint32 i = 0; i < ml::SEAM_READ_MAX; ++i)
		{
			if (FileHandles[i])
			{
				ml::DeviceFile::CancelAsync(FileHandles[i]);

				FileHandles[i] = nullptr;
			}
		}

		Flags.Clear(ml::DrMdoSeamReadFileManagerFlag_ReadInit);
	}
}

void ml::DrMdoSeamReadFileManager::Update()
{
	Flags.Clear(ml::DrMdoSeamReadFileManagerFlag_OpenInitFail);

	if (Flags.Test(ml::DrMdoSeamReadFileManagerFlag_OpenMode) and not Flags.Test(ml::DrMdoSeamReadFileManagerFlag_OpenInit))
	{
		InitializeOpenMode();
	}
	else if (Flags.Test(ml::DrMdoSeamReadFileManagerFlag_ReadMode) and not Flags.Test(ml::DrMdoSeamReadFileManagerFlag_ReadInit))
	{
		InitializeReadMode();
	}
}

void ml::DrMdoSeamReadFileManager::InitializeOpenMode()
{
	Finalize();

	if (Flags.Test(ml::DrMdoSeamReadFileManagerFlag_OpenMode))
	{
		bool bFailed = false;

		for (uint32 i = 0; i < ml::SEAM_READ_MAX; ++i)
		{
			if (not FileHandles[i])
			{
				FileHandles[i] = ml::DeviceFile::OpenReadAsync(StreamingFilePath);

				if (not FileHandles[i])
				{
					bFailed = true;

					break;
				}
			}
		}

		if (bFailed)
		{
			Flags.Set(ml::DrMdoSeamReadFileManagerFlag_OpenInitFail);
		}
		else
		{
			Flags.Set(ml::DrMdoSeamReadFileManagerFlag_OpenInit);
		}
	}
}

void ml::DrMdoSeamReadFileManager::InitializeReadMode()
{
	Finalize();

	if (Flags.Test(ml::DrMdoSeamReadFileManagerFlag_ReadMode))
	{
		Flags.Set(ml::DrMdoSeamReadFileManagerFlag_ReadInit);
	}
}

bool ml::DrMdoSeamReadFileManager::IsReadCompleted(uint32 InChannelIndex) const
{
	return CompletedFileHandles.Test(InChannelIndex);
}

void ml::DrMdoSeamReadFileManager::AcknowledgeReadCompleted(uint32 InChannelIndex)
{
	ActiveFileHandles.Clear(InChannelIndex);
}

bool ml::DrMdoSeamReadFileManager::IsReading() const
{
	if (Flags.Test(ml::DrMdoSeamReadFileManagerFlag_OpenInit))
	{
		for (uint32 i = 0; i < ml::SEAM_READ_MAX; ++i)
		{
			if (ml::DeviceFile::IsBusyAsync(FileHandles[i]))
			{
				return true;
			}
		}
	}
	else if (Flags.Test(ml::DrMdoSeamReadFileManagerFlag_ReadInit))
	{
		for (uint32 i = 0; i < ml::SEAM_READ_MAX; ++i)
		{
			if (FileHandles[i])
			{
				return true;
			}
		}
	}

	return false;
}

bool ml::DrMdoSeamReadFileManager::CanRead() const
{
	return not Flags.Test(ml::DrMdoSeamReadFileManagerFlag_OpenInitFail);
}

int32 ml::DrMdoSeamReadFileManager::GetFreeFileHandleIndex()
{
	if (Flags.Test(ml::DrMdoSeamReadFileManagerFlag_OpenMode))
	{
		for (uint32 i = 0; i < ml::SEAM_READ_MAX; ++i)
		{
			if (not ActiveFileHandles.Test(i) and not ml::DeviceFile::IsBusyAsync(FileHandles[i]))
			{
				return i;
			}
		}
	}
	else if (Flags.Test(ml::DrMdoSeamReadFileManagerFlag_ReadMode))
	{
		for (uint32 i = 0; i < ml::SEAM_READ_MAX; ++i)
		{
			if (not ActiveFileHandles.Test(i) and not ml::DeviceFile::IsBusyAsync(FileHandles[i]))
			{
				return i;
			}
		}
	}

	return NO_INDEX;
}

uint32 ml::DrMdoSeamReadFileManager::GetAvailableReadCount()
{
	uint32 AvailableReadCount = 0;

	if (Flags.Test(ml::DrMdoSeamReadFileManagerFlag_OpenMode))
	{
		for (uint32 i = 0; i < ml::SEAM_READ_MAX; ++i)
		{
			if (not ActiveFileHandles.Test(i) and not ml::DeviceFile::IsBusyAsync(FileHandles[i]))
			{
				AvailableReadCount++;
			}
		}
	}
	else if (Flags.Test(ml::DrMdoSeamReadFileManagerFlag_ReadMode))
	{
		for (uint32 i = 0; i < ml::SEAM_READ_MAX; ++i)
		{
			if (not ActiveFileHandles.Test(i) and not FileHandles[i])
			{
				AvailableReadCount++;
			}
		}
	}

	return AvailableReadCount;
}

bool ml::DrMdoSeamReadFileManager::Read(uint32& OutChannelIndex, uint32 InOffset, uint32 InSize, void* InReadBuffer, uint32 InReadBufferSize)
{
	int32 FileHandleIndex = GetFreeFileHandleIndex();

	if (FileHandleIndex == NO_INDEX)
	{
		return false;
	}

	CompletedFileHandles.Clear(FileHandleIndex);
	ActiveFileHandles.Set(FileHandleIndex);

	uint32 ReadPriority = ml::DrManager::Get().GetSeamFileReadPriority();

	ml::DeviceFileReadParams ReadParams;

	ReadParams.Buffer = InReadBuffer;
	ReadParams.BufferSize = InReadBufferSize;
	ReadParams.ReadOffset = InOffset;
	ReadParams.ReadSize = InSize;

	if (Flags.Test(ml::DrMdoSeamReadFileManagerFlag_OpenMode))
	{
		ml::DeviceFile::ReadAsync(FileHandles[FileHandleIndex], ReadParams, this, ReadPriority);
	}
	else if (Flags.Test(ml::DrMdoSeamReadFileManagerFlag_ReadMode))
	{
		FileHandles[FileHandleIndex] = ml::DeviceFile::ReadAsync(StreamingFilePath, ReadParams, this, ReadPriority);
	}

	OutChannelIndex = FileHandleIndex;

	return true;
}
