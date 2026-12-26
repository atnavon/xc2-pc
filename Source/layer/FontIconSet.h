#pragma once

#include "layer.h"

#include "FontBase.h"

MM_NAMESPACE(layer)

class FontIconSet : public layer::FontBase
{
public:
	explicit FontIconSet(const void* InBinData, layer::Type InType);
	virtual ~FontIconSet() override;
	virtual void InitResources() override;
	grlib::Texture* GetTexture() const;
	mm::Vec2 GetSize(uint32 InIndex) const;
	mm::Vec2 GetUVPos(uint32 InIndex) const;
	mm::Vec2 GetUVSize(uint32 InIndex) const;

private:
	const layer::bin::Def* BinData = nullptr;
	const layer::bin::DefIconData* BinIconData = nullptr;
	layer::TextureData* TextureData = nullptr;
	uint32 IconCount = 0;
	mm::Vec2 Size = mm::Vec2::Zero;
};

MM_NAMESPACE_END()
