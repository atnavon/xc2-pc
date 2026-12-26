#pragma once

#include "ml.h"

MM_NAMESPACE(ml)
MM_NAMESPACE(bin)

struct DrMdoSeamLowChunk
{
	MM_UNUSED_FIELD(uint32);
	MM_UNUSED_FIELD(uint32);
	uint32 ModelDataOffset;
	uint32 MaterialDataOffset;
	uint32 MaterialAnimDataOffset;
	MM_UNUSED_FIELD(uint32);
	uint32 GeometryDataOffset;
	uint32 TextureDataOffset;
	uint32 ShaderDataOffset;
	uint32 ModelToBasePartIndicesOffset;
	uint32 ModelToBasePartIndicesCount;
	uint32 BasePartsCount;
};

MM_NAMESPACE_END()
MM_NAMESPACE_END()
