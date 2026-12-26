#pragma once

#include "ml.h"

MM_NAMESPACE(ml)
MM_NAMESPACE(bin)

inline constexpr uint32 ARCHIVE_MAGIC = '1hra';

struct ArchiveManifest
{
	uint32 Magic;
	uint32 StringTableSize;
	uint32 NodeCount;
	uint32 StringSectionOffset;
	uint32 StringSectionSize;
	uint32 NodeSectionOffset;
	uint32 NodesSectionSize;
	uint32 FilesOffset;
	uint32 FileCount;
	uint32 ScrambleKey;
};

enum ArchiveFileFlags : uint32
{
	ArchiveFileFlag_None = 0x0,
	ArchiveFileFlag_Disabled = 0x1,
	ArchiveFileFlag_Compressed = 0x2,
};

struct ArchiveFile
{
	uint64 Offset;
	uint32 Size;
	uint32 UncompressedSize;
	ArchiveFileFlags Flags;
	int32 Index;
};

struct ArchiveNode
{
	int32 NextNodeIndex;
	int32 PrevNodeIndex;
};

inline constexpr uint32 COMPRESSED_BLOCK_MAGIC = '1cbx';

struct CompressedBlock
{
	uint32 Magic;
	uint32 Version;
	uint32 UncompressedSize;
	uint32 CompressedSize;
	uint32 Hash;
	char FileName[28];
};

MM_NAMESPACE_END()
MM_NAMESPACE_END()
