#pragma once

#include "ml.h"

MM_NAMESPACE(ml)
MM_NAMESPACE(bin)

enum DrMdoSeamTextureFlags : uint16
{
	DrMdoSeamTextureFlag_None = 0x0,
	DrMdoSeamTextureFlag_TextureList = 0x1,
	DrMdoSeamTextureFlag_Texture = 0x2,
};

struct DrMdoSeamTexture
{
	uint16 TextureListTextureIndex;
	uint16 TextureListIndex;
	uint16 TextureResourceIndex;
	DrMdoSeamTextureFlags Flags;
};

struct DrMdoSeamTextureList
{
	uint16 TextureListResourceIndex;
};

MM_NAMESPACE_END()
MM_NAMESPACE_END()
