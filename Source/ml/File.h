#pragma once

#include "ml.h"

#include "IDeviceFileEvent.h"

#include "mm/Atomic.h"
#include "mm/InlineString.h"
#include "mm/RefObj.h"

MM_NAMESPACE(ml)

enum FileState : uint32
{
	FileState_None,
	FileState_Reading,
	FileState_ReadSuccess,
	FileState_ReadFail,
};

class File : public mm::RefObj, public ml::IDeviceFileEvent
{
public:
	explicit File(mm::MemHandle InMemHandle);
	virtual ~File() override;
	virtual void IDeviceFileEvent_OnFileEvent(const ml::DeviceFileEventInfo& InInfo) override;
	void Reset(bool bInKeepData = false);
	bool ReadAsync(mm::MemHandle InMemHandle, const char* InPath, uint32 InPriority = ml::FILE_PRIO_DEFAULT);
	bool ReadSync(mm::MemHandle InMemHandle, const char* InPath);
	void* GetData() const;
	uint64 GetSize() const;
	const char* GetPath() const;
	bool IsReadSuccess() const;
	bool IsReadFail() const;
	bool IsRead() const;

private:
	ml::DeviceFileHandle* FileHandle = nullptr;
	ml::FileState State = ml::FileState_None;
	void* Data = nullptr;
	uint64 Size = 0;
	mm::MemHandle MemHandle;
	mm::Str128 Path;
};

MM_NAMESPACE_END()
