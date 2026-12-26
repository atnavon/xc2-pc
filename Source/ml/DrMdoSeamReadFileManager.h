#pragma once

#include "ml.h"

#include "IDeviceFileEvent.h"

#include "mm/InlineBitmap.h"

MM_NAMESPACE(ml)

enum DrMdoSeamReadFileManagerFlag : uint8
{
	DrMdoSeamReadFileManagerFlag_OpenInit,
	DrMdoSeamReadFileManagerFlag_ReadInit,
	DrMdoSeamReadFileManagerFlag_OpenMode,
	DrMdoSeamReadFileManagerFlag_ReadMode,
	DrMdoSeamReadFileManagerFlag_OpenInitFail,
	DrMdoSeamReadFileManagerFlag_COUNT,
};

MM_ENUM_BITMAP(DrMdoSeamReadFileManagerFlag, DrMdoSeamReadFileManagerFlags);

class DrMdoSeamReadFileManager : public mm::NoCopy, public ml::IDeviceFileEvent
{
public:
	DrMdoSeamReadFileManager();
	virtual ~DrMdoSeamReadFileManager() override;
	virtual void IDeviceFileEvent_OnFileEvent(const ml::DeviceFileEventInfo& InInfo) override;
	void Initialize(const char* InStreamingFilePath, bool bInPersistentFileHandles);
	void Finalize();
	void Update();
	void InitializeOpenMode();
	void InitializeReadMode();
	bool IsReadCompleted(uint32 InChannelIndex) const;
	void AcknowledgeReadCompleted(uint32 InChannelIndex);
	bool IsReading() const;
	bool CanRead() const;
	int32 GetFreeFileHandleIndex();
	uint32 GetAvailableReadCount();
	bool Read(uint32& OutChannelIndex, uint32 InOffset, uint32 InSize, void* InReadBuffer, uint32 InReadBufferSize);

private:
	const char* StreamingFilePath = nullptr;
	mm::InlineBitmap<ml::SEAM_READ_MAX> ActiveFileHandles;
	mm::InlineBitmap<ml::SEAM_READ_MAX> CompletedFileHandles;
	ml::DrMdoSeamReadFileManagerFlags Flags;
	ml::DeviceFileHandle* FileHandles[ml::SEAM_READ_MAX] = {};
};

MM_NAMESPACE_END()
