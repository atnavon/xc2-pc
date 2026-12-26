#pragma once

#include "ml.h"

MM_NAMESPACE(ml)
MM_NAMESPACE(bin)

struct DrMdoSeamEnvChunk
{
	uint32 ModelDataOffset;
	uint32 MaterialDataOffset;
	uint32 MaterialAnimDataOffset;
	uint32 GeometryDataOffset;
	uint32 TextureDataOffset;
	MM_UNUSED_FIELD(uint32);
	uint32 ShaderDataOffset;
};

MM_NAMESPACE_END()
MM_NAMESPACE_END()
