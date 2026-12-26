#pragma once

#include "ml.h"

MM_NAMESPACE(ml)
MM_NAMESPACE(bin)

struct DrMdoTextureData
{
	uint32 TextureCount;
	uint32 TexturesOffset;
};

struct DrMdoTexture
{
	MM_UNUSED_FIELD(uint32);
	uint32 DataSize;
	uint32 DataOffset;
	uint32 NameOffset;
};

MM_NAMESPACE_END()
MM_NAMESPACE_END()
