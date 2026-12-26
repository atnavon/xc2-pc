#pragma once

#include "layer.h"

#include "FontBase.h"

MM_NAMESPACE(layer)

class FontFamily : public layer::FontBase
{
public:
	explicit FontFamily(const void* InBinData);
	virtual ~FontFamily() override;
	virtual void InitResources() override;
	uint16 FindGlyph(uint16 InCode) const;
	uint32 GetGlyphPadding() const;
	mm::Vec2 GetGlyphUVSize() const;
	const layer::bin::FontGlyph* GetBinGlyph(uint32 InIndex) const;
	const layer::bin::FontInfoData* GetBinInfoData() const;
	grlib::Texture* GetTexture() const;

private:
	const layer::bin::FontFamily* BinData = nullptr;
	const layer::bin::FontGlyph* BinGlyphs = nullptr;
	const layer::bin::FontLookupTableEntry* BinLookupTableEntries = nullptr;
	const layer::bin::FontInfoData* BinInfoData = nullptr;
	const uint16* BinLookupTableIndices = nullptr;
	uint32 GlyphPadding = 0;
	mm::Vec2 GlyphUVSize = mm::Vec2::One;
	grlib::Texture* Texture = nullptr;
};

MM_NAMESPACE_END()
