#include "MemoryStream.h"

ssd::MemoryStream::MemoryStream()
{
}

ssd::MemoryStream::~MemoryStream()
{
}

bool ssd::MemoryStream::IsOpen() const
{
	return Data != nullptr;
}

bool ssd::MemoryStream::Open(const void* InData, uint64 InSize)
{
	Data = InData;
	Size = InSize;
	Position = 0;

	return true;
}

bool ssd::MemoryStream::Close()
{
	Data = nullptr;

	return true;
}

bool ssd::MemoryStream::GetSize(uint64& OutSize) const
{
	OutSize = Size;

	return true;
}

bool ssd::MemoryStream::GetPosition(uint64& OutPosition) const
{
	OutPosition = Position;

	return true;
}

bool ssd::MemoryStream::Read(uint64 InSize, void* OutBuffer, uint64* OutReadSize)
{
	uint64 ReadSize = mm::Math::Min(InSize, Size - Position);

	if (ReadSize)
	{
		mm::Mem::Copy(OutBuffer, mm::Mem::Offset(Data, Position), ReadSize);

		Position += ReadSize;
	}

	if (OutReadSize)
	{
		*OutReadSize = ReadSize;
	}

	return true;
}

bool ssd::MemoryStream::Seek(ssd::IOStreamSeekMode InMode, uint64 InOffset, uint64* OutPosition)
{
	switch (InMode)
	{
		case ssd::IOStreamSeekMode_Set:
		{
			if (InOffset > Size)
			{
				Position = Size;
			}
			else
			{
				Position = InOffset;
			}

			break;
		}
		case ssd::IOStreamSeekMode_Cur:
		{
			if (Position + InOffset > Size)
			{
				Position = Size;
			}
			else
			{
				Position += InOffset;
			}

			break;
		}
		case ssd::IOStreamSeekMode_End:
		{
			if (InOffset > Size)
			{
				Position = 0;
			}
			else
			{
				Position = Size - InOffset;
			}

			break;
		}
	}

	if (OutPosition)
	{
		*OutPosition = Position;
	}

	return true;
}
