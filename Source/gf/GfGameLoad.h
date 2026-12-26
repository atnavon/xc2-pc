#pragma once

#include "gf.h"

#include "ml/IDeviceFileEvent.h"

#include "mm/InlineString.h"

MM_NAMESPACE(gf)

enum GfGameLoadMode : uint32
{
	GfGameLoadMode_None,
	GfGameLoadMode_Block,
	GfGameLoadMode_MicroThread,
	GfGameLoadMode_Async,
};

class GfGameLoad : public ml::IDeviceFileEvent
{
public:
	explicit GfGameLoad(uint32 InSlotIndex);
	explicit GfGameLoad(const char* InFileName);
	virtual ~GfGameLoad() override;
	virtual void IDeviceFileEvent_OnFileEvent(const ml::DeviceFileEventInfo& InInfo) override;
	void LoadGame(GfSaveData* InSaveData, GfGameLoadMode InMode);
	void LoadOptions(GfOptionsData* InOptionsData, GfGameLoadMode InMode);
	void SetupGame(GfSaveData* InSaveData);
	void SetupOptions(GfOptionsData* InOptionsData);
	void Dispatch(const char* InPath, bool bInAsync);
	void WaitMicroThread();
	void End();

private:
	uint32 SlotIndex = NO_INDEX;
	GfGameLoadMode Mode = GfGameLoadMode_None;
	GfSaveData* TempSaveBuffer = nullptr;
	GfOptionsData* TempOptionsBuffer = nullptr;
	GfSaveData* SaveData = nullptr;
	GfOptionsData* OptionsData = nullptr;
	void* FileReadBuffer = nullptr;
	uint32 FileReadBufferSize = 0;
	uint32 FileReadSize = 0;
	ml::DeviceFileHandle* AsyncFileHandle = nullptr;
};

MM_NAMESPACE_END()
