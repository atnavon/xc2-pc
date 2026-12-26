#pragma once

#include "ml.h"

MM_NAMESPACE(ml)

enum DeviceFileResult : uint32
{
	DeviceFileResult_ReadSuccess,
	DeviceFileResult_ReadFail,
	DeviceFileResult_WriteSuccess,
	DeviceFileResult_WriteFail,
	DeviceFileResult_CheckSuccess,
	DeviceFileResult_CheckFail,
};

struct DeviceFileEventInfo
{
	ml::DeviceFileResult Result;
	void* Buffer = nullptr;
	uint32 Size = 0;
	ml::DeviceFileHandle* FileHandle = nullptr;
	mm::MemHandle MemHandle;
};

class IDeviceFileEvent
{
public:
	virtual ~IDeviceFileEvent() = default;
	virtual void IDeviceFileEvent_OnFileEvent(const ml::DeviceFileEventInfo& InInfo) = 0;
};

MM_NAMESPACE_END()
