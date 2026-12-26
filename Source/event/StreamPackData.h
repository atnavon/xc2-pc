#pragma once

#include "event.h"

#include "ml/IDeviceFileEvent.h"

#include "mm/InlineString.h"

MM_NAMESPACE(event)

enum StreamPackDataFlag : uint8
{
	StreamPackDataFlag_Read,
	StreamPackDataFlag_COUNT,
};

MM_ENUM_BITMAP(StreamPackDataFlag, StreamPackDataFlags);

class StreamPackData : public mm::NoCopy, public ml::IDeviceFileEvent
{
public:
	StreamPackData();
	virtual ~StreamPackData() override;
	virtual void IDeviceFileEvent_OnFileEvent(const ml::DeviceFileEventInfo& InInfo) override;
	void Load(const char* InPath);
	void Unload();
	bool Open();
	void Close();
	bool Read(void* InBuffer, uint32 InSize, uint32 InOffset);
	bool IsBusy() const;
	bool IsLoaded() const;

private:
	event::StreamPackDataFlags Flags;
	ml::DeviceFileHandle* FileHandle = nullptr;
	mm::Str128 Path;
};

MM_NAMESPACE_END()
