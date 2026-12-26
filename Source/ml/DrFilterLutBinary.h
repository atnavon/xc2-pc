#pragma once

#include "ml.h"

MM_NAMESPACE(ml)
MM_NAMESPACE(bin)

struct DrFilterLutData
{
	uint32 Magic;
	uint32 Version;
	uint32 FilterCount;
	uint32 FiltersOffset;
};

struct DrFilterLut
{
	uint32 TextureDataOffset;
	uint32 TextureDataSize;
	uint32 FilterId;
	MM_UNUSED_FIELD(uint32);
	MM_UNUSED_FIELD(uint32);
	MM_UNUSED_FIELD(uint32);
	MM_UNUSED_FIELD(uint32);
};

MM_NAMESPACE_END()
MM_NAMESPACE_END()
