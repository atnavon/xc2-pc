#pragma once

#include "tt.h"

MM_NAMESPACE(tt)
MM_NAMESPACE(bin)

struct Archive
{
	uint32 DataOffset;
	uint32 ResourceOffsets[];
};

struct Image
{
	uint16 Bpp;
	uint16 PaletteSize;
	union
	{
		struct
		{
			MM_UNUSED_FIELD(uint16);
			uint16 TileCount;
		};
		struct
		{
			uint16 Width;
			uint16 Height;
		};
	};
	uint8 SpriteCount;
	MM_UNUSED_FIELD(uint32);
};

struct Sprite
{
	uint8 Flip;
	MM_UNUSED_FIELD(uint8);
	uint16 TileOffset;
	uint8 Width;
	uint8 Height;
	int8 OffsetX;
	int8 OffsetY;
};

struct StageFile
{
	char FileName[16];
};

struct Stage
{
	uint16 Width;
	uint16 Height;
	MM_UNUSED_FIELD(uint16);
	MM_UNUSED_FIELD(uint16);
	MM_UNUSED_FIELD(uint16);
	MM_UNUSED_FIELD(uint16);
	MM_UNUSED_FIELD(uint16);
	MM_UNUSED_FIELD(uint16);
};

MM_NAMESPACE_END()
MM_NAMESPACE_END()
