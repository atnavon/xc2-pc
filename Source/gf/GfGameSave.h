#pragma once

#include "gf.h"

#include "GfSaveData.h"

#include "ml/IDeviceFileEvent.h"

MM_NAMESPACE(gf)

enum GfGameSaveMode : uint32
{
	GfGameSaveMode_None,
	GfGameSaveMode_Block,
	GfGameSaveMode_MicroThread,
	GfGameSaveMode_Async,
};

class GfGameSave : public ml::IDeviceFileEvent
{
public:
	static GfSaveData& GetSaveData();
	static GfOptionsData& GetOptionsData();
	static void MakeNewGameSaveData();

	explicit GfGameSave(uint32 InSlotIndex = NO_INDEX);
	virtual ~GfGameSave() override;
	virtual void IDeviceFileEvent_OnFileEvent(const ml::DeviceFileEventInfo& InInfo) override;
	void SaveGame(GfGameSaveMode InMode);
	void SaveOptions(GfGameSaveMode InMode);
	void SetupGame();
	void SetupOptions();
	void Dispatch(const char* InPath, bool bInAsync);
	void WaitMicroThread();
	void End();

private:
	static inline GfSaveData SaveData;
	static inline GfOptionsData OptionsData;

	uint32 SlotIndex = NO_INDEX;
	GfGameSaveMode Mode = GfGameSaveMode_None;
	GfSaveData* TempSaveBuffer = nullptr;
	GfOptionsData* TempOptionsBuffer = nullptr;
	void* FileWriteBuffer = nullptr;
	uint32 FileWriteBufferSize = 0;
	ml::DeviceFileHandle* AsyncFileHandle = nullptr;
};

MM_NAMESPACE_END()
