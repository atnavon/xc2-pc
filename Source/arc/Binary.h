#pragma once

#include "arc.h"

MM_NAMESPACE(arc)
MM_NAMESPACE(bin)

inline constexpr uint32 ARC_MAGIC = 'SAR1';

struct ArcHeader
{
	uint32 Magic;
	uint32 Size;
	uint32 Version;
	uint32 FileCount;
	uint32 FilesOffset;
	uint32 DataOffset;
	MM_UNUSED_FIELD(uint32);
	MM_UNUSED_FIELD(uint32);
	char Path[128];
};

struct ArcFile
{
	uint32 Offset;
	uint32 Size;
	uint32 NameHash;
	char Name[32];
};

MM_NAMESPACE_END()
MM_NAMESPACE_END()
