#include "FontFamily.h"

#include "FontBinary.h"
#include "Manager.h"

#include "grlib/Texture.h"

layer::FontFamily::FontFamily(const void* InBinData)
{
	Type = layer::Type_FontFamily;

	BinData = mm::Cast<layer::bin::FontFamily>(InBinData);
	BinGlyphs = mm::Mem::Offset<layer::bin::FontGlyph>(BinData, BinData->GlyphsOffset);
	BinLookupTableEntries = mm::Mem::Offset<layer::bin::FontLookupTableEntry>(BinData, BinData->LookupTableOffset);
	BinLookupTableIndices = mm::Mem::Offset<uint16>(BinData, BinData->LookupTableIndicesOffset);
	BinInfoData = mm::Mem::Offset<layer::bin::FontInfoData>(BinData, BinData->InfoDataOffset);

	GlyphUVSize.X = mm::Math::FDiv(BinInfoData->GlyphWidth, BinInfoData->TextureWidth);
	GlyphUVSize.Y = mm::Math::FDiv(BinInfoData->GlyphHeight, BinInfoData->TextureHeight);

	GlyphPadding = BinData->Padding * 2;
}

layer::FontFamily::~FontFamily()
{
	mm::Delete(Mem_Graphics, Texture);
}

void layer::FontFamily::InitResources()
{
	Texture = mm::New<grlib::Texture>(MM_TAG_ALLOC(Mem_Graphics));
	Texture->Initialize(mm::Mem::Offset(BinData, BinData->TextureDataOffset), BinData->TextureDataSize, grlib::TextureUsageFlag_Texture);
	Texture->SetDebugName("Layer font atlas");
}

uint16 layer::FontFamily::FindGlyph(uint16 InCode) const
{
	const layer::bin::FontLookupTableEntry* BinLookupTableEntry = &BinLookupTableEntries[InCode & BinData->LookupTableMask];

	int32 Start = 0;
	int32 End = BinLookupTableEntry->GlyphCount - 1;

	while (Start <= End)
	{
		int32 Middle = (Start + End) / 2;
		uint16 GlyphIndex = BinLookupTableIndices[BinLookupTableEntry->FirstIndex + Middle];
		uint16 Code = BinGlyphs[GlyphIndex].Code;

		if (Code < InCode)
		{
			Start = Middle + 1;
		}
		else if (Code > InCode)
		{
			End = Middle - 1;
		}
		else
		{
			return GlyphIndex;
		}
	}

	return 0;
}

uint32 layer::FontFamily::GetGlyphPadding() const
{
	return GlyphPadding;
}

mm::Vec2 layer::FontFamily::GetGlyphUVSize() const
{
	return GlyphUVSize;
}

const layer::bin::FontGlyph* layer::FontFamily::GetBinGlyph(uint32 InIndex) const
{
	return &BinGlyphs[InIndex];
}

const layer::bin::FontInfoData* layer::FontFamily::GetBinInfoData() const
{
	return BinInfoData;
}

grlib::Texture* layer::FontFamily::GetTexture() const
{
	return Texture;
}
