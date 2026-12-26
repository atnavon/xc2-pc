#include "StreamBuffer.h"

ssd::StreamBuffer::StreamBuffer()
{
}

ssd::StreamBuffer::~StreamBuffer()
{
	Finalize();
}

void ssd::StreamBuffer::Initialize(uint32 InSize)
{
	Buffer = mm::Malloc(MM_TAG_ALLOC(ssd::Mem_Proc), InSize);
	TotalSize = InSize;

	Clear();
}

void ssd::StreamBuffer::Finalize()
{
	mm::SafeFree(ssd::Mem_Proc, Buffer);

	TotalSize = 0;
}

void ssd::StreamBuffer::Clear()
{
	DataSize = 0;
	InCursor = 0;
	OutCursor = 0;
}

void ssd::StreamBuffer::Write(const void* InBuffer, uint32 InSize)
{
	if (InSize > GetFreeSize())
	{
		return;
	}

	uint32 WriteSize = InSize;

	DataSize += WriteSize;

	uint32 AddSize = TotalSize - InCursor;

	if (WriteSize <= AddSize)
	{
		mm::Mem::Copy(mm::Mem::Offset(Buffer, InCursor), InBuffer, WriteSize);

		InCursor += WriteSize;

		if (InCursor >= TotalSize)
		{
			InCursor = 0;
		}
	}
	else
	{
		uint32 WrapSize = WriteSize - AddSize;

		mm::Mem::Copy(mm::Mem::Offset(Buffer, InCursor), InBuffer, AddSize);
		mm::Mem::Copy(Buffer, mm::Mem::Offset(InBuffer, AddSize), WrapSize);

		InCursor = WrapSize;
	}
}

void ssd::StreamBuffer::Read(void* InBuffer, uint32 InSize, uint32& OutSize)
{
	uint32 ReadSize = mm::Math::Min(InSize, DataSize);

	DataSize -= ReadSize;

	uint32 SubtractSize = TotalSize - OutCursor;

	if (ReadSize <= SubtractSize)
	{
		mm::Mem::Copy(InBuffer, mm::Mem::Offset(Buffer, OutCursor), ReadSize);

		OutCursor += ReadSize;

		if (OutCursor >= TotalSize)
		{
			OutCursor = 0;
		}
	}
	else
	{
		uint32 WrapSize = ReadSize - SubtractSize;

		mm::Mem::Copy(InBuffer, mm::Mem::Offset(Buffer, OutCursor), SubtractSize);
		mm::Mem::Copy(mm::Mem::Offset(InBuffer, SubtractSize), Buffer, WrapSize);

		OutCursor = WrapSize;
	}

	OutSize = ReadSize;
}

uint32 ssd::StreamBuffer::GetTotalSize() const
{
	return TotalSize;
}

uint32 ssd::StreamBuffer::GetDataSize() const
{
	return DataSize;
}

uint32 ssd::StreamBuffer::GetFreeSize() const
{
	return TotalSize - DataSize;
}
