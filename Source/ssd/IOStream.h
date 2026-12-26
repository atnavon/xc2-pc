#pragma once

#include "ssd.h"

#include "Object.h"

MM_NAMESPACE(ssd)

enum IOStreamSeekMode : uint32
{
	IOStreamSeekMode_None,
	IOStreamSeekMode_Set,
	IOStreamSeekMode_Cur,
	IOStreamSeekMode_End,
};

class IOStream : public ssd::Object
{
public:
	IOStream();
	virtual ~IOStream() override;
	virtual bool IsOpen() const;
	virtual bool Open(const char* InPath);
	virtual bool Open(const void* InData, uint64 InSize);
	virtual bool Close();
	virtual bool GetSize(uint64& OutSize) const;
	virtual bool GetPosition(uint64& OutPosition) const;
	virtual bool Read(uint64 InSize, void* OutBuffer, uint64* OutReadSize = nullptr);
	virtual bool Seek(ssd::IOStreamSeekMode InMode, uint64 InOffset, uint64* OutPosition = nullptr);
};

MM_NAMESPACE_END()
