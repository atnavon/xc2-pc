#include "Data.h"

#include "Binary.h"

arc::ArcData::ArcData()
{
}

arc::ArcData::ArcData(const void* InBinData)
{
	if (InBinData)
	{
		BinHeader = mm::Cast<arc::bin::ArcHeader>(InBinData);

		MM_ASSERT(BinHeader->Magic == arc::bin::ARC_MAGIC);

		MetadataSize = 20;

		if (BinHeader->Version >= 0x200)
		{
			MetadataSize += 32;
		}

		FileStride = sizeof(arc::bin::ArcFile) + MetadataSize;
	}
}

uint32 arc::ArcData::FindFile(const char* InFileName) const
{
	if (not InFileName)
	{
		return NO_INDEX;
	}

	if (not BinHeader)
	{
		return NO_INDEX;
	}

	if (BinHeader->Version >= 0x102)
	{
		uint32 FileNameHash = mm::String::Hash(InFileName);
		int32 Start = 0;
		int32 End = BinHeader->FileCount - 1;

		while (Start <= End)
		{
			int32 Middle = (Start + End) / 2;
			const arc::bin::ArcFile* BinFile = mm::Mem::OffsetStride<arc::bin::ArcFile>(BinHeader, BinHeader->FilesOffset, FileStride, Middle);

			if (FileNameHash > BinFile->NameHash)
			{
				Start = Middle + 1;
			}
			else if (FileNameHash < BinFile->NameHash)
			{
				End = Middle - 1;
			}
			else
			{
				int32 Cmp = mm::String::Compare(BinFile->Name, InFileName);

				if (Cmp > 0)
				{
					Start = Middle + 1;
				}
				else if (Cmp < 0)
				{
					End = Middle - 1;
				}
				else
				{
					return Middle;
				}
			}
		}
	}
	else
	{
		for (uint32 i = 0; i < BinHeader->FileCount; ++i)
		{
			const arc::bin::ArcFile* BinFile = mm::Mem::OffsetStride<arc::bin::ArcFile>(BinHeader, BinHeader->FilesOffset, FileStride, i);

			if (mm::String::Equals(BinFile->Name, InFileName))
			{
				return i;
			}
		}
	}

	return NO_INDEX;
}

const void* arc::ArcData::GetFileAddress(const char* InFileName) const
{
	uint32 FileIndex = FindFile(InFileName);

	if (FileIndex == NO_INDEX)
	{
		return nullptr;
	}

	return GetFileAddress(FileIndex);
}

const void* arc::ArcData::GetFileAddress(uint32 InFileIndex) const
{
	if (not BinHeader)
	{
		return nullptr;
	}

	if (InFileIndex >= BinHeader->FileCount)
	{
		return nullptr;
	}

	const arc::bin::ArcFile* BinFile = mm::Mem::OffsetStride<arc::bin::ArcFile>(BinHeader, BinHeader->FilesOffset, FileStride, InFileIndex);

	if (BinFile->Size == 0)
	{
		return nullptr;
	}

	return mm::Mem::Offset(BinHeader, BinFile->Offset);
}

const char* arc::ArcData::GetFileName(uint32 InFileIndex) const
{
	if (not BinHeader)
	{
		return nullptr;
	}

	if (InFileIndex >= BinHeader->FileCount)
	{
		return nullptr;
	}

	const arc::bin::ArcFile* BinFile = mm::Mem::OffsetStride<arc::bin::ArcFile>(BinHeader, BinHeader->FilesOffset, FileStride, InFileIndex);

	return BinFile->Name;
}

uint32 arc::ArcData::GetFileNameHash(uint32 InFileIndex) const
{
	if (not BinHeader)
	{
		return 0;
	}

	if (InFileIndex >= BinHeader->FileCount)
	{
		return 0;
	}

	const arc::bin::ArcFile* BinFile = mm::Mem::OffsetStride<arc::bin::ArcFile>(BinHeader, BinHeader->FilesOffset, FileStride, InFileIndex);

	return BinFile->NameHash;
}

uint32 arc::ArcData::GetFileSize(uint32 InFileIndex) const
{
	if (not BinHeader)
	{
		return 0;
	}

	if (InFileIndex >= BinHeader->FileCount)
	{
		return 0;
	}

	const arc::bin::ArcFile* BinFile = mm::Mem::OffsetStride<arc::bin::ArcFile>(BinHeader, BinHeader->FilesOffset, FileStride, InFileIndex);

	return BinFile->Size;
}

bool arc::ArcData::GetFileMetadata(uint32 InFileIndex, void* OutData, uint32 InSize) const
{
	if (not BinHeader)
	{
		return false;
	}

	if (InFileIndex >= BinHeader->FileCount)
	{
		return false;
	}

	const arc::bin::ArcFile* BinFile = mm::Mem::OffsetStride<arc::bin::ArcFile>(BinHeader, BinHeader->FilesOffset, FileStride, InFileIndex);

	mm::Mem::Copy(OutData, &BinFile[1], mm::Math::Min(MetadataSize, InSize));

	if (InSize > MetadataSize)
	{
		mm::Mem::Zero(mm::Mem::Offset(OutData, MetadataSize), InSize - MetadataSize);
	}

	return true;
}

bool arc::ArcData::IsValid() const
{
	return BinHeader;
}

uint32 arc::ArcData::GetFileCount() const
{
	if (not BinHeader)
	{
		return 0;
	}

	return BinHeader->FileCount;
}

const char* arc::ArcData::GetPath() const
{
	if (not BinHeader)
	{
		return "";
	}

	return BinHeader->Path;
}
