#include "ArchiveManifest.h"

#include "ArchiveBinary.h"

#include "mm/Vector.h"

ml::ArchiveManifest::ArchiveManifest(mm::MemHandle InMemHandle, void* InBinManifestData)
{
	MemHandle = InMemHandle;
	ManifestData = InBinManifestData;

	BinManifest = mm::Cast<ml::bin::ArchiveManifest>(ManifestData);

	MM_ASSERT(BinManifest->Magic == ml::bin::ARCHIVE_MAGIC);

	uint32 ScrambleKey = BinManifest->ScrambleKey ^ 0xF3F35353;

	for (uint32 i = 0; i < BinManifest->StringSectionSize / 4; ++i)
	{
		uint32* Ptr = mm::Mem::Offset<uint32>(ManifestData, BinManifest->StringSectionOffset);

		Ptr[i] ^= ScrambleKey;
	}

	for (uint32 i = 0; i < BinManifest->NodesSectionSize / 4; ++i)
	{
		uint32* Ptr = mm::Mem::Offset<uint32>(ManifestData, BinManifest->NodeSectionOffset);

		Ptr[i] ^= ScrambleKey;
	}

	const ml::bin::ArchiveNode* BinNodes = mm::Mem::Offset<ml::bin::ArchiveNode>(ManifestData, BinManifest->NodeSectionOffset);
	const char* BinTails = mm::Mem::Offset<char>(ManifestData, BinManifest->StringSectionOffset);

	FileDictionary.LoadFromMemory(InMemHandle, BinNodes, BinManifest->NodeCount, BinTails);
}

ml::ArchiveManifest::~ArchiveManifest()
{
	mm::Free(MemHandle, ManifestData);
}

bool ml::ArchiveManifest::GetFileInfo(ml::ArchiveFile& OutFileInfo, const char* InPath)
{
	int32 FileIndex = FileDictionary.Find(InPath);

	if (FileIndex == NO_INDEX)
	{
		return false;
	}

	return GetFileInfo(OutFileInfo, FileIndex);
}

bool ml::ArchiveManifest::GetFileInfo(ml::ArchiveFile& OutFileInfo, uint32 InFileIndex)
{
	if (InFileIndex >= BinManifest->FileCount)
	{
		return false;
	}

	const ml::bin::ArchiveFile* BinFiles = mm::Mem::Offset<ml::bin::ArchiveFile>(ManifestData, BinManifest->FilesOffset);
	const ml::bin::ArchiveFile* BinFile = &BinFiles[InFileIndex];

	if (BinFile->Index == NO_INDEX)
	{
		return false;
	}

	OutFileInfo.Offset = BinFile->Offset;
	OutFileInfo.Size = BinFile->Size;
	OutFileInfo.UncompressedSize = BinFile->UncompressedSize;

	if (BinFile->Flags & ml::bin::ArchiveFileFlag_Compressed)
	{
		OutFileInfo.Size += sizeof(ml::bin::CompressedBlock);
	}

	return true;
}

void ml::ArchiveManifest::EnumFiles(mm::Vector<mm::Str256>& OutFiles, const char* InPath, bool bInRecursive)
{
	mm::Vector<ml::FileDictionary::ResultTriple> Results;

	Results.Initialize(ml::Mem_Temp);

	FileDictionary.CommonPrefixPredict(Results, InPath);

	uint32 CommonPathLength = mm::String::Length(InPath);
	char PathBuffer[256];

	mm::Mem::Copy(PathBuffer, InPath, CommonPathLength);

	for (const ml::FileDictionary::ResultTriple& Result : Results)
	{
		FileDictionary.Resolve(PathBuffer + CommonPathLength, Result.Length, Result.Pos);

		if (bInRecursive or not mm::String::Contains(PathBuffer + CommonPathLength, '/'))
		{
			const ml::bin::ArchiveFile* BinFile = mm::Mem::Offset<ml::bin::ArchiveFile>(ManifestData, BinManifest->FilesOffset, Result.FileIndex);

			if (BinFile->Index != NO_INDEX and not (BinFile->Flags & ml::bin::ArchiveFileFlag_Disabled))
			{
				OutFiles.Add(mm::Str256(PathBuffer, CommonPathLength + Result.Length));
			}
		}
	}
}
