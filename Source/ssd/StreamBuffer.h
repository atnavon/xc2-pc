#pragma once

#include "ssd.h"

MM_NAMESPACE(ssd)

class StreamBuffer : public mm::NoCopy
{
public:
	StreamBuffer();
	~StreamBuffer();
	void Initialize(uint32 InSize);
	void Finalize();
	void Clear();
	void Write(const void* InBuffer, uint32 InSize);
	void Read(void* InBuffer, uint32 InSize, uint32& OutSize);
	uint32 GetTotalSize() const;
	uint32 GetDataSize() const;
	uint32 GetFreeSize() const;

private:
	void* Buffer = nullptr;
	uint32 TotalSize = 0;
	uint32 DataSize = 0;
	uint32 InCursor = 0;
	uint32 OutCursor = 0;
};

MM_NAMESPACE_END()
