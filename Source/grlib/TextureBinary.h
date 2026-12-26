#pragma once

#include "grlib.h"

MM_NAMESPACE(grlib)
MM_NAMESPACE(bin)

inline constexpr uint32 MIBL_MAGIC = 'LBIM';
inline constexpr uint32 MIBL_VERSION = 10001;

enum TextureTarget : uint32
{
	TextureTarget_2D = 1,
	TextureTarget_3D = 2,
	TextureTarget_Cube = 8,
};

struct Texture
{
	MM_UNUSED_FIELD(uint32);
	MM_UNUSED_FIELD(uint32);
	MM_UNUSED_FIELD(uint32);
	MM_UNUSED_FIELD(uint32);
	uint32 Size;
	uint32 Alignment;
	uint32 Width;
	uint32 Height;
	uint32 Depth;
	uint32 Target;
	uint32 Format;
	uint32 LevelCount;
	uint32 Version;
	uint32 Magic;
};

MM_NAMESPACE_END()
MM_NAMESPACE_END()
