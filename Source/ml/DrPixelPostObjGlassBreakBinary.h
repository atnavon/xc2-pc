#pragma once
#pragma once

#include "ml.h"

MM_NAMESPACE(ml)
MM_NAMESPACE(bin)

inline constexpr uint32 GRBR_MAGIC = 'RBRG';

struct DrGlassBreakData
{
	uint32 Magic;
	uint32 Version;
	uint32 ShardOffset;
	uint32 ShardCount;
	uint32 RawDataOffset;
	uint32 RawDataSize;
	uint32 VertexDataOffset;
	uint32 VertexDataSize;
	uint32 VertexDataCount;
	uint32 IndexDataOffset;
	uint32 IndexDataSize;
	uint32 IndexDataCount;
};

struct DrGlassBreakShard
{
	DirectX::XMFLOAT2 Position;
};

MM_NAMESPACE_END()
MM_NAMESPACE_END()
