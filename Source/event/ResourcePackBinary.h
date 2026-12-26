#pragma once

#include "event.h"

MM_NAMESPACE(event)
MM_NAMESPACE(bin)

inline constexpr uint32 RESOURCE_PACK_MAGIC = 'APVE';

struct ResourcePack
{
	uint32 Magic;
	uint32 FileCount;
	MM_UNUSED_FIELD(uint32);
	MM_UNUSED_FIELD(uint32);
};

struct ResourcePackFile
{
	uint32 DataOffset;
	uint32 DataSize;
	MM_UNUSED_FIELD(uint32);
	MM_UNUSED_FIELD(uint32);
	char Path[128];
};

MM_NAMESPACE_END()
MM_NAMESPACE_END()
