#include "GfGameSave.h"

#include "GfDataManager.h"
#include "GfDataSave.h"
#include "GfEventManager.h"
#include "GfManager.h"
#include "GfSaveDataUtil.h"

#include "ml/DeviceFile.h"

GfSaveData& GfGameSave::GetSaveData()
{
	return SaveData;
}

GfOptionsData& GfGameSave::GetOptionsData()
{
	return OptionsData;
}

void GfGameSave::MakeNewGameSaveData()
{
	if (GfDataManager::GetPtr())
	{
		mm::Construct(&SaveData);

		OptionsData = GfDataManager::GetOptionsData();
	}
}

GfGameSave::GfGameSave(uint32 InSlotIndex)
{
	SlotIndex = InSlotIndex;
}

GfGameSave::~GfGameSave()
{
	mm::SafeDelete(GfMem_Program, TempSaveBuffer);
	mm::SafeDelete(GfMem_Program, TempOptionsBuffer);
}

void GfGameSave::IDeviceFileEvent_OnFileEvent(const ml::DeviceFileEventInfo& InInfo)
{
	if (AsyncFileHandle == InInfo.FileHandle)
	{
		AsyncFileHandle = nullptr;

		if (Mode == GfGameSaveMode_Async)
		{
			End();

			Mode = GfGameSaveMode_None;
		}
	}
}

void GfGameSave::SaveGame(GfGameSaveMode InMode)
{
	MM_ASSERT(InMode != GfGameSaveMode_None);

	Mode = InMode;

	SetupGame();
	Dispatch(GfDataSave::GetGamePath(SlotIndex), InMode != GfGameSaveMode_Block);

	if (InMode == GfGameSaveMode_MicroThread)
	{
		WaitMicroThread();
	}

	if (InMode != GfGameSaveMode_Async)
	{
		End();

		Mode = GfGameSaveMode_None;
	}
}

void GfGameSave::SaveOptions(GfGameSaveMode InMode)
{
	MM_ASSERT(InMode != GfGameSaveMode_None);

	GfEventManager::CallChangeGameDifficulty();

	Mode = InMode;

	SetupOptions();
	Dispatch(GfDataSave::GetOptionsPath(), InMode != GfGameSaveMode_Block);

	if (InMode == GfGameSaveMode_MicroThread)
	{
		WaitMicroThread();
	}

	if (InMode != GfGameSaveMode_Async)
	{
		End();

		Mode = GfGameSaveMode_None;
	}
}

void GfGameSave::SetupGame()
{
	TempSaveBuffer = mm::New<GfSaveData>(MM_TAG_ALLOC(GfMem_Program));

	GfSaveDataUtil::SetupSaveData(*TempSaveBuffer);

	FileWriteBuffer = TempSaveBuffer;
	FileWriteBufferSize = sizeof(GfSaveData);

	GfDataManager::SetupGame(&TempSaveBuffer->System, &TempSaveBuffer->Game, &GfDataManager::GetOptionsData());

	SaveData = *TempSaveBuffer;

	if (SlotIndex == GF_SAVE_SLOT_AUTO)
	{
		GfManager::SetSaveDataCreated();
		GfSaveDataUtil::SetTitleSaveData(SaveData);
	}
}

void GfGameSave::SetupOptions()
{
	TempOptionsBuffer = mm::New<GfOptionsData>(MM_TAG_ALLOC(GfMem_Program));

	if (GfManager::IsExecModeTheater() or GfManager::IsExecModeTitle())
	{
		*TempOptionsBuffer = GfSaveDataUtil::GetValidOptionsData();
	}
	else
	{
		GfSaveDataUtil::SetupOptionsData(*TempOptionsBuffer);
	}

	FileWriteBuffer = TempOptionsBuffer;
	FileWriteBufferSize = sizeof(GfOptionsData);

	GfDataManager::SetupOptions(*TempOptionsBuffer);

	OptionsData = *TempOptionsBuffer;
}

void GfGameSave::Dispatch(const char* InPath, bool bInAsync)
{
	ml::DeviceFileWriteParams ReadParams;

	ReadParams.Buffer = FileWriteBuffer;
	ReadParams.WriteSize = FileWriteBufferSize;

	if (bInAsync)
	{
		AsyncFileHandle = ml::DeviceFile::WriteAsync(InPath, ReadParams, this);
	}
	else
	{
		ml::DeviceFile::WriteSync(InPath, ReadParams);
	}
}

void GfGameSave::WaitMicroThread()
{
	while (AsyncFileHandle)
	{
		GfSleepTicks();
	}
}

void GfGameSave::End()
{
	ml::DeviceFile::FlushSave();

	mm::SafeDelete(GfMem_Program, TempSaveBuffer);
	mm::SafeDelete(GfMem_Program, TempOptionsBuffer);
}
