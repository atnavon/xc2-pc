#include "GfGameLoad.h"

#include "GfDataSave.h"
#include "GfGameSave.h"
#include "GfSaveData.h"

#include "ml/DeviceFile.h"

#include "mm/Path.h"

GfGameLoad::GfGameLoad(uint32 InSlotIndex)
{
	SlotIndex = InSlotIndex;
}

GfGameLoad::GfGameLoad(const char* InFileName)
{
}

GfGameLoad::~GfGameLoad()
{
}

void GfGameLoad::IDeviceFileEvent_OnFileEvent(const ml::DeviceFileEventInfo& InInfo)
{
	if (AsyncFileHandle == InInfo.FileHandle)
	{
		if (InInfo.Result == ml::DeviceFileResult_ReadSuccess)
		{
			FileReadSize = InInfo.Size;
		}
		else
		{
			FileReadSize = 0;
		}

		AsyncFileHandle = nullptr;

		if (Mode == GfGameLoadMode_Async)
		{
			End();

			Mode = GfGameLoadMode_None;
		}
	}
}

void GfGameLoad::LoadGame(GfSaveData* InSaveData, GfGameLoadMode InMode)
{
	MM_ASSERT(InMode != GfGameLoadMode_None);

	Mode = InMode;

	SetupGame(InSaveData);
	Dispatch(GfDataSave::GetGamePath(SlotIndex), InMode != GfGameLoadMode_Block);

	if (InMode == GfGameLoadMode_MicroThread)
	{
		WaitMicroThread();
	}

	if (InMode != GfGameLoadMode_Async)
	{
		End();

		Mode = GfGameLoadMode_None;
	}
}

void GfGameLoad::LoadOptions(GfOptionsData* InOptionsData, GfGameLoadMode InMode)
{
	MM_ASSERT(InMode != GfGameLoadMode_None);

	Mode = InMode;

	SetupOptions(InOptionsData);
	Dispatch(GfDataSave::GetOptionsPath(), InMode != GfGameLoadMode_Block);

	if (InMode == GfGameLoadMode_MicroThread)
	{
		WaitMicroThread();
	}

	if (InMode != GfGameLoadMode_Async)
	{
		End();

		Mode = GfGameLoadMode_None;
	}
}

void GfGameLoad::SetupGame(GfSaveData* InSaveData)
{
	SaveData = InSaveData;
	SaveData->System.Magic = 0;

	TempSaveBuffer = mm::New<GfSaveData>(MM_TAG_ALLOC(GfMem_Program));
	TempSaveBuffer->System.Magic = 0;

	FileReadBuffer = TempSaveBuffer;
	FileReadBufferSize = sizeof(GfSaveData);
}

void GfGameLoad::SetupOptions(GfOptionsData* InOptionsData)
{
	OptionsData = InOptionsData;
	OptionsData->Magic = 0;

	TempOptionsBuffer = mm::New<GfOptionsData>(MM_TAG_ALLOC(GfMem_Program));
	TempOptionsBuffer->Magic = 0;

	FileReadBuffer = TempOptionsBuffer;
	FileReadBufferSize = sizeof(GfOptionsData);
}

void GfGameLoad::Dispatch(const char* InPath, bool bInAsync)
{
	ml::DeviceFileReadParams ReadParams;

	ReadParams.Buffer = FileReadBuffer;
	ReadParams.BufferSize = FileReadBufferSize;

	if (bInAsync)
	{
		AsyncFileHandle = ml::DeviceFile::ReadAsync(InPath, ReadParams, this);
	}
	else
	{
		uint64 ReadSize;

		ml::DeviceFile::ReadSync(InPath, ReadParams, nullptr, &ReadSize);

		FileReadSize = ReadSize;
	}
}

void GfGameLoad::WaitMicroThread()
{
	while (AsyncFileHandle)
	{
		GfSleepTicks();
	}
}

void GfGameLoad::End()
{
	if (SaveData)
	{
		uint32 CopySize;

		if (FileReadSize > 0)
		{
			CopySize = FileReadSize;
		}
		else
		{
			CopySize = FileReadBufferSize;
		}

		CopySize = mm::Math::Min(CopySize, sizeof(GfSaveData));

		mm::Mem::Copy(SaveData, FileReadBuffer, CopySize);

		GfGameSave::GetSaveData() = *SaveData;

		SaveData = nullptr;
	}
	else if (OptionsData)
	{
		mm::Mem::Copy(OptionsData, FileReadBuffer, FileReadBufferSize);

		GfGameSave::GetOptionsData() = *OptionsData;

		OptionsData = nullptr;
	}

	mm::SafeDelete(GfMem_Program, TempSaveBuffer);
	mm::SafeDelete(GfMem_Program, TempOptionsBuffer);

	FileReadBuffer = nullptr;
	FileReadBufferSize = 0;
}
