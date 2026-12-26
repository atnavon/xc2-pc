#include "IOStream.h"

ssd::IOStream::IOStream()
	: ssd::Object(ssd::ObjectType_IOStream)
{
}

ssd::IOStream::~IOStream()
{
}

bool ssd::IOStream::IsOpen() const
{
	return false;
}

bool ssd::IOStream::Open(const char* InPath)
{
	return false;
}

bool ssd::IOStream::Open(const void* InData, uint64 InSize)
{
	return false;
}

bool ssd::IOStream::Close()
{
	return false;
}

bool ssd::IOStream::GetSize(uint64& OutSize) const
{
	return false;
}

bool ssd::IOStream::GetPosition(uint64& OutPosition) const
{
	return false;
}

bool ssd::IOStream::Read(uint64 InSize, void* OutBuffer, uint64* OutReadSize)
{
	return false;
}

bool ssd::IOStream::Seek(ssd::IOStreamSeekMode InMode, uint64 InOffset, uint64* OutPosition)
{
	return false;
}
