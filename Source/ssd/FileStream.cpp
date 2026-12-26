#include "FileStream.h"

ssd::FileStream::FileStream()
{
}

ssd::FileStream::~FileStream()
{
	ssd::FileStream::Close();
}

bool ssd::FileStream::IsOpen() const
{
	return File != nullptr;
}

bool ssd::FileStream::Open(const char* InPath)
{
	if (fopen_s(&File, InPath, "rb"))
	{
		return false;
	}

	::fseek(File, 0, SEEK_END);

	Size = ftell(File);

	::fseek(File, 0, SEEK_SET);

	Position = 0;

	return true;
}

bool ssd::FileStream::Close()
{
	if (not IsOpen())
	{
		return false;
	}

	::fclose(File);

	File = nullptr;

	return true;
}

bool ssd::FileStream::GetSize(uint64& OutSize) const
{
	if (not IsOpen())
	{
		return false;
	}

	OutSize = Size;

	return true;
}

bool ssd::FileStream::GetPosition(uint64& OutPosition) const
{
	OutPosition = Position;

	return true;
}

bool ssd::FileStream::Read(uint64 InSize, void* OutBuffer, uint64* OutReadSize)
{
	uint64 BytesRead = ::fread_s(OutBuffer, InSize, 1, InSize, File);

	Position += BytesRead;

	if (OutReadSize)
	{
		*OutReadSize = BytesRead;
	}

	return true;
}

bool ssd::FileStream::Seek(ssd::IOStreamSeekMode InMode, uint64 InOffset, uint64* OutPosition)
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

			::fseek(File, Position, SEEK_SET);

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

			::fseek(File, Position, SEEK_SET);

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

			::fseek(File, Position, SEEK_SET);

			break;
		}
	}

	if (OutPosition)
	{
		*OutPosition = Position;
	}

	return true;
}
