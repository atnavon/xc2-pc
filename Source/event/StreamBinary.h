#pragma once

#include "event.h"

MM_NAMESPACE(event)
MM_NAMESPACE(bin)

inline constexpr uint32 STM_PACK_HEADER_MAGIC = 'KCAP';

struct StreamPackHeader
{
	uint32 Magic;
	uint32 FileCount;
	MM_UNUSED_FIELD(uint32);
	MM_UNUSED_FIELD(uint32);
};

struct StreamPackFile
{
	char Path[256];
	uint32 Offset;
	uint32 Size;
	uint32 Frame;
	MM_UNUSED_FIELD(uint32);
	MM_UNUSED_FIELD(uint32);
	MM_UNUSED_FIELD(uint32);
	MM_UNUSED_FIELD(uint32);
	MM_UNUSED_FIELD(uint32);
};

MM_NAMESPACE_END()
MM_NAMESPACE_END()
