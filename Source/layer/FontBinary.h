#pragma once

#include "layer.h"

MM_NAMESPACE(layer)
MM_NAMESPACE(bin)

inline constexpr uint32 FONT_DATA_MAGIC = 'TFAL';
inline constexpr uint32 FONT_STYLE_MAGIC = 'TSAL';

struct Font
{
	uint32 Magic;
	uint32 Version;
};

struct FontFamily : Font
{
	MM_UNUSED_FIELD(uint32);
	uint32 GlyphsOffset;
	uint32 LookupTableIndicesOffset;
	uint32 GlyphCount;
	uint32 LookupTableOffset;
	uint32 LookupTableSize;
	uint32 LookupTableMask;
	uint32 TextureDataOffset;
	uint32 TextureDataSize;
	uint32 InfoDataOffset;
	uint32 Padding;
};

struct FontGlyph
{
	uint16 Code;
	uint8 Offset;
	uint8 Width;
};

struct FontLookupTableEntry
{
	uint16 FirstIndex;
	uint16 GlyphCount;
};

struct FontInfoData
{
	uint32 TextureWidth;
	uint32 TextureHeight;
	uint32 GlyphWidth;
	uint32 GlyphHeight;
	uint32 WidthGlyphCount;
	uint32 HeightGlyphCount;
};

struct FontStyleSet : Font
{
	uint32 StylesOffset;
	uint32 StyleCount;
};

enum FontStyleFlags : uint32
{
	FontStyleFlag_None = 0x0,
	FontStyleFlag_Monospace = 0x2,
};

struct FontStyle
{
	FontStyleFlags Flags;
	uint32 NameOffset;
	uint32 FamilyNameOffset;
	DirectX::XMFLOAT2 Scale;
	MM_UNUSED_FIELD(uint32);
	uint16 LineWidthMax;
	uint16 LineMax;
	uint16 LineSpacing;
	uint16 CharacterSpacing;
	MM_UNUSED_FIELD(uint32);
	MM_UNUSED_FIELD(uint32);
};

MM_NAMESPACE_END()
MM_NAMESPACE_END()
