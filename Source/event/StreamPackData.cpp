#include "StreamPackData.h"

#include "ml/DeviceFile.h"

event::StreamPackData::StreamPackData()
{
}

event::StreamPackData::~StreamPackData()
{
	Unload();
}

void event::StreamPackData::IDeviceFileEvent_OnFileEvent(const ml::DeviceFileEventInfo& InInfo)
{
	if (InInfo.Result == ml::DeviceFileResult_ReadSuccess)
	{
		Flags.Clear(event::StreamPackDataFlag_Read);
	}
}

void event::StreamPackData::Load(const char* InPath)
{
	Close();

	Flags.Clear();
	Path = InPath;
}

void event::StreamPackData::Unload()
{
	Close();

	Flags.Clear();
	Path.Clear();
}

bool event::StreamPackData::Open()
{
	FileHandle = ml::DeviceFile::OpenReadAsync(Path);

	return FileHandle;
}

void event::StreamPackData::Close()
{
	if (FileHandle)
	{
		ml::DeviceFile::CloseAsync(FileHandle);

		FileHandle = nullptr;
	}
}

bool event::StreamPackData::Read(void* InBuffer, uint32 InSize, uint32 InOffset)
{
	Flags.Set(event::StreamPackDataFlag_Read);

	ml::DeviceFileReadParams Params;

	Params.Buffer = InBuffer;
	Params.BufferSize = InSize;
	Params.ReadSize = InSize;
	Params.ReadOffset = InOffset;

	return ml::DeviceFile::ReadAsync(FileHandle, Params, this, ml::FILE_PRIO_MIN + 1);
}

bool event::StreamPackData::IsBusy() const
{
	if (Flags.Test(event::StreamPackDataFlag_Read))
	{
		return true;
	}

	if (ml::DeviceFile::IsBusyAsync(FileHandle))
	{
		return true;
	}

	return false;
}

bool event::StreamPackData::IsLoaded() const
{
	if (not FileHandle)
	{
		return false;
	}

	return not IsBusy();
}
