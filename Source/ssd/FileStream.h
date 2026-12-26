#pragma once

#include "ssd.h"

#include "IOStream.h"

MM_NAMESPACE(ssd)

class FileStream : public ssd::IOStream
{
public:
	FileStream();
	virtual ~FileStream() override;
	virtual bool IsOpen() const override;
	virtual bool Open(const char* InPath) override;
	virtual bool Close() override;
	virtual bool GetSize(uint64& OutSize) const override;
	virtual bool GetPosition(uint64& OutPosition) const override;
	virtual bool Read(uint64 InSize, void* OutBuffer, uint64* OutReadSize = nullptr) override;
	virtual bool Seek(ssd::IOStreamSeekMode InMode, uint64 InOffset, uint64* OutPosition = nullptr) override;

private:
	FILE* File = nullptr;
	uint64 Size = 0;
	uint64 Position = 0;
};

MM_NAMESPACE_END()
